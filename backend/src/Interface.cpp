#include "Interface.h"

#include <iomanip>
#include <algorithm>
#include <sstream>


// Конструктор
Interface::Interface() : graph_() {}


// Запуск
void Interface::run() {
    while (true) {
        system("cls");
        printHeader();
        printGraph();
        printMenu();

        int choice = readInt("Ваш выбор: ");

        switch (choice) {
            case 1: createGraph(); break;
            case 2: addVertex(); break;
            case 3: removeVertex(); break;
            case 4: renameVertex(); break;
            case 5: addEdge(); break;
            case 6: removeEdge(); break;
            case 7: saveToFile(); break;
            case 8: loadFromFile(); break;
            case 9: printOutVertices(); break;
            case 10: printNonNeighbors(); break;
            case 11: checkIsomorphism(); break;
            case 12: printFundamentalCycles(); break;
            case 13: printCenters(); break;
            case 14: printMST(); break;
            case 15: printShortestPairPaths(); break;
            case 16: checkPathWithinLength(); break;
            case 17: printAllNegativeCycles(); break;
            case 18: printMaxFlow(); break;
            case 0:
                std::cout << "Выход.\n"; return ;
            default:
                std::cout << "Неизвестный пункт. Попробуйте снова.\n";
        }

        std::cout << "\nНажмите Enter, чтобы продолжить...";
        std::cin.get();
    }
}

std::vector<std::string> Interface::getSortedVerticesNames(
    const Graph::VertexMap& vertices
) const {
    std::vector<std::string> names;
    
    names.reserve(vertices.size());
    for (const auto& [name, v] : vertices)
        names.push_back(name);
    std::sort(names.begin(), names.end());

    return names;
}


// Печать
void Interface::printHeader() const {
    std::cout << "========================================\n";
    std::cout << "  Текущий граф\n";
    std::cout << "  Тип: " << (graph_.isDirected() ? "ориентированный" : "неориентированный")
              << ", " << (graph_.isWeighted() ? "взвешенный" : "невзвешенный") << '\n';
    std::cout << "  Вершин: " << graph_.vertexCount()
              << ", рёбер: " << graph_.edgeCount() << '\n';
    std::cout << "========================================\n";
}

void Interface::printGraph() const {
    const auto& vertices = graph_.getVertices();
    if (vertices.empty()) {
        std::cout << "(граф пуст)\n";
        return;
    }

    std::vector<std::string> names = getSortedVerticesNames(vertices);

    for (const std::string& name : names) {
        const Vertex* v = vertices.at(name);
        std::cout << "  " << name;
        if (v->getEdges().empty()) {
            std::cout << " (без рёбер)\n";
            continue;
        }
        std::cout << " -> ";
        bool first = true;
        for (const Edge* e : v->getEdges()) {
            if (!first) std::cout << ", ";
            first = false;
            std::cout << e->getTo()->getName();
            if (graph_.isWeighted())
                std::cout << " (" << e->getWeight() << ")";
        }
        std::cout << '\n';
    }
}

void Interface::printMenu() const {
    std::cout << "\n====Меню====\n"
              << " 1. Создать новый граф\n"
              << " 2. Добавить вершину\n"
              << " 3. Удалить вершину\n"
              << " 4. Переименовать вершину\n"
              << " 5. Добавить ребро\n"
              << " 6. Удалить ребро\n"
              << " 7. Сохранить в файл\n"
              << " 8. Загрузить из файла\n"
              << " 9. Получить выходящие вершины\n"
              << "10. Получить не смежные вершины\n"
              << "11. Проверить на изоморфизм\n"
              << "12. Фундаментальное множество циклов\n"
              << "13. Центр графа\n"
              << "14. Каркас (Краскал)\n"
              << "15. Расстояние между всеми парами вершин\n"
              << "16. Расстояние между веришнами не более L\n"
              << "17. Отрицательные циклы\n"
              << "18. Максимальный поток Форд-Фалкерсон\n"
              << " 0. Выход\n";
}


