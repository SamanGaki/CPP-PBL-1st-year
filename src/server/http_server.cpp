#include "server/http_server.h"
#include "utils/string_utils.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
using SocketHandle = SOCKET;
static const SocketHandle kInvalidSocket = INVALID_SOCKET;
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
using SocketHandle = int;
static const SocketHandle kInvalidSocket = -1;
#endif

namespace fs = std::filesystem;

namespace {

void closeSocket(SocketHandle s) {
#ifdef _WIN32
    closesocket(s);
#else
    close(s);
#endif
}

std::string statusText(int code) {
    switch (code) {
        case 200: return "OK";
        case 400: return "Bad Request";
        case 404: return "Not Found";
        case 405: return "Method Not Allowed";
        case 500: return "Internal Server Error";
        default:  return "OK";
    }
}

std::string mimeTypeForPath(const std::string& path) {
    std::string lower = strutil::toLower(path);
    auto endsWith = [&](const std::string& ext) {
        return lower.size() >= ext.size() &&
               lower.compare(lower.size() - ext.size(), ext.size(), ext) == 0;
    };
    if (endsWith(".html")) return "text/html; charset=utf-8";
    if (endsWith(".css"))  return "text/css; charset=utf-8";
    if (endsWith(".js"))   return "application/javascript; charset=utf-8";
    if (endsWith(".json")) return "application/json; charset=utf-8";
    if (endsWith(".svg"))  return "image/svg+xml";
    if (endsWith(".png"))  return "image/png";
    if (endsWith(".txt"))  return "text/plain; charset=utf-8";
    return "application/octet-stream";
}

bool readHttpRequest(SocketHandle client, HttpRequest& outReq) {
    std::string buffer;
    char chunk[4096];
    size_t headerEnd = std::string::npos;

    while ((headerEnd = buffer.find("\r\n\r\n")) == std::string::npos) {
        int n = recv(client, chunk, sizeof(chunk), 0);
        if (n <= 0) {
            return false;
        }
        buffer.append(chunk, n);
        if (buffer.size() > 1024 * 1024) {
            return false;
        }
    }

    std::string headerPart = buffer.substr(0, headerEnd);
    std::string bodyPart = buffer.substr(headerEnd + 4);

    std::istringstream headerStream(headerPart);
    std::string requestLine;
    if (!std::getline(headerStream, requestLine)) {
        return false;
    }
    if (!requestLine.empty() && requestLine.back() == '\r') {
        requestLine.pop_back();
    }

    std::istringstream lineStream(requestLine);
    std::string rawTarget;
    lineStream >> outReq.method >> rawTarget;
    if (outReq.method.empty() || rawTarget.empty()) {
        return false;
    }

    size_t qPos = rawTarget.find('?');
    outReq.path = (qPos == std::string::npos) ? rawTarget : rawTarget.substr(0, qPos);

    int contentLength = 0;
    std::string headerLine;
    while (std::getline(headerStream, headerLine)) {
        if (!headerLine.empty() && headerLine.back() == '\r') {
            headerLine.pop_back();
        }
        size_t colon = headerLine.find(':');
        if (colon != std::string::npos) {
            std::string key = strutil::toLower(strutil::trim(headerLine.substr(0, colon)));
            std::string val = strutil::trim(headerLine.substr(colon + 1));
            if (key == "content-length") {
                contentLength = std::max(0, std::atoi(val.c_str()));
            }
        }
    }

    while (static_cast<int>(bodyPart.size()) < contentLength) {
        int n = recv(client, chunk, sizeof(chunk), 0);
        if (n <= 0) {
            break;
        }
        bodyPart.append(chunk, n);
    }

    if (contentLength > 0 && static_cast<int>(bodyPart.size()) >= contentLength) {
        outReq.body = bodyPart.substr(0, contentLength);
    } else {
        outReq.body = bodyPart;
    }
    return true;
}

void sendHttpResponse(SocketHandle client, const HttpResponse& res) {
    std::ostringstream oss;
    oss << "HTTP/1.1 " << res.statusCode << " " << statusText(res.statusCode) << "\r\n"
        << "Content-Type: " << res.contentType << "\r\n"
        << "Content-Length: " << res.body.size() << "\r\n"
        << "Cache-Control: no-store\r\n"
        << "Connection: close\r\n\r\n";

    std::string header = oss.str();
    std::string payload = header + res.body;

    size_t sentTotal = 0;
    while (sentTotal < payload.size()) {
        int sent = send(client, payload.data() + sentTotal,
                        static_cast<int>(payload.size() - sentTotal), 0);
        if (sent <= 0) {
            break;
        }
        sentTotal += static_cast<size_t>(sent);
    }
}

} // namespace

