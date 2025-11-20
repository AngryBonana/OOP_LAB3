#include "../include/Triangle.h"
#include "../include/Hexagon.h"
#include "../include/Octagon.h"
#include <gtest/gtest.h>
#include <sstream>
#include <cmath>
#include <vector>

const double EPS = 1e-6;

// Вспомогательная функция: создаёт правильный треугольник по центру и стороне (для тестов)
std::vector<std::pair<double, double>> make_regular_triangle(double cx, double cy, double a) {
    const double R = a / std::sqrt(3.0);
    const double phi = M_PI / 2.0;
    std::vector<std::pair<double, double>> verts(3);
    for (int k = 0; k < 3; ++k) {
        double angle = phi + 2.0 * M_PI * k / 3.0;
        verts[k] = {cx + R * std::cos(angle), cy + R * std::sin(angle)};
    }
    return verts;
}

// Вспомогательная функция: правильный шестиугольник
std::vector<std::pair<double, double>> make_regular_hexagon(double cx, double cy, double a) {
    std::vector<std::pair<double, double>> verts(6);
    for (int k = 0; k < 6; ++k) {
        double angle = 2.0 * M_PI * k / 6.0;
        verts[k] = {cx + a * std::cos(angle), cy + a * std::sin(angle)};
    }
    return verts;
}

// Вспомогательная функция: правильный восьмиугольник
std::vector<std::pair<double, double>> make_regular_octagon(double cx, double cy, double a) {
    const double R = a / (2.0 * std::sin(M_PI / 8.0));
    std::vector<std::pair<double, double>> verts(8);
    for (int k = 0; k < 8; ++k) {
        double angle = 2.0 * M_PI * k / 8.0;
        verts[k] = {cx + R * std::cos(angle), cy + R * std::sin(angle)};
    }
    return verts;
}

// Тест площади и центра для Triangle
TEST(TriangleTest, AreaAndCenter) {
    auto verts = make_regular_triangle(1.0, 2.0, 2.0);
    Triangle t(verts);
    EXPECT_NEAR(static_cast<double>(t), std::sqrt(3.0), EPS);
    auto c = t.center();
    EXPECT_NEAR(c.first, 1.0, EPS);
    EXPECT_NEAR(c.second, 2.0, EPS);
}

// Тест площади и центра для Hexagon
TEST(HexagonTest, AreaAndCenter) {
    auto verts = make_regular_hexagon(0.0, 0.0, 1.0);
    Hexagon h(verts);
    double expected_area = (3.0 * std::sqrt(3.0)) / 2.0;
    EXPECT_NEAR(static_cast<double>(h), expected_area, EPS);
    auto c = h.center();
    EXPECT_NEAR(c.first, 0.0, EPS);
    EXPECT_NEAR(c.second, 0.0, EPS);
}

// Тест площади и центра для Octagon
TEST(OctagonTest, AreaAndCenter) {
    auto verts = make_regular_octagon(-1.0, 3.0, 0.5);
    Octagon o(verts);
    double expected_area = 2.0 * (1.0 + std::sqrt(2.0)) * 0.25;
    EXPECT_NEAR(static_cast<double>(o), expected_area, EPS);
    auto c = o.center();
    EXPECT_NEAR(c.first, -1.0, EPS);
    EXPECT_NEAR(c.second, 3.0, EPS);
}

// Тест operator== для Triangle
TEST(TriangleTest, Equality) {
    auto v = make_regular_triangle(0, 0, 1);
    Triangle t1(v);
    Triangle t2(v);

    auto v3 = make_regular_triangle(0, 0, 1.0001);
    Triangle t3(v3);

    auto v4 = make_regular_triangle(0.1, 0, 1);
    Triangle t4(v4);

    EXPECT_TRUE(t1 == t2);
    EXPECT_FALSE(t1 == t3);
    EXPECT_FALSE(t1 == t4);
}

// Проверка: разные типы не равны
TEST(FigureTest, DifferentTypesNotEqual) {
    Triangle t(make_regular_triangle(0, 0, 1));
    Hexagon h(make_regular_hexagon(0, 0, 1));
    EXPECT_FALSE(t == h);
}

