#ifndef HEXAGON_H
#define HEXAGON_H

#include "Figure.h"
#include <cmath>
#include <iostream>
#include <iomanip>


class Hexagon : public Figure {
public:
    Hexagon() = default;
    Hexagon(double cx, double cy, double side)
        : center_x(cx), center_y(cy), side_length(side) {
        if (side_length <= 0) {
            throw std::invalid_argument("Side length must be positive");
        }
    }

    Hexagon(const Hexagon& other) : center_x(other.center_x), center_y(other.center_y), side_length(other.side_length) {}
    Hexagon(Hexagon&& other) noexcept : center_x(other.center_x), center_y(other.center_y), side_length(other.side_length) {
        other.side_length = 0.0;
    }

    Figure& operator=(const Figure& other) override {
        if (this == &other) return *this;
        const Hexagon* hex = dynamic_cast<const Hexagon*>(&other);
        if (!hex) {
            throw std::invalid_argument("Cannot assign non-Hexagon to Hexagon");
        }
        center_x = hex->center_x;
        center_y = hex->center_y;
        side_length = hex->side_length;
        return *this;
    }

    Figure& operator=(Figure&& other) noexcept override {
        Hexagon* hex = dynamic_cast<Hexagon*>(&other);
        if (!hex) {
            return *this;
        }
        center_x = hex->center_x;
        center_y = hex->center_y;
        side_length = hex->side_length;
        hex->side_length = 0.0;
        return *this;
    }

    bool operator==(const Figure& other) const override {
        const Hexagon* hex = dynamic_cast<const Hexagon*>(&other);
        if (!hex) { 
            return false;
        }
        const double eps = 1e-9;
        return std::abs(center_x - hex->center_x) < eps &&
               std::abs(center_y - hex->center_y) < eps &&
               std::abs(side_length - hex->side_length) < eps;
    }

    std::pair<double, double> center() const override {
        return {center_x, center_y};
    }

    operator double() const override {
        return (3.0 * std::sqrt(3.0) / 2.0) * side_length * side_length;
    }

protected:
    void print(std::ostream& os) const override {
        const double R = side_length;
        const double phi = 0.0; 

        os << std::fixed << std::setprecision(6);
        for (int k = 0; k < 6; ++k) {
            double angle = phi + 2.0 * M_PI * k / 6.0;
            double x = center_x + R * std::cos(angle);
            double y = center_y + R * std::sin(angle);
            os << "(" << x << ", " << y << ")";
            if (k < 5) os << " ";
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