HttpServer::HttpServer(const std::string& webRootDir, int port)
    : webRootDir_(webRootDir), port_(port) {}

void HttpServer::setApiHandler(ApiHandler handler) {
    apiHandler_ = std::move(handler);
}

HttpResponse HttpServer::serveStaticFile(const std::string& requestPath) const {
    std::string rel = requestPath;
    if (rel == "/" || rel.empty()) {
        rel = "/index.html";
    }
    if (rel.find("..") != std::string::npos) {
        return {400, "text/plain; charset=utf-8", "Invalid path."};
    }
    if (!rel.empty() && rel[0] == '/') {
        rel = rel.substr(1);
    }

    fs::path fullPath = fs::path(webRootDir_) / rel;
    std::error_code ec;
    if (!fs::exists(fullPath, ec) || fs::is_directory(fullPath, ec)) {
        return {404, "text/plain; charset=utf-8", "File not found: " + rel};
    }

    std::ifstream file(fullPath, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        return {500, "text/plain; charset=utf-8", "Unable to open file."};
    }
    std::ostringstream ss;
    ss << file.rdbuf();
    return {200, mimeTypeForPath(fullPath.string()), ss.str()};
}

bool HttpServer::start(const std::function<bool()>& shouldStop) {
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "[Server] WSAStartup failed.\n";
        return false;
    }
#endif

    SocketHandle serverSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSock == kInvalidSocket) {
        std::cerr << "[Server] Could not create socket.\n";
#ifdef _WIN32
        WSACleanup();
#endif
        return false;
    }

    int opt = 1;
    setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&opt), sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(static_cast<unsigned short>(port_));
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    if (bind(serverSock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) != 0) {
        std::cerr << "[Server] Failed to bind http://127.0.0.1:" << port_ << "\n";
        closeSocket(serverSock);
#ifdef _WIN32
        WSACleanup();
#endif
        return false;
    }

    if (listen(serverSock, 16) != 0) {
        std::cerr << "[Server] Failed to listen on port " << port_ << ".\n";
        closeSocket(serverSock);
#ifdef _WIN32
        WSACleanup();
#endif
        return false;
    }

    std::cout << "=====================================================\n"
              << "  Ashen Hours: Case of the Midnight Lab (Stage 1)\n"
              << "  Local C++ Backend running at http://localhost:" << port_ << "\n"
              << "  Press Ctrl+C in terminal or use Exit in the menu.\n"
              << "=====================================================\n"
              << std::flush;

    while (!shouldStop()) {
        sockaddr_in clientAddr{};
#ifdef _WIN32
        int clientLen = sizeof(clientAddr);
#else
        socklen_t clientLen = sizeof(clientAddr);
#endif
        SocketHandle client = accept(serverSock, reinterpret_cast<sockaddr*>(&clientAddr), &clientLen);
        if (client == kInvalidSocket) {
            continue;
        }

        HttpRequest req;
        if (readHttpRequest(client, req)) {
            HttpResponse res;
            if (req.path.rfind("/api/", 0) == 0) {
                if (apiHandler_) {
                    res = apiHandler_(req);
                } else {
                    res = {404, "application/json; charset=utf-8", "{\"ok\":false,\"message\":\"No API handler\"}"};
                }
            } else if (req.method == "GET") {
                res = serveStaticFile(req.path);
            } else {
                res = {405, "text/plain; charset=utf-8", "Method Not Allowed"};
            }
            sendHttpResponse(client, res);
        }

        closeSocket(client);
    }

    closeSocket(serverSock);
#ifdef _WIN32
    WSACleanup();
#endif
    return true;
}
