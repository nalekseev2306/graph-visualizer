#include "server.h"
#include "httplib.h"
#include "json.hpp"
#include <iostream>

using json = nlohmann::json;

GraphServer::GraphServer(int port_) : port(port_) {}

void GraphServer::start() {
    httplib::Server svr;
    
    // CORS заголовки
    svr.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods", "GET, POST, OPTIONS"},
        {"Access-Control-Allow-Headers", "Content-Type"}
    });
    
    // GET /api/graph
    svr.Get("/api/graph", [](const httplib::Request&, httplib::Response& res) {
        json response;
        response["nodes"] = json::array({
            {{"id", 1}, {"label", "Node A"}, {"x", 100}, {"y", 200}},
            {{"id", 2}, {"label", "Node B"}, {"x", 300}, {"y", 150}}
        });
        response["edges"] = json::array({
            {{"source", 1}, {"target", 2}}
        });
        
        res.set_content(response.dump(), "application/json");
    });
    
    std::cout << "Сервер запущен на http://localhost:" << port << std::endl;
    svr.listen("0.0.0.0", port);
}
