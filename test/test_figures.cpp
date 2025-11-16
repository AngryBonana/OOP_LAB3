#include "../include/Triangle.h"
#include "../include/Hexagon.h"
#include "../include/Octagon.h"
#include <gtest/gtest.h>
#include <sstream>
#include <cmath>

const double EPS = 1e-6;

// Проверка площади и центра для Triangle
TEST(TriangleTest, AreaAndCenter) {
    Triangle t(1.0, 2.0, 2.0);
    EXPECT_NEAR(static_cast<double>(t), std::sqrt(3.0), EPS);
    auto c = t.center();
    EXPECT_NEAR(c.first, 1.0, EPS);
    EXPECT_NEAR(c.second, 2.0, EPS);
}

// Проверка площади и центра для Hexagon
TEST(HexagonTest, AreaAndCenter) {
    Hexagon h(0.0, 0.0, 1.0);
    double expected_area = (3.0 * std::sqrt(3.0)) / 2.0;
    EXPECT_NEAR(static_cast<double>(h), expected_area, EPS);
    auto c = h.center();
    EXPECT_NEAR(c.first, 0.0, EPS);
    EXPECT_NEAR(c.second, 0.0, EPS);
}

// Проверка площади и центра для Octagon
TEST(OctagonTest, AreaAndCenter) {
    Octagon o(-1.0, 3.0, 0.5);
    double expected_area = 2.0 * (1.0 + std::sqrt(2.0)) * 0.25; // a^2 = 0.25
    EXPECT_NEAR(static_cast<double>(o), expected_area, EPS);
    auto c = o.center();
    EXPECT_NEAR(c.first, -1.0, EPS);
    EXPECT_NEAR(c.second, 3.0, EPS);
}

// Проверка operator== для Triangle
TEST(TriangleTest, Equality) {
    Triangle t1(0, 0, 1);
    Triangle t2(0, 0, 1);
    Triangle t3(0, 0, 1.0001);
    Triangle t4(0.1, 0, 1);

    EXPECT_TRUE(t1 == t2);
    EXPECT_FALSE(t1 == t3);
    EXPECT_FALSE(t1 == t4);
}

// Проверка operator== для разных типов
TEST(FigureTest, DifferentTypesNotEqual) {
    Triangle t(0, 0, 1);
    Hexagon h(0, 0, 1);
    EXPECT_FALSE(t == h);
}

// Проверка ввода/вывода для Triangle
TEST(TriangleTest, IOStream) {
    std::istringstream input("0 0 2");
    Triangle t;
    input >> t;

    auto c = t.center();
    EXPECT_NEAR(c.first, 0.0, EPS);
    EXPECT_NEAR(c.second, 0.0, EPS);
    EXPECT_NEAR(static_cast<double>(t), std::sqrt(3.0), EPS);

    std::ostringstream output;
    output << t;
    std::string s = output.str();
    EXPECT_FALSE(s.empty());
    EXPECT_TRUE(s.find('(') != std::string::npos);
}

// Проверка ввода/вывода для Hexagon
TEST(HexagonTest, IOStream) {
    std::istringstream input("1 1 1");
    Hexagon h;
    input >> h;

    auto c = h.center();
    EXPECT_NEAR(c.first, 1.0, EPS);
    EXPECT_NEAR(c.second, 1.0, EPS);

    std::ostringstream output;
    output << h;
    std::string s = output.str();
    EXPECT_TRUE(s.find('(') != std::string::npos);
    size_t count = 0;
    for (char ch : s) if (ch == '(') ++count;
    EXPECT_EQ(count, 6); // 6 вершин
}

// Проверка ввода/вывода для Octagon
TEST(OctagonTest, IOStream) {
    std::istringstream input("0 0 1");
    Octagon o;
    input >> o;

    std::ostringstream output;
    output << o;
    std::string s = output.str();
    size_t count = 0;
    for (char ch : s) if (ch == '(') ++count;
    EXPECT_EQ(count, 8); // 8 вершин
}

// Проверка копирования
TEST(TriangleTest, Copy) {
    Triangle t1(1, 2, 3);
    Triangle t2 = t1;
    EXPECT_TRUE(t1 == t2);
}

// Проверка перемещения
TEST(HexagonTest, Move) {
    Hexagon h1(1, 1, 2);
    double area1 = static_cast<double>(h1);
    Hexagon h2 = std::move(h1);
    EXPECT_NEAR(static_cast<double>(h2), area1, EPS);
    // h1 теперь в валидном, но неопределённом состоянии (side=0)
}

// Проверка присваивания полиморфного копирования
TEST(FigureTest, Assignment) {
    Triangle t1(0, 0, 1);
    Triangle t2;

    Figure& f1 = t1;
    Figure& f2 = t2;

    f2 = f1; // вызовет Triangle::operator=
    EXPECT_TRUE(t1 == t2);
}

// Проверка ошибки при присваивании разных типов
TEST(FigureTest, AssignmentDifferentTypeThrows) {
    Triangle t;
    Hexagon h(0, 0, 1);
    EXPECT_THROW(t = h, std::invalid_argument);
}