// Пункты меню
void Interface::createGraph() {
    std::cout << "\nСоздание нового графа\n";
    bool directed = readYesNo("Ориентированный? (y/n): ");
    bool weighted = readYesNo("Взвешенный? (y/n): ");

    graph_ = Graph(directed, weighted);
    std::cout << "Граф создан. Все старые данные удалены.\n";
}

void Interface::addVertex() {
    std::string name = readLine("Имя новой вершины: ");
    if (name.empty()) {
        std::cout << "Имя не может быть пустым.\n";
        return;
    }
    if (graph_.hasVertex(name)) {
        std::cout << "Вершина с таким именем уже существует.\n";
        return;
    }
    graph_.addVertex(name);
    std::cout << "Вершина \"" << name << "\" добавлена.\n";
}

void Interface::removeVertex() {
    std::string name = readLine("Имя вершины для удаления: ");
    if (graph_.removeVertex(name))
        std::cout << "Вершина \"" << name << "\" удалена.\n";
    else
        std::cout << "Вершина не найдена.\n";
}

void Interface::renameVertex() {
    std::string oldName = readLine("Текущее имя: ");
    std::string newName = readLine("Новое имя: ");
    if (graph_.renameVertex(oldName, newName))
        std::cout << "Переименовано: \"" << oldName << "\" -> \"" << newName << "\".\n";
    else
        std::cout << "Не удалось переименовать (нет вершины или имя занято).\n";
}

void Interface::addEdge() {
    std::string from = readLine("Откуда: ");
    std::string to = readLine("Куда: ");

    bool ok = false;
    if (graph_.isWeighted()) {
        double w = readDouble("Вес: ");
        ok = graph_.addEdge(from, to, w);
    }
    else
        ok = graph_.addEdge(from, to);

    if (ok)
        std::cout << "Ребро добавлено.\n";
    else
        std::cout << "Не удалось добавить ребро (возможно, оно уже есть).\n";
}

void Interface::removeEdge() {
    std::string from = readLine("Откуда: ");
    std::string to   = readLine("Куда: ");
    if (graph_.removeEdge(from, to))
        std::cout << "Ребро удалено.\n";
    else
        std::cout << "Ребро не найдено.\n";
}

void Interface::saveToFile() {
    std::string filename = readLine("Имя файла: ");
    if (graph_.saveToFile(filename))
        std::cout << "Сохранено в " << filename << '\n';
    else
        std::cout << "Не удалось сохранить.\n";
}

void Interface::loadFromFile() {
    std::string filename = readLine("Имя файла: ");
    if (graph_.loadFromFile(filename))
        std::cout << "Загружено из " << filename << '\n';
    else
        std::cout << "Не удалось загрузить (файл не найден или повреждён).\n";
}


// Задания
void Interface::printOutVertices() {
    std::string name = readLine("Имя вершины: ");
    if (!graph_.isDirected())
        std::cout << "Граф неориентированный.\n";
    else if (graph_.hasVertex(name)) {
        Graph::AdjacencyList verts = graph_.getOutVertices(name);
        std::cout << name << " - ";
        if (verts.empty()) {
            std::cout << "(без вершин)\n";
            return ;
        }
        bool first = true;
        for (const Vertex* v : verts) {
            if (!first) std::cout << ", ";
            first = false;
            std::cout << v->getName();
        }
        std::cout << '\n';
    }
    else
        std::cout << "Вершина не найдена.\n";
}

void Interface::printNonNeighbors() {
    std::string name = readLine("Имя вершины: ");
    if (!graph_.isDirected())
        std::cout << "Граф неориентированный.\n";
    else if (graph_.hasVertex(name)) {
        Graph::AdjacencyList verts = graph_.getNonNeighbors(name);
        std::cout << name << " - ";
        if (verts.empty()) {
            std::cout << "(без не смежных)\n";
            return ;
        }
        bool first = true;
        for (const Vertex* v : verts) {
            if (!first) std::cout << ", ";
            first = false;
            std::cout << v->getName();
        }
        std::cout << '\n';
    }
    else
        std::cout << "Вершина не найдена.\n";
}

