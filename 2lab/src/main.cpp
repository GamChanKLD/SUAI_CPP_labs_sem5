#include <exception>
#include <iostream>
#include "Menu.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        Menu menu;
        menu.run();
    } catch (const std::exception& e) {
        std::cout << "\nПрограмма завершена: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
