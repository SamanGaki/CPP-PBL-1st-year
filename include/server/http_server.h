#ifndef ASHEN_HTTP_SERVER_H
#define ASHEN_HTTP_SERVER_H

#include <functional>
#include <string>

struct HttpRequest {
    std::string method;
    std::string path;
    std::string body;
};

struct HttpResponse {
    int statusCode = 200;
    std::string contentType = "application/json; charset=utf-8";
    std::string body;
};

using ApiHandler = std::function<HttpResponse(const HttpRequest&)>;

// Lightweight localhost-only HTTP server for serving static frontend assets and JSON APIs.
class HttpServer {
public:
    HttpServer(const std::string& webRootDir, int port);

    // Register API handler for `/api/*` endpoints.
    void setApiHandler(ApiHandler handler);

    // Blocking accept loop until `shouldStop()` returns true.
    bool start(const std::function<bool()>& shouldStop);

private:
    std::string webRootDir_;
    int port_;
    ApiHandler apiHandler_;

    HttpResponse serveStaticFile(const std::string& requestPath) const;
};

#endif
