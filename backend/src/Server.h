#pragma once


class GraphServer {
private:
    int port;

public:
    GraphServer(int port_);
    void start();
};
