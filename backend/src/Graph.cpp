#include "Graph.h"
#include "DSU.h"
#include "json.hpp"

#include <fstream>
#include <sstream>
#include <queue>
#include <set>
#include <functional>

using json = nlohmann::json;


// Константы
const std::string Graph::GRAPHS_DIR = "D:/Progi/Graphs/graphs/";
const double Graph::INF = 1e100;


// Ребро
Edge::Edge(Vertex* to_, double weight_) : to(to_), weight(weight_) {}


// Вершина
Vertex::Vertex(const std::string& name_) : name(name_) {}

Vertex::~Vertex() {
    for (Edge* e : edges)
        delete e;
    edges.clear();
}


// Граф - конструкторы / деструктор / присваивание
Graph::Graph() : directed(false), weighted(false) {}

Graph::Graph(bool directed_, bool weighted_)
    : directed(directed_), weighted(weighted_) {}

Graph::Graph(const char* filename) : directed(false), weighted(false) {
    if (filename == nullptr)
        throw std::invalid_argument("Graph: filename is null");
    if (!loadFromFile(filename))
        throw std::runtime_error(std::string("Graph: cannot load from file: ") + filename);
}

Graph::Graph(const Graph& other)
    : directed(other.directed), weighted(other.weighted)
{
    for (const auto& [name, v] : other.vertices)
        vertices[name] = new Vertex(name);
    for (const auto& [name, v] : other.vertices) {
        for (Edge* e : v->getEdges()) {
            Vertex* to = e->getTo();
            if (to == nullptr)
                continue;
            Vertex* newTo = vertices.at(to->getName());
            Edge* newEdge = new Edge(newTo, e->getWeight());
            vertices.at(name)->addEdge(newEdge);
        }
    }
}

Graph::Graph(Graph&& other) noexcept
    : vertices(std::move(other.vertices)),
      directed(other.directed),
      weighted(other.weighted)
{
    other.vertices.clear();
    other.directed = false;
    other.weighted = false;
}

Graph& Graph::operator=(const Graph& other) {
    if (this == &other)
        return *this;

    for (auto& [name, v] : vertices)
        delete v;
    vertices.clear();

    directed = other.directed;
    weighted = other.weighted;

    for (const auto& [name, v] : other.vertices)
        vertices[name] = new Vertex(name);
    for (const auto& [name, v] : other.vertices) {
        for (Edge* e : v->getEdges()) {
            Vertex* to = e->getTo();
            if (to == nullptr)
                continue;
            Vertex* newTo = vertices.at(to->getName());
            Edge* newEdge = new Edge(newTo, e->getWeight());
            vertices.at(name)->addEdge(newEdge);
        }
    }
    return *this;
}

Graph& Graph::operator=(Graph&& other) noexcept {
    if (this == &other)
        return *this;

    for (auto& [name, v] : vertices)
        delete v;
    vertices.clear();

    vertices = std::move(other.vertices);
    directed = other.directed;
    weighted = other.weighted;

    other.vertices.clear();
    other.directed = false;
    other.weighted = false;
    return *this;
}

Graph::~Graph() {
    for (auto& [name, v] : vertices)
        delete v;
    vertices.clear();
}


// Геттеры
size_t Graph::edgeCount() const {
    size_t count = 0;
    for (const auto& [name, v] : vertices)
        count += v->getEdges().size();
    return (!directed ? count / 2: count);
}

Graph::EdgeList Graph::getEdges() const {
    EdgeList edges;
    for (const auto& [name, v] : vertices)
        for (Edge* e : v->getEdges())
            edges.push_back(e);
    return edges;
}

Graph::AdjacencyList Graph::buildAdjacencyList() const {
    AdjacencyList adjList;
    adjList.reserve(vertices.size());
    for (const auto& [name, v] : vertices)
        adjList.push_back(v);
    return adjList;
}


// Граф - операции с вершинами
Vertex* Graph::addVertex(const std::string& name) {
    if (name.empty())
        throw std::invalid_argument("addVertex: invalid vertex name");

    auto it = vertices.find(name);
    if (it != vertices.end())
        return it->second;
    Vertex* v = new Vertex(name);
    vertices[name] = v;
    return v;
}

