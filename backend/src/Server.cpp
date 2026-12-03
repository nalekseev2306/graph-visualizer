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
    
    // GET /api/test-graph
    svr.Get("/api/test-graph", [](const httplib::Request&, httplib::Response& res) {
        json response;
        response["nodes"] = json::array({
            {{"id", 1}, {"label", "A"}},
            {{"id", 2}, {"label", "B"}},
            {{"id", 3}, {"label", "C"}},
            {{"id", 4}, {"label", "D"}},
            {{"id", 5}, {"label", "E"}},
            {{"id", 6}, {"label", "F"}},
            {{"id", 7}, {"label", "G"}}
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

    // GET /api/graph
    svr.Get("/api/graph", [this](const httplib::Request&, httplib::Response& res) {
        if (graph_.vertexCount() == 0) {
            res.status = 404;
            res.set_content(json({{"error", "Граф не загружен"}}).dump(), "application/json");
            return;
        }
        res.set_content(graph_.toJSON(), "application/json");
    });
    
    // POST /api/graph/parse
    svr.Post("/api/graph/parse", [this](const httplib::Request& req, httplib::Response& res) {
        try {
            json requestData = json::parse(req.body);
            std::string content = requestData["content"].get<std::string>();
            
            if (graph_.loadFromString(content)) {
                json response = {
                    {"status", "success"},
                    {"message", "Граф успешно загружен"},
                    {"vertices", graph_.vertexCount()},
                    {"directed", graph_.isDirected()},
                    {"weighted", graph_.isWeighted()}
                };
                res.set_content(response.dump(), "application/json");
            } else {
                res.status = 400;
                res.set_content(json({{"error", "Ошибка парсинга графа"}}).dump(), "application/json");
            }
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(json({{"error", e.what()}}).dump(), "application/json");
        }
    });

    // POST /api/graph/upload
    svr.Post("/api/graph/upload", [this](const httplib::Request& req, httplib::Response& res) {
        try {
            json requestData = json::parse(req.body);
            
            if (!requestData.contains("content")) {
                res.status = 400;
                res.set_content(json({{"error", "Поле 'content' отсутствует"}}).dump(), "application/json");
                return;
            }
            
            std::string content = requestData["content"].get<std::string>();
            
            if (graph_.loadFromString(content)) {
                json response = {
                    {"status", "success"},
                    {"message", "Граф успешно загружен из файла"},
                    {"vertices", graph_.vertexCount()},
                    {"directed", graph_.isDirected()},
                    {"weighted", graph_.isWeighted()}
                };
                res.set_content(response.dump(), "application/json");
            } else {
                res.status = 400;
                res.set_content(json({{"error", "Не удалось распарсить содержимое файла"}}).dump(), "application/json");
            }
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(json({{"error", e.what()}}).dump(), "application/json");
        }
    });
    
    // POST /api/task
    svr.Post("/api/task", [this](const httplib::Request& req, httplib::Response& res) {
        try {
            auto reqJson = json::parse(req.body);
            std::string task = reqJson.value("task", "");
            json params = reqJson.value("params", json::object());
            json result;

            if (task == "getOutVertices") {
                auto v = graph_.getOutVertices(params.value("name", ""));
                result = json::array();
                for (auto* vert : v) result.push_back(vert->getName());
            } 
            else if (task == "getNonNeighbors") {
                auto v = graph_.getNonNeighbors(params.value("name", ""));
                result = json::array();
                for (auto* vert : v) result.push_back(vert->getName());
            }
            else if (task == "getCenter") {
                auto v = graph_.getCenter();
                result = json::array();
                for (auto* vert : v) result.push_back(vert->getName());
            }
            else if (task == "getMinimumSpanningTree") {
                auto mst = graph_.getMinimumSpanningTree();
                result = json::array();
                for (const auto& edge : mst) {
                    result.push_back({{"from", edge.from}, {"to", edge.to}, {"weight", edge.weight}});
                }
            }
            else if (task == "getAllShortestPaths") {
                auto paths = graph_.getAllShortestPaths();
                result = json::array();
                for (const auto& row : paths) {
                    json jRow = json::array();
                    for (double val : row) jRow.push_back(val >= Graph::INF ? "INF" : std::to_string(val));
                    result.push_back(jRow);
                }
            }
            else if (task == "getFundamentalCycles" || task == "getAllNegativeCycles") {
                auto cycles = (task == "getFundamentalCycles") ? graph_.getFundamentalCycles() : graph_.getAllNegativeCycles();
                result = json::array();
                for (const auto& cycle : cycles) result.push_back(cycle);
            }
            else if (task == "hasPathWithinLength") {
                double resVal = graph_.hasPathWithinLength(
                    params.value("start", ""), 
                    params.value("end", ""), 
                    params.value("L", 0.0)
                );
                result = (resVal < 0) ? "Путь не найден" : std::to_string(resVal);
            }
            else if (task == "getMaxFlow") {
                double flow = graph_.getMaxFlow(params.value("source", ""), params.value("sink", ""));
                result = std::to_string(flow);
            }
            else if (task == "isIsomorphism") {
                Graph other;
                if (other.loadFromString(params.value("content", ""))) {
                    result = graph_.isIsomorphism(other);
                } else {
                    throw std::runtime_error("Не удалось загрузить второй граф для сравнения");
                }
            }
            else {
                throw std::runtime_error("Неизвестная задача: " + task);
            }

            res.set_content(json({{"status", "success"}, {"result", result}}).dump(), "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(json({{"status", "error"}, {"message", e.what()}}).dump(), "application/json");
        }
    });

    std::cout << "Сервер запущен на http://localhost:" << port << std::endl;
    svr.listen("0.0.0.0", port);
}
