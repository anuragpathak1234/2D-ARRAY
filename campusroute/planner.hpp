#pragma once

#include <algorithm>
#include <array>
#include <functional>
#include <istream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace campus {

enum class Mode { steps, cost, step_free };
inline constexpr std::array<Mode, 3> modes{Mode::steps, Mode::cost, Mode::step_free};

struct Map {
    std::vector<std::string> rows;
    int start = -1;
    int goal = -1;

    int width() const { return static_cast<int>(rows.front().size()); }
    int height() const { return static_cast<int>(rows.size()); }
    int size() const { return height() * width(); }
    char at(int id) const { return rows[id / width()][id % width()]; }
};

inline Map read_map(std::istream& input) {
    Map map;
    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || (!map.rows.empty() && line.size() != map.rows.front().size()))
            throw std::invalid_argument("Each row must have the same nonzero width.");
        if (line.size() > 200 || map.rows.size() >= 200)
            throw std::invalid_argument("Maximum map size is 200 by 200.");
        for (int col = 0; col < static_cast<int>(line.size()); ++col) {
            char tile = line[col];
            if (std::string("SG.#^~").find(tile) == std::string::npos)
                throw std::invalid_argument("Invalid tile in row " +
                                            std::to_string(map.rows.size() + 1));
            if (tile == 'S' || tile == 'G') {
                int& endpoint = tile == 'S' ? map.start : map.goal;
                if (endpoint != -1) throw std::invalid_argument("Duplicate endpoint.");
                endpoint = static_cast<int>(map.rows.size() * line.size()) + col;
            }
        }
        map.rows.push_back(line);
    }
    if (map.start < 0 || map.goal < 0)
        throw std::invalid_argument("The map needs one start (S) and one goal (G).");
    return map;
}

struct Route {
    std::vector<int> path;
    int cost = 0;
    int crowds = 0;
    int stairs = 0;

    bool found() const { return !path.empty(); }
    int steps() const { return found() ? static_cast<int>(path.size()) - 1 : 0; }
};

inline int entry_cost(char tile) { return tile == '~' ? 5 : 1; }

inline Route solve(const Map& map, Mode mode) {
    // The priority queue holds (best score so far, row-major cell ID).
    using Item = std::pair<int, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> frontier;
    std::vector<int> distance(map.size(), std::numeric_limits<int>::max());
    std::vector<int> parent(map.size(), -1);
    distance[map.start] = 0;
    frontier.emplace(0, map.start);

    constexpr int dr[] = {-1, 0, 1, 0};
    constexpr int dc[] = {0, 1, 0, -1};
    while (!frontier.empty()) {
        auto [score, id] = frontier.top();
        frontier.pop();
        if (score != distance[id]) continue;  // An older queue entry.
        if (id == map.goal) break;

        for (int i = 0; i < 4; ++i) {
            int row = id / map.width() + dr[i];
            int col = id % map.width() + dc[i];
            if (row < 0 || row >= map.height() || col < 0 || col >= map.width()) continue;
            int next = row * map.width() + col;
            char tile = map.at(next);
            if (tile == '#' || (mode == Mode::step_free && tile == '^')) continue;

            int weight = mode == Mode::steps ? 1 : entry_cost(tile);
            int candidate = score + weight;
            if (candidate >= distance[next]) continue;
            distance[next] = candidate;
            parent[next] = id;
            frontier.emplace(candidate, next);
        }
    }

    Route route;
    if (parent[map.goal] == -1) return route;
    // Report the same cost for all modes, even when optimizing only for steps.
    for (int id = map.goal; id != map.start; id = parent[id]) {
        route.path.push_back(id);
        route.cost += entry_cost(map.at(id));
        route.crowds += map.at(id) == '~';
        route.stairs += map.at(id) == '^';
    }
    route.path.push_back(map.start);
    std::reverse(route.path.begin(), route.path.end());
    return route;
}

}  // namespace campus
