#pragma once

#include <cstddef>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>


class Vertex;

class Edge {
private:
    Vertex* to;
    double weight;

public:
    Edge() = default;
    Edge(Vertex* to_, double weight_ = 0.0);

    Vertex* getTo() const { return to; }
    double getWeight() const { return weight; }
    void setWeight(double value) { weight = value; }
};


class Vertex {
private:
    std::string name;
    std::vector<Edge*> edges;

public:
    Vertex() = default;
    Vertex(const std::string& name_);
    ~Vertex();

    const std::string& getName() const { return name; }
    void setName(const std::string& str) { name = str; }

    const std::vector<Edge*>& getEdges() const { return edges; }
    void addEdge(Edge* e) { edges.push_back(e); }
    void removeEdge(Edge* e) {
        edges.erase(std::remove(edges.begin(), edges.end(), e), edges.end());
    }
    bool hasEdge(Edge* e) const {
        return std::find(edges.begin(), edges.end(), e) != edges.end();
    }

    size_t degree() const { return edges.size(); } // степень/степень исхода
};


class Graph {
public:
    static const double INF;

    struct MSTEdge {
        std::string from;
        std::string to;
        double weight;
    };

    using VertexMap = std::unordered_map<std::string, Vertex*>;
    using EdgeList = std::vector<Edge*>;
    using AdjacencyList = std::vector<Vertex*>;
    using Cycle = std::vector<std::string>;
    using Eccentricity = std::unordered_map<Vertex*, size_t>;
    using MST = std::vector<MSTEdge>;

private:
    static const std::string GRAPHS_DIR;

    VertexMap vertices;
    bool directed;
    bool weighted;

private:
    // Мультимножество исходящих степеней вершин
    std::vector<size_t> outDegreeMultiset() const;
    // Мультимножество входящих степеней вершин
    std::vector<size_t> inDegreeMultiset() const;
    // Мультимножество весов всех рёбер
    std::vector<double> weightMultiset() const;
    // Упорядоченный список вершин
    AdjacencyList orderedVertices() const;
    // Есть ли ребро from -> to
    Edge* findEdge(Vertex* from, Vertex* to) const;
    // Индекс вершины в векторе
    static size_t indexOf(const AdjacencyList& list, Vertex* v);
    // Проверка одной перестановки, сохраняет ли отображение v1[i] -> v2[perm[i]]
    bool checkMapping(const Graph& other,
                      const AdjacencyList& v1,
                      const AdjacencyList& v2,
                      const std::vector<size_t>& perm) const;
    // Поиск фундаментальных циклов
    void dfsCycles(Vertex* curr, Vertex* p, int d,
                   std::unordered_set<Vertex*>& visited,
                   std::unordered_map<Vertex*, Vertex*>& parentMap,
                   std::unordered_map<Vertex*, int>& depthMap,
                   std::vector<Cycle>& cycles) const;
    // Сичтаем эксцентриситеты по ссылке
    void calculateEccentricities(Eccentricity& eccentricity) const;
    // Поиск отрицательных циклов
    void dfsNegativeCycles(
        size_t start, size_t cur, double curWeight,
        std::vector<size_t>& path, std::vector<bool>& inPath,
        const AdjacencyList& ordered, std::vector<Cycle>& res) const;
    // Поиск увеличиавющего пути
    static bool findIncreasingPath(
        const std::vector<std::vector<double>>& residual,
        size_t source, size_t sink, std::vector<size_t>& parent);

public:
    Graph();
    explicit Graph(bool directed_, bool weighted_ = false);
    explicit Graph(const char* filename);
    Graph(const Graph& other);
    Graph(Graph&& other) noexcept;
    Graph& operator=(const Graph& other);
    Graph& operator=(Graph&& other) noexcept;
    ~Graph();

    bool isDirected() const { return directed; }
    bool isWeighted() const { return weighted; }
    size_t vertexCount() const { return vertices.size(); }
    size_t edgeCount() const;

    const VertexMap& getVertices() const { return vertices; }
    EdgeList getEdges() const;
    AdjacencyList buildAdjacencyList() const;

    // Вершины
    Vertex* addVertex(const std::string& name);
    bool removeVertex(const std::string& name);
    bool hasVertex(const std::string& name) const {
        return vertices.find(name) != vertices.end();
    }
    Vertex* getVertex(const std::string& name) const;
    bool renameVertex(const std::string& oldName, const std::string& newName);

    // Рёбра
    bool addEdge(const std::string& from, const std::string& to);
    bool addEdge(const std::string& from, const std::string& to, double weight);
    bool removeEdge(const std::string& from, const std::string& to);
    bool hasEdge(const std::string& from, const std::string& to) const;
    Edge* getEdge(const std::string& from, const std::string& to) const;

    // Файлы
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    bool loadFromString(const std::string& content);
    std::string toJSON() const;
    void clear();

    // Задания
    AdjacencyList getOutVertices(const std::string& name) const;
    AdjacencyList getNonNeighbors(const std::string& name) const;
    bool isIsomorphism(const Graph& other) const;
    std::vector<Cycle> getFundamentalCycles() const;
    AdjacencyList getCenter() const;
    MST getMinimumSpanningTree() const;
    std::vector<std::vector<double>> getAllShortestPaths() const;
    double hasPathWithinLength(const std::string& start,
                            const std::string& end,
                            double L) const;
    std::vector<Cycle> Graph::getAllNegativeCycles() const;
    double getMaxFlow(const std::string& source, const std::string& sink) const;
};
