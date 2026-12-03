cmake_minimum_required(VERSION 3.10)
project(GraphServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(graph_server
    src/main.cpp
    src/Server.cpp
    src/Graph.cpp
    src/DSU.cpp
)

# Для Windows: подключаем ws2_32 (Winsock)
if(WIN32)
    target_link_libraries(graph_server ws2_32)
endif()