bool Graph::removeVertex(const std::string& name) {
    auto it = vertices.find(name);
    if (it == vertices.end())
        return false;

    Vertex* target = it->second;
    for (auto& [otherName, otherVertex] : vertices) {
        if (otherVertex == target)
            continue;

        auto& edges = const_cast<std::vector<Edge*>&>(otherVertex->getEdges());
        for (auto eIt = edges.begin(); eIt != edges.end(); ) {
            if ((*eIt)->getTo() == target) {
                delete *eIt;
                eIt = edges.erase(eIt);
            } else {
                eIt++;
            }
        }
    }

    delete target;
    vertices.erase(it);
    return true;
}

Vertex* Graph::getVertex(const std::string& name) const {
    auto it = vertices.find(name);
    return (it == vertices.end()) ? nullptr : it->second;
}

bool Graph::renameVertex(const std::string& oldName, const std::string& newName) {
    if (newName.empty() || oldName.empty())
        return false;

    auto it = vertices.find(oldName);
    if (it == vertices.end())
        return false;

    if (oldName == newName)
        return true;
    if (vertices.find(newName) != vertices.end())
        return false;

    Vertex* v = it->second;
    vertices.erase(it);
    v->setName(newName);
    vertices[newName] = v;
    return true;
}


// Граф - операции с рёбрами
bool Graph::addEdge(const std::string& from, const std::string& to) {
    if (weighted)
        return addEdge(from, to, 0.0);
    if (from.empty() || to.empty())
        return false;

    Vertex* vFrom = getVertex(from);
    Vertex* vTo = getVertex(to);

    if (vFrom == nullptr)
        vFrom = addVertex(from);
    if (vTo == nullptr)
        vTo = addVertex(to);

    for (Edge* e : vFrom->getEdges())
        if (e->getTo() == vTo)
            return false;

    Edge* e = new Edge(vTo, 0.0);
    vFrom->addEdge(e);

    if (!directed) {
        for (Edge* re : vTo->getEdges())
            if (re->getTo() == vFrom)
                return true;
        Edge* back = new Edge(vFrom, 0.0);
        vTo->addEdge(back);
    }
    return true;
}

bool Graph::addEdge(const std::string& from, const std::string& to, double weight) {
    if (!weighted)
        return addEdge(from, to);
    if (from.empty() || to.empty())
        return false;

    Vertex* vFrom = getVertex(from);
    Vertex* vTo = getVertex(to);

    if (vFrom == nullptr)
        vFrom = addVertex(from);
    if (vTo == nullptr)
        vTo = addVertex(to);

    for (Edge* e : vFrom->getEdges()) {
        if (e->getTo() == vTo) {
            e->setWeight(weight);
            if (!directed) {
                for (Edge* re : vTo->getEdges()) {
                    if (re->getTo() == vFrom) {
                        re->setWeight(weight);
                        break;
                    }
                }
            }
            return true;
        }
    }

    Edge* e = new Edge(vTo, weight);
    vFrom->addEdge(e);

    if (!directed) {
        Edge* back = new Edge(vFrom, weight);
        vTo->addEdge(back);
    }
    return true;
}

bool Graph::removeEdge(const std::string& from, const std::string& to) {
    if (from.empty() || to.empty())
        return false;

    Vertex* vFrom = getVertex(from);
    Vertex* vTo = getVertex(to);
    if (vFrom == nullptr || vTo == nullptr)
        return false;

    bool removed = false;
    auto& edges = const_cast<std::vector<Edge*>&>(vFrom->getEdges());
    for (auto it = edges.begin(); it != edges.end(); ) {
        if ((*it)->getTo() == vTo) {
            delete *it;
            it = edges.erase(it);
            removed = true;
        } else {
            ++it;
        }
    }

    if (!directed) {
        auto& backEdges = const_cast<std::vector<Edge*>&>(vTo->getEdges());
        for (auto it = backEdges.begin(); it != backEdges.end(); ) {
            if ((*it)->getTo() == vFrom) {
                delete *it;
                it = backEdges.erase(it);
            } else {
                ++it;
            }
        }
    }

    return removed;
}

bool Graph::hasEdge(const std::string& from, const std::string& to) const {
    if (from.empty() || to.empty())
        return false;

    Vertex* vFrom = getVertex(from);
    Vertex* vTo = getVertex(to);
    if (vFrom == nullptr || vTo == nullptr)
        return false;

    for (Edge* e : vFrom->getEdges())
        if (e->getTo() == vTo)
            return true;
    return false;
}

