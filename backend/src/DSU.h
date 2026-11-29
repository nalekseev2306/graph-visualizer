#pragma once

#include <string>
#include <unordered_map>
#include <vector>


class DSU {
private:
    std::unordered_map<std::string, std::string> parent;
    std::unordered_map<std::string, int> rank;
    size_t componentCount;

public:
    DSU();
    DSU(const std::vector<std::string>& elements);

    // Создаёт множество из одного элемента
    void makeSet(const std::string& v);
    // Находит корень представителя множества
    std::string findSet(const std::string& v);
    // Объединяет два множества по рангу
    bool unionSets(const std::string& a, const std::string& b);
    size_t getComponentCount() const { return componentCount; }
};
