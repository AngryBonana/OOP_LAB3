#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "Figure.h"
#include <cmath>
#include <iostream>
#include <iomanip>

class Triangle: public Figure
{
    public:
    Triangle() = default;
    Triangle(double cx, double cy, double side) : center_x(cx), center_y(cy), side_length(side) {
        if (side_length <= 0) {
            throw std::invalid_argument("Side length must be positive");
        }
    }

    Triangle(const Triangle& other) : center_x(other.center_x), center_y(other.center_y), side_length(other.side_length) {}
    Triangle(Triangle&& other) noexcept : center_x(other.center_x), center_y(other.center_y), side_length(other.side_length) {
        other.side_length = 0.0;
    }

    Figure& operator=(const Figure& other) override {
        if (this == &other) {
            return *this;
        }
        const Triangle* tri = dynamic_cast<const Triangle*>(&other);
        if (!tri) {
            throw std::invalid_argument("Cannot assign non-Triangle to Triangle");
        }
        center_x = tri->center_x;
        center_y = tri->center_y;
        side_length = tri->side_length;
        return *this;
    }

    Figure& operator=(Figure&& other) noexcept override {
        Triangle* tri = dynamic_cast<Triangle*>(&other);
        if (!tri) {
            return *this;
        }
        center_x = tri->center_x;
        center_y = tri->center_y;
        side_length = tri->side_length;
        tri->side_length = 0.0;
        return *this;
    }

    bool operator==(const Figure& other) const override {
        const Triangle* tri = dynamic_cast<const Triangle*>(&other);
        if (!tri) {
            return false;
        }
        const double eps = 1e-9;
        return std::abs(center_x - tri->center_x) < eps &&
               std::abs(center_y - tri->center_y) < eps &&
               std::abs(side_length - tri->side_length) < eps;
    }

    std::pair<double, double> center() const override {
        return {center_x, center_y};
    }

    operator double() const override {
        return (std::sqrt(3.0) / 4.0) * side_length * side_length;
    }


    protected:
    void print(std::ostream& os) const override {
        const double R = side_length / std::sqrt(3.0);
        const double phi = M_PI / 2.0; 

        os << std::fixed << std::setprecision(6);
        for (int k = 0; k < 3; ++k) {
            double angle = phi + 2.0 * M_PI * k / 3.0;
            double x = center_x + R * std::cos(angle);
            double y = center_y + R * std::sin(angle);
            os << "(" << x << ", " << y << ")";
            if (k < 2) os << " ";
        }
    }

    void read(std::istream& is) override {
        is >> center_x >> center_y >> side_length;
        if (side_length <= 0) {
            is.setstate(std::ios::failbit);
        }
    }


    private:
    double center_x = 0.0;
    double center_y = 0.0;
    double side_length = 1.0;
};

#endif