#include <iostream>
#include <cmath>
#include "Parabola.h"

bool isClose(double v1, double v2) {
    return std::abs(v1 - v2) < 1e-6;
}

void printTestResult(const std::string& testName, bool condition) {
    std::cout << testName << ": " << (condition ? "[УСПЕШНО]" : "[ОШИБКА]") << "\n";
}

int main() {
    std::setlocale(LC_ALL, "Russian");
    std::cout << "=== ЗАПУСК ===\n\n";

    // Создаем параболу для тестов: x = y^2 - 2y + 1
    Parabola p(1.0, -2.0, 1.0);

    // 1 и 2) Тест конструктора и вывода уравнения
    std::cout << "1, 2) Создано уравнение: " << p << "\n";

    // 3) Тест аксессоров (Геттеры/Сеттеры)
    printTestResult("3) Тест геттера getA()", isClose(p.getA(), 1.0));

    // 4) Нахождение вершины параболы (0, 1)
    Point v = p.getVertex();
    printTestResult("4) Расчет вершины (0, 1)", isClose(v.x, 0.0) && isClose(v.y, 1.0));

    // 5) Нахождение направления ветвей
    printTestResult("5) Направление ветвей (Вправо)", p.getDirection() == "Вправо");

    // 6) Проверка пересечения с осью Oy
    printTestResult("6) Пересечение с Oy (Должно быть true)", p.intersectsOy() == true);

    // 7) Нахождение координат фокуса (0.25, 1)
    Point f = p.getFocus();
    printTestResult("7) Координаты фокуса (0.25, 1)", isClose(f.x, 0.25) && isClose(f.y, 1.0));

    // 8) Проверка принадлежности точки параболе
    Point ptOn{ 1.0, 0.0 };
    printTestResult("8) Точка (1, 0) принадлежит параболе", p.isPointOnParabola(ptOn) == true);

    // 9) Нахождение фокусного расстояния точки параболы (до фокуса)
    double dist = p.getFocalDistanceToPoint(ptOn);
    printTestResult("9) Фокусное расстояние точки равно 1.25", isClose(dist, 1.25));

    // 10) Нахождение количества точек пересечения двух парабол
    Parabola p2(-1.0, 2.0, 1.0);
    int count = p.getIntersectionPointsCount(p2);
    printTestResult("10) Количество точек пересечения двух парабол (2)", count == 2);

    // 11) Проверка пересечения с прямой ax + by + c = 0
    Line l1{ 1.0, -1.0, -1.0 };
    printTestResult("11) Пересечение с прямой x - y - 1 = 0 (true)", p.intersectsLine(l1) == true);

    // 12) Расстояние от фокуса до директрисы
    double pDist = p.getFocusToDirectrixDistance();
    printTestResult("12) Расстояние от фокуса до директрисы (0.5)", isClose(pDist, 0.5));

    // 13) Нахождение уравнения касательной к точке параболы
    Line tangent = p.getTangentLine(ptOn);
    printTestResult("13) Уравнение касательной (Коэффициент A=1)", isClose(tangent.a, 1.0));
    std::cout << "    Уравнение полученной касательной: " << tangent.a << "x + (" << tangent.b << ")y + (" << tangent.c << ") = 0\n";

    // Проверка защитных механизмов класса
    std::cout << "\nПроверка внутренней защиты класса:\n";
    Parabola wrongParabola(0.0, 1.0, 1.0);
    printTestResult("Тест исправления коэффициента a=0 на a=1.0", isClose(wrongParabola.getA(), 1.0));

    std::cout << "\n=== ТЕСТИРОВАНИЕ ЗАВЕРШЕНО ===\n";
    return 0;
}
