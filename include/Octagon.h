#ifndef OCTAGON_H
#define OCTAGON_H

#include "Figure.h"
#include <cmath>
#include <iostream>
#include <iomanip>


class Octagon : public Figure {
public:
    Octagon() = default;
    Octagon(double cx, double cy, double side) : center_x(cx), center_y(cy), side_length(side) {
        if (side_length <= 0) {
            throw std::invalid_argument("Side length must be positive");
        }
    }

    Octagon(const Octagon& other) : center_x(other.center_x), center_y(other.center_y), side_length(other.side_length) {}
    Octagon(Octagon&& other) noexcept : center_x(other.center_x), center_y(other.center_y), side_length(other.side_length) {
        other.side_length = 0.0;
    }

    Figure& operator=(const Figure& other) override {
        if (this == &other) return *this;
        const Octagon* oct = dynamic_cast<const Octagon*>(&other);
        if (!oct) {
            throw std::invalid_argument("Cannot assign non-Octagon to Octagon");
        }
        center_x = oct->center_x;
        center_y = oct->center_y;
        side_length = oct->side_length;
        return *this;
    }

    Figure& operator=(Figure&& other) noexcept override {
        Octagon* oct = dynamic_cast<Octagon*>(&other);
        if (!oct) {
            return *this;
        }
        center_x = oct->center_x;
        center_y = oct->center_y;
        side_length = oct->side_length;
        oct->side_length = 0.0;
        return *this;
    }

    bool operator==(const Figure& other) const override {
        const Octagon* oct = dynamic_cast<const Octagon*>(&other);
        if (!oct) {
            return false;
        }
        const double eps = 1e-9;
        return std::abs(center_x - oct->center_x) < eps &&
               std::abs(center_y - oct->center_y) < eps &&
               std::abs(side_length - oct->side_length) < eps;
    }

    std::pair<double, double> center() const override {
        return {center_x, center_y};
    }

    operator double() const override {
        return 2.0 * (1.0 + std::sqrt(2.0)) * side_length * side_length;
    }

protected:
    void print(std::ostream& os) const override {
        const double R = side_length / (2.0 * std::sin(M_PI / 8.0));
        const double phi = 0.0;

        os << std::fixed << std::setprecision(6);
        for (int k = 0; k < 8; ++k) {
            double angle = phi + 2.0 * M_PI * k / 8.0;
            double x = center_x + R * std::cos(angle);
            double y = center_y + R * std::sin(angle);
            os << "(" << x << ", " << y << ")";
            if (k < 7) os << " ";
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