Edge* Graph::getEdge(const std::string& from, const std::string& to) const {
    if (from.empty() || to.empty())
        return nullptr;

    Vertex* vFrom = getVertex(from);
    Vertex* vTo = getVertex(to);
    if (vFrom == nullptr || vTo == nullptr)
        return nullptr;

    for (Edge* e : vFrom->getEdges())
        if (e->getTo() == vTo)
            return e;
    return nullptr;
}


// Граф - файловые методы
bool Graph::saveToFile(const std::string& filename) const {
    if (filename.empty())
        return false;

    std::ofstream file(GRAPHS_DIR + filename);
    if (!file.is_open())
        return false;

    file << (directed ? 1 : 0) << ' '
         << (weighted ? 1 : 0) << ' '
         << vertices.size() << '\n';

    for (const auto& [name, v] : vertices) {
        file << name << ':';
        for (const Edge* e : v->getEdges()) {
            const Vertex* to = e->getTo();
            if (to == nullptr)
                continue;

            file << ' ' << to->getName();
            if (weighted)
                file << ':' << e->getWeight();
        }
        file << '\n';
    }
    return file.good();
}

bool Graph::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open())
        return false;

    std::string content(
        (std::istreambuf_iterator<char>(in)),
        std::istreambuf_iterator<char>()
    );
    return loadFromString(content);
}

bool Graph::loadFromString(const std::string& content) {
    clear();
    std::istringstream in(content);

    int d, w;
    size_t V = 0;
    if (!(in >> d >> w >> V))
        return false;
    if (d != 0 && d != 1)
        return false;
    if (w != 0 && w != 1)
        return false;

    directed = (d != 0);
    weighted = (w != 0);

    struct PendingEdge { std::string from, to; double weight; };
    std::vector<PendingEdge> pending;

    std::string line;
    getline(in, line);

    for (std::size_t i = 0; i < V; i++) {
        if (!getline(in, line)) {
            for (auto& [name, v] : vertices)
                delete v;
            vertices.clear();
            return false;
        }

        size_t colon = line.find(':');
        if (colon == std::string::npos) {
            for (auto& [name, v] : vertices)
                delete v;
            vertices.clear();
            return false;
        }

        std::string name = line.substr(0, colon);
        while (!name.empty() && isspace(name.back()))
            name.pop_back();
        while (!name.empty() && isspace(name.front()))
            name.erase(name.begin());

        if (name.empty()) {
            for (auto& [name, v] : vertices)
                delete v;
            vertices.clear();
            return false;
        }

        addVertex(name);

        std::istringstream iss(line.substr(colon + 1));
        std::string token;
        while (iss >> token) {
            std::string to;
            double weight = 0.0;

            if (weighted) {
                size_t sep = token.find(':');
                if (sep == std::string::npos) {
                    for (auto& [name, v] : vertices)
                        delete v;
                    vertices.clear();
                    return false;
                }
                to = token.substr(0, sep);
                try {
                    weight = std::stod(token.substr(sep + 1));
                } catch (...) {
                    for (auto& [name, v] : vertices)
                        delete v;
                    vertices.clear();
                    return false;
                }
            } else {
                to = token;
            }

            pending.push_back({name, to, weight});
        }
    }

    for (const auto& e : pending) {
        if (!hasEdge(e.from, e.to)) {
            if (weighted) {
                if (!addEdge(e.from, e.to, e.weight)) {
                    for (auto& [name, v] : vertices)
                        delete v;
                    vertices.clear();
                    return false;
                }
            } else {
                if (!addEdge(e.from, e.to)) {
                    for (auto& [name, v] : vertices)
                        delete v;
                    vertices.clear();
                    return false;
                }
            }
        }
    }
    return true;
}

std::string Graph::toJSON() const {
    json j;
    j["directed"] = directed;
    j["weighted"] = weighted;

    std::map<std::string, int> nameToId;
    json nodes = json::array();
    int id = 0;
    for (const auto& [name, vertex] : vertices) {
        nameToId[name] = id++;
        nodes.push_back({
            {"id", nameToId[name]},
            {"label", name}
        });
    }

    json edges = json::array();
    std::set<std::pair<int, int>> seen;
    for (const auto& [name, vertex] : vertices) {
        int fromId = nameToId.at(name);
        for (const auto& e : vertex->getEdges()) {
            auto it = nameToId.find(e->getTo()->getName());
            if (it == nameToId.end()) continue;
            int toId = it->second;

            if (!directed && fromId > toId) continue;
            if (seen.count({fromId, toId})) continue;
            seen.insert({fromId, toId});

            json edge = {{"source", fromId}, {"target", toId}};
            if (weighted) edge["weight"] = e->getWeight();
            edges.push_back(edge);
        }
    }

    j["nodes"] = nodes;
    j["edges"] = edges;
    return j.dump();
}

