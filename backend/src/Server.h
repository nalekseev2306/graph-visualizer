#pragma once

#include "Graph.h"


class GraphServer {
private:
    int port;
    Graph graph_;

public:
    GraphServer(int port_);
    void start();
};
