#include "DSU.h"

DSU::DSU() : componentCount(0) {}

DSU::DSU(const std::vector<std::string>& elements) : componentCount(0) {
    parent.reserve(elements.size());
    rank.reserve(elements.size());
    for (const auto& v : elements)
        makeSet(v);
}

void DSU::makeSet(const std::string& v) {
    if (parent.find(v) != parent.end())
        return ;
    parent[v] = v;
    rank[v] = 0;
    componentCount++;
}

std::string DSU::findSet(const std::string& v) {
    auto it = parent.find(v);
    if (it == parent.end())
        return v;
    if (it->second == v)
        return v;
    it->second = findSet(it->second);
    return it->second;
}

bool DSU::unionSets(const std::string& a, const std::string& b) {
    std::string rootA = findSet(a);
    std::string rootB = findSet(b);

    if (rootA == rootB)
        return false;

    int rankA = rank[rootA];
    int rankB = rank[rootB];
    if (rankA < rankB)
        parent[rootA] = rootB;
    else if (rankA > rankB)
        parent[rootB] = rootA;
    else {
        parent[rootB] = rootA;
        rank[rootA]++;
    }
    componentCount--;
    return true;
}