void Interface::checkIsomorphism() {
    if (graph_.getVertices().size() == 0) {
        std::cout << "Текущий граф не загружен.\n";
        return ;
    }

    Graph other;
    std::string filename = readLine("Имя файла: ");
    if (other.loadFromFile(filename))
        std::cout << "Загружено из " << filename << '\n';
    else {
        std::cout << "Не удалось загрузить (файл не найден или повреждён).\n";
        return ;
    }

    if (graph_.isIsomorphism(other))
        std:: cout << "Текущий граф изоморфен графу " << filename << '\n';
    else
        std:: cout << "Текущий граф неизоморфен графу " << filename << '\n';
}

void Interface::printFundamentalCycles() {
    if (graph_.getVertices().size() == 0) {
        std::cout << "Текущий граф не загружен.\n";
        return ;
    }

    std::vector<Graph::Cycle> cycles = graph_.getFundamentalCycles();
    std::cout << "Фундаментальные циклы:\n";
    for (const auto& c : cycles)
    {
        bool first = true;
        for (const std::string& name : c) {
            if (!first) std::cout << " - ";
            first = false;
            std::cout << name;
        }
        std::cout << '\n';
    }
}

void Interface::printCenters() {
    if (graph_.getVertices().size() == 0) {
        std::cout << "Текущий граф не загружен.\n";
        return ;
    }
    if (graph_.isWeighted()) {
        std::cout << "Поиск центров допустим только для невзвешенных графов.\n";
        return ;
    }

    try {
        Graph::AdjacencyList centers = graph_.getCenter();
        bool first = true;
        std::cout << "Центр графа:\n";
        for (const auto& v : centers)
        {
            if (!first) std::cout << ", ";
            first = false;
            std::cout << v->getName();
        }
        std::cout << '\n';
    }
    catch(const std::exception& e) {
        std::cout << "Граф несвязный.\n";
        return ;
    }
}

void Interface::printMST() {
    if (graph_.getVertices().empty()) {
        std::cout << "Текущий граф пуст.\n";
        return;
    }
    if (!graph_.isWeighted()) {
        std::cout << "Граф должен быть взвешенным.\n";
        return;
    }
    if (graph_.isDirected()) {
        std::cout << "Алгоритм Краскала применим только к неориентированным графам.\n";
        return;
    }

    try {
        Graph::MST mst = graph_.getMinimumSpanningTree();
        double totalWeight = 0.0;

        std::cout << "\nКаркас минимального веса:\n";
        if (mst.empty())
            std::cout << "Граф из одной вершины без рёбер.\n";
        else {
            for (const auto& edge : mst) {
                std::cout << edge.from << " - " << edge.to
                          << " (вес: " << edge.weight << ")\n";
                totalWeight += edge.weight;
            }
        }
        std::cout << "Общий вес каркаса: " << totalWeight << "\n";
    }
    catch(const std::exception& e) {
        std::cout << "Граф несвязный.\n";
        return ;
    }
}

void Interface::printShortestPairPaths() {
    if (graph_.getVertices().empty()) {
        std::cout << "Текущий граф пуст.\n";
        return;
    }
    if (!graph_.isWeighted()) {
        std::cout << "Граф должен быть взвешенным.\n";
        return;
    }

    auto dist = graph_.getAllShortestPaths();
    auto ordered = getSortedVerticesNames(graph_.getVertices());

    std::cout << "\nМатрица кратчайших расстояний:\n";
    std::cout << std::setw(6) << " ";
    for (const std::string name : ordered)
        std::cout << std::setw(6) << name;
    std::cout << "\n";

    for (size_t i = 0; i < ordered.size(); i++) {
        std::cout << std::setw(6) << ordered[i];
        for (size_t j = 0; j < ordered.size(); j++)
            if (dist[i][j] == Graph::INF)
                std::cout << std::setw(6) << "INF";
            else
                std::cout << std::setw(6) << std::fixed << std::setprecision(2)
                          << dist[i][j];
        std::cout << "\n";
    }    
}