// Тест ввода/вывода для Triangle
TEST(TriangleTest, IOStream) {
    auto verts = make_regular_triangle(0, 0, 2);
    std::ostringstream build_input;
    for (size_t i = 0; i < verts.size(); ++i) {
        build_input << "(" << verts[i].first << ", " << verts[i].second << ")";
        if (i < verts.size() - 1) build_input << " ";
    }
    std::istringstream input(build_input.str());

    Triangle t;
    input >> t;

    EXPECT_TRUE(input.good());
    EXPECT_NEAR(t.center().first, 0.0, EPS);
    EXPECT_NEAR(t.center().second, 0.0, EPS);
    EXPECT_NEAR(static_cast<double>(t), std::sqrt(3.0), EPS);

    std::ostringstream output;
    output << t;
    std::string s = output.str();
    EXPECT_FALSE(s.empty());
    EXPECT_NE(s.find('('), std::string::npos);
    // Можно проверить формат, но достаточно подтверждения вывода
}

// Тест ввода/вывода для Hexagon
TEST(HexagonTest, IOStream) {
    auto verts = make_regular_hexagon(1, 1, 1);
    

    std::ostringstream build_input;
    build_input << std::fixed << std::setprecision(6);
    for (size_t i = 0; i < verts.size(); ++i) {
        build_input << "(" << verts[i].first << ", " << verts[i].second << ")";
        if (i < verts.size() - 1) build_input << " ";
    }
    std::istringstream input(build_input.str());

    Hexagon h;
    input >> h;
    ASSERT_TRUE(input.good() || input.eof()) << "Input failed: " << build_input.str();

    auto c = h.center();
    EXPECT_NEAR(c.first, 1.0, EPS);
    EXPECT_NEAR(c.second, 1.0, EPS);

    std::ostringstream output;
    output << h;
    std::string s = output.str();
    size_t count = 0;
    for (char ch : s) if (ch == '(') ++count;
    EXPECT_EQ(count, 6);
}

// Тест ввода/вывода для Octagon
TEST(OctagonTest, IOStream) {
    auto verts = make_regular_octagon(0, 0, 1);
    std::ostringstream build_input;
    for (size_t i = 0; i < verts.size(); ++i) {
        build_input << "(" << verts[i].first << ", " << verts[i].second << ")";
        if (i < verts.size() - 1) build_input << " ";
    }
    std::istringstream input(build_input.str());

    Octagon o;
    input >> o;
    EXPECT_TRUE(input.good());

    std::ostringstream output;
    output << o;
    std::string s = output.str();
    size_t count = 0;
    for (char ch : s) if (ch == '(') ++count;
    EXPECT_EQ(count, 8);
}

// Тест копирования
TEST(TriangleTest, Copy) {
    Triangle t1(make_regular_triangle(1, 2, 3));
    Triangle t2 = t1;
    EXPECT_TRUE(t1 == t2);
}

// Тест перемещения
TEST(HexagonTest, Move) {
    Hexagon h1(make_regular_hexagon(1, 1, 2));
    double area1 = static_cast<double>(h1);
    Hexagon h2 = std::move(h1);
    EXPECT_NEAR(static_cast<double>(h2), area1, EPS);
    // h1 в валидном состоянии, но содержимое неопределено — не проверяем
}

// Тест полиморфного присваивания
TEST(FigureTest, Assignment) {
    Triangle t1(make_regular_triangle(0, 0, 1));
    Triangle t2;

    Figure& f1 = t1;
    Figure& f2 = t2;

    f2 = f1;
    EXPECT_TRUE(t1 == t2);
}

// Тест: присваивание разных типов вызывает исключение
TEST(FigureTest, AssignmentDifferentTypeThrows) {
    Triangle t;
    Hexagon h(make_regular_hexagon(0, 0, 1));
    EXPECT_THROW(t = h, std::invalid_argument);
}

// Тест: некорректное количество вершин
TEST(TriangleTest, InvalidVertexCountThrows) {
    std::vector<std::pair<double, double>> bad_verts = {{0,0}, {1,1}}; // только 2
    EXPECT_THROW(Triangle t(bad_verts), std::invalid_argument);
}