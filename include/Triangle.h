#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "Figure.h"
#include <cmath>
#include <iostream>
#include <iomanip>
#include <vector>

class Triangle : public Figure {
public:
    static constexpr size_t N = 3;

    Triangle() : vertices(N, std::make_pair(0.0, 0.0)) {}

    Triangle(const std::vector<std::pair<double, double>>& verts) {
        if (verts.size() != N) {
            throw std::invalid_argument("Triangle must have exactly 3 vertices");
        }
        vertices = verts;
    }

    Triangle(const Triangle& other) : vertices(other.vertices) {}
    Triangle(Triangle&& other) noexcept : vertices(std::move(other.vertices)) {}

    Figure& operator=(const Figure& other) override {
        if (this == &other) return *this;
        const Triangle* tri = dynamic_cast<const Triangle*>(&other);
        if (!tri) {
            throw std::invalid_argument("Cannot assign non-Triangle to Triangle");
        }
        vertices = tri->vertices;
        return *this;
    }

    Figure& operator=(Figure&& other) noexcept override {
        Triangle* tri = dynamic_cast<Triangle*>(&other);
        if (!tri) {
            return *this;
        }
        vertices = std::move(tri->vertices);
        return *this;
    }

    bool operator==(const Figure& other) const override {
        const Triangle* tri = dynamic_cast<const Triangle*>(&other);
        if (!tri) return false;
        const double eps = 1e-9;
        for (size_t i = 0; i < N; ++i) {
            if (std::abs(vertices[i].first - tri->vertices[i].first) >= eps ||
                std::abs(vertices[i].second - tri->vertices[i].second) >= eps)
                return false;
        }
        return true;
    }

    std::pair<double, double> center() const override {
        double cx = 0.0, cy = 0.0;
        for (const auto& v : vertices) {
            cx += v.first;
            cy += v.second;
        }
        return {cx / N, cy / N};
    }

    operator double() const override {
        // Формула площади по координатам: 0.5 * |sum(x_i * y_{i+1} - x_{i+1} * y_i)|
        double area = 0.0;
        for (size_t i = 0; i < N; ++i) {
            size_t j = (i + 1) % N;
            area += vertices[i].first * vertices[j].second;
            area -= vertices[j].first * vertices[i].second;
        }
        return std::abs(area) / 2.0;
    }

protected:
    void print(std::ostream& os) const override {
        os << std::fixed << std::setprecision(6);
        for (size_t i = 0; i < N; ++i) {
            os << "(" << vertices[i].first << ", " << vertices[i].second << ")";
            if (i < N - 1) os << " ";
        }
    }

    void read(std::istream& is) override {
        vertices.resize(N);
        for (size_t i = 0; i < N; ++i) {
            char lpar, comma, rpar;
            if (!(is >> lpar >> vertices[i].first >> comma >> vertices[i].second >> rpar) ||
                lpar != '(' || rpar != ')' || comma != ',') {
                is.setstate(std::ios::failbit);
                return;
            }
        }
    }

private:
    std::vector<std::pair<double, double>> vertices;
};

#endif