void Interface::checkPathWithinLength() {
    if (graph_.getVertices().empty()) {
        std::cout << "Текущий граф пуст.\n";
        return;
    }
    if (!graph_.isWeighted()) {
        std::cout << "Граф должен быть взвешенным.\n";
        return;
    }

    std::string start = readLine("Начальная вершина: ");
    std::string end = readLine("Конечная вершина: ");
    
    if (!graph_.hasVertex(start) || !graph_.hasVertex(end)) {
        std::cout << "Одна или обе вершины не существуют.\n";
        return;
    }

    double L = readDouble("Допустимая длина пути: ");
    if (L < 0.0) {
        std::cout << "Длина пути не может быть отрицательной.\n";
        return;
    }

    double dist = graph_.hasPathWithinLength(start, end, L);
    std::cout << "\nРезультат:\n";
    if (dist != -1.0)
        std::cout << "Путь длиной не более " << L << " СУЩЕСТВУЕТ. "
                  << "Длина пути - " << dist << "\n";
    else
        std::cout << "Путь длиной не более " << L << " НЕ СУЩЕСТВУЕТ.\n";
}

void Interface::printAllNegativeCycles() {
    if (graph_.getVertices().size() == 0) {
        std::cout << "Текущий граф не загружен.\n";
        return ;
    }
    if (!graph_.isWeighted()) {
        std::cout << "Граф должен быть взвешенным.\n";
        return;
    }

    std::vector<Graph::Cycle> cycles = graph_.getAllNegativeCycles();
    std::cout << "Отрицательные циклы:\n";
    if (cycles.empty())
        std::cout << "Отсутствуют\n";
    else {
        for (const auto& c : cycles)
        {
            bool first = true;
            for (const std::string& name : c) {
                if (!first) std::cout << " - ";
                first = false;
                std::cout << name;
            }
            std::cout << '\n';
        }
    }
}

void Interface::printMaxFlow() {
    if (graph_.getVertices().size() == 0) {
        std::cout << "Текущий граф не загружен.\n";
        return ;
    }
    if (!graph_.isDirected()) {
        std::cout << "Граф должен быть ориентированным.\n";
        return;
    }
    if (!graph_.isWeighted()) {
        std::cout << "Граф должен быть взвешенным.\n";
        return;
    }
    
    std::string source = readLine("Начальная вершина: ");
    std::string sink = readLine("Конечная вершина: ");
    if (!graph_.hasVertex(source) || !graph_.hasVertex(sink)) {
        std::cout << "Одна или обе вершины отсутствуют.\n";
        return;
    }
    else {
        double flow = graph_.getMaxFlow(source, sink);
        std::cout << "Максимальное поток: " << flow << "\n";
    }
}


// Утилиты ввода
std::string Interface::readLine(const std::string& str) {
    std::cout << str;
    std::string line;
    getline(std::cin, line);
    auto isSpace = [](unsigned char c) { return std::isspace(c); };
    while (!line.empty() && isSpace(line.front())) line.erase(line.begin());
    while (!line.empty() && isSpace(line.back()))  line.pop_back();
    return line;
}

int Interface::readInt(const std::string& str) {
    while (true) {
        std::cout << str;
        std::string line;
        getline(std::cin, line);
        try {
            std::size_t pos = 0;
            int value = std::stoi(line, &pos);
            if (pos != line.size()) throw std::invalid_argument("extra");
            return value;
        } catch (...) {
            std::cout << "Пожалуйста, введите целое число.\n";
        }
    }
}

double Interface::readDouble(const std::string& str) {
    while (true) {
        std::cout << str;
        std::string line;
        getline(std::cin, line);
        try {
            std::size_t pos = 0;
            double value = std::stod(line, &pos);
            if (pos != line.size()) throw std::invalid_argument("extra");
            return value;
        } catch (...) {
            std::cout << "Пожалуйста, введите число.\n";
        }
    }
}

bool Interface::readYesNo(const std::string& str) {
    while (true) {
        std::cout << str;
        std::string line;
        getline(std::cin, line);
        if (!line.empty()) {
            char c = static_cast<char>(std::tolower(static_cast<unsigned char>(line[0])));
            if (c == 'y' || c == 'д' || c == '1') return true;
            if (c == 'n' || c == 'н' || c == '0') return false;
        }
        std::cout << "Ответьте y или n.\n";
    }
}

void Interface::clearInput() {
    std::cin.clear();
    std::cin.ignore();
}
