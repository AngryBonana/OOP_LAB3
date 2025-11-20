#include "../include/Array.h"
#include "../include/Triangle.h"
#include "../include/Hexagon.h"
#include "../include/Octagon.h"
#include <iostream>
#include <string>
#include <memory>

int main() {
    Array arr;
    std::string type;

    std::cout << "Input format:\n";
    std::cout << "  Triangle (x1, y1) (x2, y2) (x3, y3)\n";
    std::cout << "  Hexagon (x1, y1) ... (x6, y6)\n";
    std::cout << "  Octagon (x1, y1) ... (x8, y8)\n";
    std::cout << "Enter figures (one per line). EOF (Ctrl+D/Ctrl+Z) to finish.\n";

    while (std::cin >> type) {
        std::unique_ptr<Figure> fig = nullptr;

        if (type == "Triangle") {
            fig = std::make_unique<Triangle>();
        } else if (type == "Hexagon") {
            fig = std::make_unique<Hexagon>();
        } else if (type == "Octagon") {
            fig = std::make_unique<Octagon>();
        } else {
            std::cerr << "Unknown figure type: " << type << "\n";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (!(std::cin >> *fig)) {
            std::cerr << "Failed to read " << type << ". Invalid vertex format.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        arr.push_back(fig.release());
    }

    if (arr.empty()) {
        std::cout << "No valid figures entered.\n";
        return 0;
    }

    for (size_t i = 0; i < arr.get_size(); ++i) {
        auto c = arr[i]->center();
        std::cout << "Figure " << i << ":\n";
        std::cout << "  Center: (" << c.first << ", " << c.second << ")\n";
        std::cout << "  Area: " << static_cast<double>(*arr[i]) << "\n";
        std::cout << "  Vertices: " << *arr[i] << "\n\n";
    }

    double total = 0.0;
    for (size_t i = 0; i < arr.get_size(); ++i) {
        total += static_cast<double>(*arr[i]);
    }
    std::cout << "Total area: " << total << "\n";

    // Удаляем последнюю фигуру
    arr.remove(arr.get_size() - 1);
    std::cout << "Removed last figure. New total area: ";
    total = 0.0;
    for (size_t i = 0; i < arr.get_size(); ++i) {
        total += static_cast<double>(*arr[i]);
    }
    std::cout << total << "\n";

    return 0;
}