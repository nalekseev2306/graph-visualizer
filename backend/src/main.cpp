#include "server.h"
#include <iostream>
#include <windows.h>


int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    try {
        std::cout << "Запуск сервера..." << std::endl;
        
        GraphServer server(8080);
        server.start();
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
