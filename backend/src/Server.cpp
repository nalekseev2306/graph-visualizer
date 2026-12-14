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
    svr.Get("/api/test-graph", [this](const httplib::Request&, httplib::Response& res) {
        const std::string testGraphContent = 
            "0 0 7\n"
            "A: B D\n"
            "B: A C E\n"
            "C: B F G\n"
            "D: A E\n"
            "E: B D G\n"
            "F: C G\n"
            "G: C E F\n";

        if (graph_.loadFromString(testGraphContent)) {
            res.set_content(graph_.toJSON(), "application/json");
        } else {
            res.status = 500;
            res.set_content(
                json({{"error", "Не удалось загрузить тестовый граф"}}).dump(),
                "application/json"
            );
        }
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
                res.set_content(
                    json({{"error", "Ошибка парсинга графа"}}).dump(),
                    "application/json"
                );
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
                res.set_content(
                    json({{"error", "Поле 'content' отсутствует"}}).dump(),
                    "application/json"
                );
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
                res.set_content(
                    json({{"error", "Не удалось распарсить содержимое файла"}}).dump(),
                    "application/json"
                );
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
                for (const auto& edge : mst)
                    result.push_back(
                        {{"from", edge.from}, {"to", edge.to}, {"weight", edge.weight}});
            }
            else if (task == "getAllShortestPaths") {
                auto paths = graph_.getAllShortestPaths();
                auto ordered = graph_.orderedVertices();
                
                json jNames = json::array();
                for (auto* v : ordered) jNames.push_back(v->getName());

                json jPaths = json::array();
                for (const auto& row : paths) {
                    json jRow = json::array();
                    for (double val : row)
                        jRow.push_back(val >= Graph::INF ? "INF" : std::to_string(val));
                    jPaths.push_back(jRow);
                }
                
                result = {{"names", jNames}, {"paths", jPaths}};
            }
            else if (task == "getFundamentalCycles" || task == "getAllNegativeCycles") {
                auto cycles =
                    (task == "getFundamentalCycles")
                        ? graph_.getFundamentalCycles()
                        : graph_.getAllNegativeCycles();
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
                double flow =
                    graph_.getMaxFlow(params.value("source", ""), params.value("sink", ""));
                result = std::to_string(flow);
            }
            else {
                throw std::runtime_error("Неизвестная задача: " + task);
            }

            res.set_content(
                json({{"status", "success"}, {"result", result}}).dump(),
                "application/json"
            );
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(
                json({{"status", "error"}, {"message", e.what()}}).dump(),
                "application/json"
            );
        }
    });

    // POST /api/visualize/kruskal
    svr.Post("/api/visualize/kruskal", [this](const httplib::Request&, httplib::Response& res) {
        try {
            if (graph_.vertexCount() == 0) {
                res.status = 404;
                res.set_content(
                    json({{"status", "error"}, {"message", "Граф не загружен"}}).dump(),
                    "application/json"
                );
                return;
            }
            json steps = graph_.visualizeKruskalSteps();
            res.set_content(
                json({{"status", "success"}, {"result", {{"steps", steps}}}}).dump(),
                "application/json"
            );
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(
                json({{"status", "error"}, {"message", e.what()}}).dump(),
                "application/json"
            );
        }
    });

    std::cout << "Сервер запущен на http://localhost:" << port << std::endl;
    svr.listen("0.0.0.0", port);
}