void Graph::clear() {
    for (auto& [name, v] : vertices)
        delete v;
    vertices.clear();
    directed = false;
    weighted = false;
}

// Граф - задания
Graph::AdjacencyList Graph::getOutVertices(const std::string& name) const {
    if (!directed)
        throw std::invalid_argument("Граф неориентированный. Метод применим только к орграфам.");
    if (!hasVertex(name))
        throw std::invalid_argument("Вершина не найдена.");

    AdjacencyList res;
    const Vertex* v = getVertex(name);

    for (const Edge* e : v->getEdges()) {
        Vertex* vOut = e->getTo();
        if (v != vOut)
            res.push_back(vOut);
    }

    return res;
}

Graph::AdjacencyList Graph::getNonNeighbors(const std::string& name) const {
    if (!directed)
        throw std::invalid_argument("Граф неориентированный. Метод применим только к орграфам.");
    if (!hasVertex(name))
        throw std::invalid_argument("Вершина не найдена.");

    AdjacencyList res;
    const Vertex* v = getVertex(name);
    
    for (const auto& [otherName, other] : vertices) {
        if (v == other) continue;
        bool neighbor = false;
        
        for (const Edge* e : v->getEdges()) {
            if (e->getTo() == other) {
                neighbor = true;
                break;
            }
        }

        if (!neighbor) {
            for (const Edge* e : other->getEdges()) {
                if (e->getTo() == v) {
                    neighbor = true;
                    break;
                }
            }
        }
        if (!neighbor) res.push_back(other);
    }

    return res;
}

bool Graph::isIsomorphism(const Graph& other) const {
    // Инварианты
    if (directed != other.directed) return false;
    if (weighted != other.weighted) return false;
    if (vertices.size() != other.vertices.size()) return false;
    if (edgeCount() != other.edgeCount()) return false;

    // Мультимножества степеней и весов
    if (outDegreeMultiset() != other.outDegreeMultiset()) return false;
    if (inDegreeMultiset()  != other.inDegreeMultiset()) return false;
    if (weighted && weightMultiset() != other.weightMultiset()) return false;

    // Перебор перестановок
    AdjacencyList v1 = orderedVertices();
    AdjacencyList v2 = other.orderedVertices();

    std::vector<size_t> perm(v2.size());
    for (size_t i = 0; i < perm.size(); i++) perm[i] = i;

    do {
        if (checkMapping(other, v1, v2, perm))
            return true;
    } while (std::next_permutation(perm.begin(), perm.end()));

    return false;
}

std::vector<Graph::Cycle> Graph::getFundamentalCycles() const {
    if (vertices.empty())
        throw std::invalid_argument("Текущий граф пуст.");

    std::unordered_set<Vertex*> visited;
    std::unordered_map<Vertex*, Vertex*> parentMap;
    std::unordered_map<Vertex*, int> depthMap;
    std::vector<Cycle> cycles;

    for (const auto& [name, v] : vertices) {
        if (visited.find(v) == visited.end()) {
            dfsCycles(v, nullptr, 0, visited, parentMap, depthMap, cycles);
        }
    }

    return cycles;
}

Graph::AdjacencyList Graph::getCenter() const {
    if (vertices.empty())
        throw std::invalid_argument("Текущий граф пуст.");
    if (weighted)
        throw std::invalid_argument("Поиск центров допустим только для невзвешенных графов.");

    Eccentricity eccentricity;
    for (const auto& [name, v] : vertices)
        eccentricity[v] = 0;

    calculateEccentricities(eccentricity);

    if (vertices.size() > 1)
        for (const auto& [v, ecc] : eccentricity)
            if (ecc == 0)
                throw std::invalid_argument(
                    "Граф несвязный. Центр определён только для связных графов."
                );

    size_t radius = INT_MAX;
    for (const auto& [v, ecc] : eccentricity)
        radius = std::min(radius, ecc);

    AdjacencyList center;
    for (const auto& [v, ecc] : eccentricity)
        if (ecc == radius)
            center.push_back(v);

    return center;
}

