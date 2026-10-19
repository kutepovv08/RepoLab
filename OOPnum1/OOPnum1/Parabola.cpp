#include "Parabola.h"
#include <cmath>

const double EPSILON = 1e-9;

bool isZero(double val) {
    return std::abs(val) < EPSILON;
}

Parabola::Parabola() : a_(1.0), b_(0.0), c_(0.0) {}

Parabola::Parabola(double a, double b, double c) : a_(a), b_(b), c_(c) {
    if (isZero(a_)) {
        std::cout << "[Предупреждение]: Коэффициент 'a' не может быть 0. Установлено значение 1.0\n";
        a_ = 1.0;
    }
}

std::ostream& operator<<(std::ostream& os, const Parabola& p) {
    os << "x = " << p.a_ << "y^2 + " << p.b_ << "y + " << p.c_;
    return os;
}

std::istream& operator>>(std::istream& is, Parabola& p) {
    double tempA, tempB, tempC;
    if (is >> tempA >> tempB >> tempC) {
        if (isZero(tempA)) {
            std::cout << "[Предупреждение]: Коэффициент 'a' не может быть 0. Оставлено прежнее значение.\n";
        }
        else {
            p.a_ = tempA;
            p.b_ = tempB;
            p.c_ = tempC;
        }
    }
    return is;
}

double Parabola::getA() const { return a_; }
double Parabola::getB() const { return b_; }
double Parabola::getC() const { return c_; }

void Parabola::setA(double a) {
    if (isZero(a)) {
        std::cout << "[Предупреждение]: Коэффициент 'a' не может быть 0. Смена коэффициента отклонена.\n";
        return;
    }
    a_ = a;
}
void Parabola::setB(double b) { b_ = b; }
void Parabola::setC(double c) { c_ = c; }
