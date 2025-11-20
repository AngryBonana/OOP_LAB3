#ifndef HEXAGON_H
#define HEXAGON_H

#include "Figure.h"
#include <cmath>
#include <iostream>
#include <iomanip>
#include <vector>

class Hexagon : public Figure {
public:
    static constexpr size_t N = 6;

    Hexagon() : vertices(N, std::make_pair(0.0, 0.0)) {}

    Hexagon(const std::vector<std::pair<double, double>>& verts) {
        if (verts.size() != N) {
            throw std::invalid_argument("Hexagon must have exactly 6 vertices");
        }
        vertices = verts;
    }

    Hexagon(const Hexagon& other) : vertices(other.vertices) {}
    Hexagon(Hexagon&& other) noexcept : vertices(std::move(other.vertices)) {}

    Figure& operator=(const Figure& other) override {
        if (this == &other) return *this;
        const Hexagon* hex = dynamic_cast<const Hexagon*>(&other);
        if (!hex) {
            throw std::invalid_argument("Cannot assign non-Hexagon to Hexagon");
        }
        vertices = hex->vertices;
        return *this;
    }

    Figure& operator=(Figure&& other) noexcept override {
        Hexagon* hex = dynamic_cast<Hexagon*>(&other);
        if (!hex) {
            return *this;
        }
        vertices = std::move(hex->vertices);
        return *this;
    }

    bool operator==(const Figure& other) const override {
        const Hexagon* hex = dynamic_cast<const Hexagon*>(&other);
        if (!hex) return false;
        const double eps = 1e-9;
        for (size_t i = 0; i < N; ++i) {
            if (std::abs(vertices[i].first - hex->vertices[i].first) >= eps ||
                std::abs(vertices[i].second - hex->vertices[i].second) >= eps)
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