Graph::MST Graph::getMinimumSpanningTree() const {
    if (vertices.empty())
        throw std::invalid_argument("Текущий граф пуст.");
    if (!weighted)
        throw std::invalid_argument("Граф должен быть взвешенным.");
    if (directed)
        throw std::invalid_argument(
            "Алгоритм Краскала применим только к неориентированным графам.");

    std::vector<MSTEdge> edges = collectSortedEdges();

    std::vector<std::string> names;
    names.reserve(vertices.size());
    for (const auto& kv : vertices)
        names.push_back(kv.first);
    DSU dsu(names);

    MST mst;
    mst.reserve(vertices.size() - 1);
    for (const auto& e : edges)
        if (dsu.unionSets(e.from, e.to))
            mst.push_back(e);

    if (mst.size() != vertices.size() - 1)
        throw std::invalid_argument(
            "Граф несвязный. Невозможно построить единый каркас."
        );

    return mst;
}

std::vector<std::vector<double>> Graph::getAllShortestPaths() const {
    if (vertices.empty())
        throw std::invalid_argument("Текущий граф пуст.");
    if (!weighted)
        throw std::invalid_argument("Граф должен быть взвешенным.");

    std::vector<std::vector<double>> res;
    size_t n = vertices.size();
    AdjacencyList ordered = orderedVertices();
    res.assign(n, std::vector<double>(n, INF));

    for (size_t i = 0; i < n; i++) {
        res[i][i] = 0.0;
        for (Edge* e : ordered[i]->getEdges()) {
            size_t j = indexOf(ordered, e->getTo());
            if (j != -1)
                res[i][j] = std::min(res[i][j], e->getWeight());
        }
    }

    for (size_t k = 0; k < n; k++)
        for (size_t i = 0; i < n; i++)
            for (size_t j = 0; j < n; j++)
                if (res[i][k] != INF && res[k][j] != INF)
                    res[i][j] = std::min(res[i][j], res[i][k] + res[k][j]);

    return res;
}

double Graph::hasPathWithinLength(
    const std::string& start, const std::string& end, double L) const
{
    if (vertices.empty())
        throw std::invalid_argument("Текущий граф пуст.");
    if (!weighted)
        throw std::invalid_argument("Граф должен быть взвешенным.");
    if (!hasVertex(start) || !hasVertex(end))
        throw std::invalid_argument("Одна или обе вершины не существуют.");
    if (L < 0.0)
        throw std::invalid_argument("Длина пути не может быть отрицательной.");

    if (start == end) return 0.0;

    using State = std::pair<double, std::string>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    std::unordered_map<std::string, double> dist;
    for (const auto& [name, v] : vertices)
        dist[name] = INF;

    dist[start] = 0.0;
    pq.push({0.0, start});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > L) break;
        if (u == end) return d <= L ? d : -1.0;
        if (d > dist[u]) continue;

        Vertex* uVertex = vertices.at(u);
        for (Edge* e : uVertex->getEdges()) {
            std::string v = e->getTo()->getName();
            double newDist = d + e->getWeight();
            if (newDist < dist[v] && newDist <= L) {
                dist[v] = newDist;
                pq.push({newDist, v});
            }
        }
    }
    return -1.0;
}

std::vector<Graph::Cycle> Graph::getAllNegativeCycles() const {
    if (vertices.empty())
        throw std::invalid_argument("Текущий граф пуст.");
    if (!weighted)
        throw std::invalid_argument("Граф должен быть взвешенным.");

    size_t n = vertices.size();
    AdjacencyList ordered = orderedVertices();

    std::vector<double> dist(n, 0.0);
    bool hasNegative = false;
    for (size_t i = 0; i < n; i++) {
        bool relaxed = false;
        for (size_t j = 0; j < n; j++) {
            Vertex* u = ordered[j];
            for (Edge* e : u->getEdges()) {
                size_t vj = indexOf(ordered, e->getTo());
                if (vj == -1) continue;
                
                double w = e->getWeight();
                if (dist[j] + w < dist[vj]) {
                    dist[vj] = dist[j] + w;
                    relaxed = true;
                    if (i == n - 1) hasNegative = true;
                }
            }
        }
        if (!relaxed) break;
    }
    if (!hasNegative) return {};

    std::vector<Cycle> res;
    std::vector<size_t> path;
    std::vector<bool> inPath(n, false);
    path.reserve(n);

    for (size_t start = 0; start < n; start++) {
        path.clear();
        path.push_back(start);
        inPath[start] = true;
        dfsNegativeCycles(start, start, 0.0, path, inPath, ordered, res);
        inPath[start] = false;
    }
    return res;
}

