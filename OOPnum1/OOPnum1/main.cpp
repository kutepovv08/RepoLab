#include <iostream>
#include "Parabola.h"

int main() {
    std::setlocale(LC_ALL, "Russian");
    std::cout << "=== Тестирование коммита №2 ===\n";

    Parabola p(1.0, -2.0, 1.0);
    Point v = p.getVertex();

    std::cout << "Уравнение: " << p << "\n";
    std::cout << "Вершина находится в точке: (" << v.x << ", " << v.y << ")\n";
    std::cout << "Направление ветвей параболы: " << p.getDirection() << "\n";

    return 0;
}
