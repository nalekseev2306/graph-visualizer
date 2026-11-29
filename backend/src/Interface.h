// Interface.h
#pragma once

#include "Graph.h"

#include <iostream>
#include <limits>
#include <string>


class Interface {
public:
    Interface();

    void run();

private:
    Graph graph_;   // текущий редактируемый граф

    std::vector<std::string>
        getSortedVerticesNames(const Graph::VertexMap& vertices) const;

    void printHeader() const;
    void printGraph() const;
    void printMenu() const;

    void createGraph();
    void addVertex();
    void removeVertex();
    void renameVertex();
    void addEdge();
    void removeEdge();
    void saveToFile();
    void loadFromFile();

    void printOutVertices(); // задание 2
    void printNonNeighbors(); // задание 3
    void checkIsomorphism(); // задание 4
    void printFundamentalCycles(); // задание 5
    void printCenters(); // задание 6
    void printMST(); // задание 7
    void printShortestPairPaths(); // задание 8
    void checkPathWithinLength(); // задание 9
    void printAllNegativeCycles(); // задание 10
    void printMaxFlow(); // задание 11

    static std::string readLine(const std::string& str);
    static int readInt(const std::string& str);
    static double readDouble(const std::string& str);
    static bool readYesNo(const std::string& str);

    static void clearInput();
};