double Graph::getMaxFlow(const std::string& source, const std::string& sink) const {
    if (vertices.empty())
        throw std::invalid_argument("Текущий граф пуст.");
    if (!directed)
        throw std::invalid_argument("Граф должен быть ориентированным.");
    if (!weighted)
        throw std::invalid_argument("Граф должен быть взвешенным.");
    if (!hasVertex(source) || !hasVertex(sink))
        throw std::invalid_argument("Одна или обе вершины отсутствуют.");

    if (source == sink) return 0.0;

    AdjacencyList ordered = orderedVertices();
    size_t n = ordered.size();
    size_t srcIdx = indexOf(ordered, getVertex(source));
    size_t sinkIdx = indexOf(ordered, getVertex(sink));

    std::vector<std::vector<double>> residual(n, std::vector<double>(n, 0.0));
    for (size_t i = 0; i < n; i++) {
        for (Edge* e : ordered[i]->getEdges()) {
            size_t j = indexOf(ordered, e->getTo());
            residual[i][j] += e->getWeight();
        }
    }

    double maxFlow = 0.0;
    std::vector<size_t> parent(n);

    while (findIncreasingPath(residual, srcIdx, sinkIdx, parent)) {
        double pathFlow = INF;
        for (size_t v = sinkIdx; v != srcIdx; v = parent[v])
            pathFlow = std::min(pathFlow, residual[parent[v]][v]);

        for (size_t v = sinkIdx; v != srcIdx; v = parent[v]) {
            residual[parent[v]][v] -= pathFlow;
            residual[v][parent[v]] += pathFlow;
        }
        maxFlow += pathFlow;
    }

    return maxFlow;
}


// Вспомогательные методы
Graph::AdjacencyList Graph::orderedVertices() const {
    AdjacencyList res;
    res.reserve(vertices.size());
    // Сортируем по имени
    std::vector<std::string> names;
    names.reserve(vertices.size());
    for (const auto& [name, v] : vertices)
        names.push_back(name);
    sort(names.begin(), names.end());
    for (const std::string& n : names)
        res.push_back(vertices.at(n));
    return res;
}

std::vector<size_t> Graph::outDegreeMultiset() const {
    std::vector<size_t> res;
    res.reserve(vertices.size());
    for (const auto& [name, v] : vertices)
        res.push_back(v->getEdges().size());
    sort(res.begin(), res.end());
    return res;
}

std::vector<size_t> Graph::inDegreeMultiset() const {
    std::vector<size_t> res(vertices.size(), 0);
    // Сопоставим каждой вершине индекс в упорядоченном списке
    AdjacencyList order = orderedVertices();
    std::unordered_map<Vertex*, size_t> idx;
    idx.reserve(order.size());
    for (size_t i = 0; i < order.size(); i++)
        idx[order[i]] = i;
    for (const auto& [name, v] : vertices)
        for (Edge* e : v->getEdges())
            res[idx[e->getTo()]]++;
    sort(res.begin(), res.end());
    return res;
}

std::vector<double> Graph::weightMultiset() const {
    std::vector<double> res;
    for (const auto& [name, v] : vertices)
        for (Edge* e : v->getEdges())
            res.push_back(e->getWeight());
    sort(res.begin(), res.end());
    return res;
}

Edge* Graph::findEdge(Vertex* from, Vertex* to) const {
    if (from == nullptr || to == nullptr)
        return nullptr;
    for (Edge* e : from->getEdges())
        if (e->getTo() == to) return e;
    return nullptr;
}

size_t Graph::indexOf(const AdjacencyList& list, Vertex* v) {
    for (size_t i = 0; i < list.size(); i++)
        if (list[i] == v) return i;
    return static_cast<size_t>(-1);
}

