#include "planner.hpp"
#include "draw.hpp"

#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    using namespace campus;
    if (argc != 2 && argc != 3) {
        std::cerr << "Usage: route MAP [steps|cost|step-free|svg]\n";
        return 2;
    }
    try {
        std::ifstream input(argv[1]);
        if (!input) throw std::invalid_argument("Cannot open the map.");
        Map map = read_map(input);
        std::string option = argc == 2 ? "all" : argv[2];
        if (option == "svg") {
            draw_comparison(std::cout, map);
            return 0;
        }
        bool matched = false, found = false;
        for (Mode mode : modes) {
            if (option != "all" && option != mode_name(mode)) continue;
            matched = true;
            Route route = solve(map, mode);
            std::cout << mode_name(mode) << "  ";
            if (!route.found()) {
                std::cout << "No route\n";
                continue;
            }
            found = true;
            std::cout << route.steps() << " steps | " << route.cost << " cost | "
                      << route.crowds << " crowded | " << route.stairs << " stairs\n";
            if (option != "all") {
                auto marked = map.rows;
                for (int id : route.path)
                    if (map.at(id) == '.') marked[id / map.width()][id % map.width()] = '*';
                for (const auto& line : marked) std::cout << line << '\n';
                std::cout << "Moves  ";
                for (std::size_t i = 1; i < route.path.size(); ++i) {
                    int a = route.path[i-1], b = route.path[i];
                    if (a / map.width() != b / map.width()) std::cout << (b > a ? 'D' : 'U');
                    else std::cout << (b > a ? 'R' : 'L');
                }
                std::cout << '\n';
            }
        }
        if (!matched) throw std::invalid_argument("Choose steps, cost, step-free or svg.");
        return found ? 0 : 1;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 2;
    }
}
