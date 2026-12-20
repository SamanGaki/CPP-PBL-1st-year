#include "engine/game_engine.h"
#include "server/api_router.h"
#include "server/http_server.h"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <thread>

namespace fs = std::filesystem;

namespace {

// Resolve project root whether launched from `<root>` or `<root>/build`.
std::string resolveProjectRoot() {
    std::error_code ec;
    if (fs::exists(fs::path("web") / "index.html", ec)) {
        return fs::current_path().string();
    }
    if (fs::exists(fs::path("..") / "web" / "index.html", ec)) {
        return fs::canonical("..", ec).string();
    }
    return fs::current_path().string();
}

// Opens the default browser shortly after the server starts (skip with --no-browser).
void openBrowserLater(int port) {
    std::thread([port]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(900));
        std::string url = "http://localhost:" + std::to_string(port);
#ifdef _WIN32
        std::string cmd = "start \"\" " + url;
#elif defined(__APPLE__)
        std::string cmd = "open " + url + " >/dev/null 2>&1";
#else
        std::string cmd = "xdg-open " + url + " >/dev/null 2>&1 &";
#endif
        if (std::system(cmd.c_str()) != 0) { /* browser launch is best-effort */ }
    }).detach();
}

} // namespace

int main(int argc, char* argv[]) {
    int port = 8080;
    bool openBrowser = true;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--no-browser") {
            openBrowser = false;
            continue;
        }
        int parsed = std::atoi(argv[i]);
        if (parsed > 0 && parsed < 65536) {
            port = parsed;
        }
    }

    std::string rootDir = resolveProjectRoot();
    std::string webDir = (fs::path(rootDir) / "web").string();

    GameEngine engine(rootDir);
    HttpServer server(webDir, port);

    server.setApiHandler([&engine](const HttpRequest& req) {
        return ApiRouter::handleRequest(engine, req);
    });

    if (openBrowser) {
        openBrowserLater(port);
    }

    if (!server.start([&engine]() { return engine.shouldExit(); })) {
        std::cerr << "Server exited with an error.\n";
        return 1;
    }

    std::cout << "Local server shut down cleanly.\n";
    return 0;
}