bool Graph::checkMapping(const Graph& other,
                         const std::vector<Vertex*>& v1,
                         const std::vector<Vertex*>& v2,
                         const std::vector<size_t>& perm) const {
    for (size_t i = 0; i < v1.size(); i++) {
        for (Edge* e : v1[i]->getEdges()) {
            size_t j = indexOf(v1, e->getTo());
            if (j == static_cast<size_t>(-1)) return false;

            Vertex* from2 = v2[perm[i]];
            Vertex* to2 = v2[perm[j]];

            Edge* e2 = other.findEdge(from2, to2);
            if (e2 == nullptr) return false;
            if (weighted && abs(e2->getWeight() - e->getWeight()) > 1e-9)
                return false;
        }
    }
    return true;
}

void Graph::dfsCycles(Vertex* curr, Vertex* p, int d,
                      std::unordered_set<Vertex*>& visited,
                      std::unordered_map<Vertex*, Vertex*>& parentMap,
                      std::unordered_map<Vertex*, int>& depthMap,
                      std::vector<Cycle>& cycles) const {
    visited.insert(curr);
    parentMap[curr] = p;
    depthMap[curr] = d;

    for (Edge* e : curr->getEdges()) {
        Vertex* next = e->getTo();

        // фундаментальный цикл длины 1
        if (next == curr) {
            std::string name = curr->getName();
            cycles.push_back({name, name});
            continue;
        }

        // ребро к прямому родителю в дереве обхода - не хорда
        if (next == p) continue;

        if (visited.count(next)) {
            // нашли хорду curr - next
            if (depthMap[curr] > depthMap[next]) {
                std::vector<std::string> cycle;
                Vertex* temp = curr;

                // восстанавливаем цикл подъёмом по дереву от curr к next
                while (temp != nullptr) {
                    cycle.push_back(temp->getName());
                    if (temp == next) break;
                    temp = parentMap.at(temp);
                }

                // для орграфа разворачиваем путь, чтобы он был по направлению ребер
                if (directed)
                    reverse(cycle.begin(), cycle.end());

                cycle.push_back(cycle.front());
                cycles.push_back(cycle);
            }
        } else {
            // ребро остовного дерева - идём глубже
            dfsCycles(next, curr, d + 1, visited, parentMap, depthMap, cycles);
        }
    }
}

void Graph::calculateEccentricities(Eccentricity& eccentricity) const {
    // для каждой вершины u запускаем bfs и обновляем эксцентриситеты
    for (const auto& [name, u] : vertices) {
        Eccentricity dist;
        std::queue<Vertex*> queue;
        
        dist[u] = 0;
        queue.push(u);
        
        while (!queue.empty()) {
            Vertex* curr = queue.front();
            queue.pop();
            
            size_t d = dist[curr];
            
            for (Edge* e : curr->getEdges()) {
                Vertex* next = e->getTo();
                if (dist.find(next) == dist.end()) {
                    dist[next] = d + 1;
                    queue.push(next);
                }
            }
        }
        
        for (const auto& [v, d] : dist)
            if (v != u)
                eccentricity[v] = std::max(eccentricity[v], d);
    }
}

void Graph::dfsNegativeCycles(
    size_t start, size_t cur, double curWeight,
    std::vector<size_t>& path, std::vector<bool>& inPath,
    const AdjacencyList& ordered, std::vector<Cycle>& res) const
{
    Vertex* u = ordered[cur];
    for (Edge* e : u->getEdges()) {
        size_t next = indexOf(ordered, e->getTo());
        if (next == -1) continue;
        if (next < start) continue;

        if (next == start) {
            if (curWeight + e->getWeight() < 0) {
                std::vector<std::string> cycle;
                cycle.reserve(path.size() + 1);
                for (size_t i : path)
                    cycle.push_back(ordered[i]->getName());
                cycle.push_back(ordered[start]->getName());
                res.push_back(move(cycle));
            }
            continue;
        }
        if (inPath[next]) continue;

        path.push_back(next);
        inPath[next] = true;

        dfsNegativeCycles(
            start, next, curWeight + e->getWeight(),
            path, inPath, ordered, res
        );

        inPath[next] = false;
        path.pop_back();
    }
}

