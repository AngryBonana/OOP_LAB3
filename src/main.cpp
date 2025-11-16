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
    std::cout << "Input: <Type> <center x> <center y> <length of side>" << std::endl;
    while (std::cin >> type) {
        std::unique_ptr<Figure> fig = nullptr;

        if (type == "Triangle") {
            fig = std::make_unique<Triangle>();
        } else if (type == "Hexagon") {
            fig = std::make_unique<Hexagon>();
        } else if (type == "Octagon") {
            fig = std::make_unique<Octagon>();
        } else {
            std::cerr << "Unknown figure type: " << type << std::endl;
            continue;
        }

        if (!(std::cin >> *fig)) {
            std::cerr << "Input error for figure " << type << std::endl;
            break;
        }

        arr.push_back(fig.release());
    }

    for (size_t i = 0; i < arr.get_size(); ++i) {
        auto c = arr[i]->center();
        std::cout << "Figure " << i << ":\n";
        std::cout << "  Center: (" << c.first << ", " << c.second << ")\n";
        std::cout << "  Area: " << static_cast<double>(*arr[i]) << std::endl;
        std::cout << "  Vertices: " << *arr[i] << std::endl << std::endl;
    }

    double total = 0.0;
    for (size_t i = 0; i < arr.get_size(); ++i) {
        total += static_cast<double>(*arr[i]);
    }
    std::cout << "Total area: " << total << std::endl;

    if (!arr.empty()) {
        arr.remove(arr.get_size() - 1);
        std::cout << "Removed last figure. New total area: ";
        total = 0.0;
        for (size_t i = 0; i < arr.get_size(); ++i) {
            total += static_cast<double>(*arr[i]);
        }
        std::cout << total << std::endl;
    }

    return 0;
}