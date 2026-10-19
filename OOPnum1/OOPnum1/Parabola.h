#pragma once
#include <iostream>
#include <string>

struct Point {
    double x, y;
};

struct Line {
    double a, b, c;
};

class Parabola {
public:
    // 1) Конструкторы
    Parabola();
    Parabola(double a, double b, double c);

    // 2) Ввод/Вывод
    friend std::ostream& operator<<(std::ostream& os, const Parabola& p);
    friend std::istream& operator>>(std::istream& is, Parabola& p);

    // 3) Аксессоры 
    double getA() const;
    double getB() const;
    double getC() const;
    void setA(double a);
    void setB(double b);
    void setC(double c);
    // 4) Нахождение вершины параболы
    Point getVertex() const;

    // 5) Направление ветвей
    std::string getDirection() const;

    // 6) Проверка, пересекает ли парабола ось Оy
    bool intersectsOy() const;

    // 7) Нахождение координат фокуса
    Point getFocus() const;

    // 8) Проверка принадлежности точки параболе
    bool isPointOnParabola(const Point& pt) const;

    // 9) Нахождение фокусного расстояния точки параболы
    double getFocalDistanceToPoint(const Point& pt) const;

private:
    double a_;
    double b_;
    double c_;
};