bool Graph::findIncreasingPath(
    const std::vector<std::vector<double>>& residual,
    size_t source, size_t sink, std::vector<size_t>& parent)
{
    size_t n = residual.size();
    std::vector<bool> visited(n, false);
    std::queue<size_t> queue;

    queue.push(source);
    visited[source] = true;
    parent[source] = -1;

    while (!queue.empty()) {
        size_t u = queue.front();
        queue.pop();

        for (size_t v = 0; v < n; v++) {
            if (!visited[v] && residual[u][v] > 1e-9) {
                visited[v] = true;
                parent[v] = u;
                if (v == sink) return true;
                queue.push(v);
            }
        }
    }
    return false;
}


// Дополнительное
namespace {
    std::string formatNumber(double v) {
        std::ostringstream oss;
        oss << v;
        return oss.str();
    }
}

std::vector<Graph::MSTEdge> Graph::collectSortedEdges() const {
    std::set<std::tuple<double, std::string, std::string>> edges;
    for (const auto& [name, v] : vertices) {
        for (Edge* e : v->getEdges()) {
            const std::string& other = e->getTo()->getName();
            if (name <= other)
                edges.emplace(e->getWeight(), name, other);
        }
    }
    std::vector<MSTEdge> result;
    result.reserve(edges.size());
    for (const auto& [weight, from, to] : edges)
        result.push_back({from, to, weight});
    return result;
}

json Graph::visualizeKruskalSteps() const {
    if (vertices.empty())
        throw std::invalid_argument("Текущий граф пуст.");
    if (!weighted)
        throw std::invalid_argument("Граф должен быть взвешенным.");
    if (directed)
        throw std::invalid_argument(
            "Алгоритм Краскала применим только к неориентированным графам.");

    std::vector<MSTEdge> edges = collectSortedEdges();

    auto pack = [](const MSTEdge& e) {
        return json{{"from", e.from}, {"to", e.to}, {"weight", e.weight}};
    };
    auto packVec = [&pack](const std::vector<MSTEdge>& v) {
        json arr = json::array();
        for (const auto& e : v) arr.push_back(pack(e));
        return arr;
    };

    std::vector<MSTEdge> mst, rejected;
    double total = 0.0;

    std::vector<std::string> names;
    names.reserve(vertices.size());
    for (const auto& kv : vertices)
        names.push_back(kv.first);
    DSU dsu(names);

    json steps = json::array();

    steps.push_back({
        {"action", "init"},
        {"message", "Начинаем алгоритм Краскала. Рёбер: " +
                    std::to_string(edges.size()) + "."},
        {"mstEdges", json::array()},
        {"rejectedEdges", json::array()},
        {"currentEdge", nullptr},
        {"totalWeight", 0.0}
    });

    for (const auto& e : edges) {
        steps.push_back({
            {"action", "consider"},
            {"message", "Рассматриваем ребро " + e.from + "-" + e.to +
                        " (вес " + formatNumber(e.weight) + ")"},
            {"mstEdges", packVec(mst)},
            {"rejectedEdges", packVec(rejected)},
            {"currentEdge", pack(e)},
            {"totalWeight", total}
        });

        if (dsu.unionSets(e.from, e.to)) {
            mst.push_back(e);
            total += e.weight;
            steps.push_back({
                {"action", "accept"},
                {"message", "Ребро " + e.from + "-" + e.to +
                            " добавлено в каркас. Общий вес: " +
                            formatNumber(total)},
                {"mstEdges", packVec(mst)},
                {"rejectedEdges", packVec(rejected)},
                {"currentEdge", pack(e)},
                {"totalWeight", total}
            });
        } else {
            rejected.push_back(e);
            steps.push_back({
                {"action", "reject"},
                {"message", "Ребро " + e.from + "-" + e.to +
                            " отклонено: создаёт цикл."},
                {"mstEdges", packVec(mst)},
                {"rejectedEdges", packVec(rejected)},
                {"currentEdge", pack(e)},
                {"totalWeight", total}
            });
        }
    }

    bool connected = (mst.size() + 1 == vertices.size());
    std::string finalMsg = connected
        ? "Готово. Каркас построен. Общий вес: " + formatNumber(total) + "."
        : "Готово. Граф несвязный — построен минимальный остовный лес. "
          "Общий вес: " + formatNumber(total) + ".";

    steps.push_back({
        {"action", "done"},
        {"message", finalMsg},
        {"mstEdges", packVec(mst)},
        {"rejectedEdges", packVec(rejected)},
        {"currentEdge", nullptr},
        {"totalWeight", total}
    });

    return steps;
}
