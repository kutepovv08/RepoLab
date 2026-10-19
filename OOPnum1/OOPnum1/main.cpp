#include <iostream>
#include "Parabola.h"

int main() {
    std::setlocale(LC_ALL, "RU");
    std::cout << "=== Тестирование коммита №1 ===\n";
    Parabola p(2.0, -4.0, 1.0);
    std::cout << "Базовый объект: " << p << "\n";
    return 0;
}
