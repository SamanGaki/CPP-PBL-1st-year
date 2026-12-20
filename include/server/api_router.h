#ifndef ASHEN_API_ROUTER_H
#define ASHEN_API_ROUTER_H

#include "engine/game_engine.h"
#include "server/http_server.h"

namespace ApiRouter {

// Route HTTP JSON API calls to the authoritative C++ GameEngine.
HttpResponse handleRequest(GameEngine& engine, const HttpRequest& req);

} // namespace ApiRouter

#endif
