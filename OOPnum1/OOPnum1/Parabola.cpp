#include "Parabola.h"
#include <cmath>

const double EPSILON = 1e-9;

bool isZero(double val) {
    return std::abs(val) < EPSILON;
}

// 1) Конструкторы
Parabola::Parabola() : a_(1.0), b_(0.0), c_(0.0) {}

Parabola::Parabola(double a, double b, double c) : a_(a), b_(b), c_(c) {
    if (isZero(a_)) {
        std::cout << "[Предупреждение]: Коэффициент 'a' не может быть 0. Установлено значение 1.0\n";
        a_ = 1.0;
    }
}

// 2) Ввод/Вывод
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

// 3) Аксессоры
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

// 4) Нахождение вершины параболы
Point Parabola::getVertex() const {
    double yv = -b_ / (2.0 * a_);
    double xv = a_ * yv * yv + b_ * yv + c_;
    return Point{ xv, yv };
}

// 5) Направление ветвей
std::string Parabola::getDirection() const {
    return (a_ > 0.0) ? "Вправо" : "Влево";
}

// 6) Проверка, пересекает ли парабола ось Оy
bool Parabola::intersectsOy() const {
    double discriminant = b_ * b_ - 4.0 * a_ * c_;
    return discriminant >= -EPSILON;
}

// 7) Нахождение координат фокуса
Point Parabola::getFocus() const {
    Point vertex = getVertex();
    double xf = vertex.x + (1.0 / (4.0 * a_));
    return Point{ xf, vertex.y };
}

// 8) Проверка принадлежности точки параболе
bool Parabola::isPointOnParabola(const Point& pt) const {
    double expectedX = a_ * pt.y * pt.y + b_ * pt.y + c_;
    return isZero(expectedX - pt.x);
}

// 9) Нахождение фокусного расстояния точки параболы
double Parabola::getFocalDistanceToPoint(const Point& pt) const {
    Point focus = getFocus();
    double dx = pt.x - focus.x;
    double dy = pt.y - focus.y;
    return std::sqrt(dx * dx + dy * dy);
}
