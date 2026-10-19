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

private:
    double a_;
    double b_;
    double c_;
};
