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
            {{"id", 2}, {"label", "Node B"}, {"x", 300}, {"y", 150}},
            {{"id", 3}, {"label", "Node C"}, {"x", 450}, {"y", 300}},
            {{"id", 4}, {"label", "Node D"}, {"x", 200}, {"y", 400}},
            {{"id", 5}, {"label", "Node E"}, {"x", 350}, {"y", 500}},
            {{"id", 6}, {"label", "Node F"}, {"x", 600}, {"y", 200}},
            {{"id", 7}, {"label", "Node G"}, {"x", 550}, {"y", 450}}
        });
        response["edges"] = json::array({
            {{"source", 1}, {"target", 2}},
            {{"source", 1}, {"target", 4}},
            {{"source", 2}, {"target", 3}},
            {{"source", 2}, {"target", 5}},
            {{"source", 3}, {"target", 6}},
            {{"source", 4}, {"target", 5}},
            {{"source", 5}, {"target", 7}},
            {{"source", 6}, {"target", 7}},
            {{"source", 3}, {"target", 7}}
        });
        
        res.set_content(response.dump(), "application/json");
    });
    
    std::cout << "Сервер запущен на http://localhost:" << port << std::endl;
    svr.listen("0.0.0.0", port);
}
