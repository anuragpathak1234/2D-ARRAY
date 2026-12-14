#include "planner.hpp"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>

using namespace campus;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

Map parse(const std::string& text) {
    std::istringstream in(text);
    return read_map(in);
}

Map fixture(const char* path) {
    std::ifstream input(path);
    check(input.good(), "Run tests from the repository root.");
    return read_map(input);
}

// Independent Bellman-Ford reference. Build adjacency by comparing coordinates
// of all pairs instead of sharing the production neighbor enumeration.
int reference(const Map& map, Mode mode) {
    const int n = map.size();
    const int infinity = 1000000;
    std::vector<int> distance(n, infinity);
    distance[map.start] = 0;
    for (int pass = 1; pass < n; ++pass) {
        bool changed = false;
        for (int a = 0; a < n; ++a) {
            if (distance[a] == infinity) continue;
            for (int b = 0; b < n; ++b) {
                int dx = std::abs(a % map.width() - b % map.width());
                int dy = std::abs(a / map.width() - b / map.width());
                if (dx + dy != 1 || map.at(b) == '#') continue;
                if (mode == Mode::step_free && map.at(b) == '^') continue;
                int cost = mode != Mode::steps && map.at(b) == '~' ? 5 : 1;
                if (distance[a] + cost >= distance[b]) continue;
                distance[b] = distance[a] + cost;
                changed = true;
            }
        }
        if (!changed) break;
    }
    return distance[map.goal] == infinity ? -1 : distance[map.goal];
}

void verify(const Map& map, Mode mode) {
    const int expected = reference(map, mode);
    const Route r = solve(map, mode);
    check(r.found() == (expected >= 0), "Reachability disagrees");
    if (!r.found()) return;
    check(r.path.front() == map.start && r.path.back() == map.goal, "Bad endpoints");
    int crowds = 0, stairs = 0;
    for (std::size_t i = 1; i < r.path.size(); ++i) {
        int a = r.path[i-1], b = r.path[i];
        check(b >= 0 && b < map.size(), "Out of bounds");
        int dx = std::abs(a % map.width() - b % map.width());
        int dy = std::abs(a / map.width() - b / map.width());
        check(dx + dy == 1 && map.at(b) != '#', "Invalid movement");
        crowds += map.at(b) == '~';
        stairs += map.at(b) == '^';
    }
    check(mode != Mode::step_free || stairs == 0, "Route used stairs");
    check(r.stairs == stairs && r.crowds == crowds, "Wrong tile counts");
    check(r.cost == r.steps() + 4 * crowds, "Wrong total cost");
    check((mode == Mode::steps ? r.steps() : r.cost) == expected, "Suboptimal route");
}

int main() {
    for (const std::string bad : {"", "S", "SGG", "SSG", "S?G", "S.\n..G", "S\n\nG"}) {
        bool rejected = false;
        try { parse(bad); } catch (const std::invalid_argument&) { rejected = true; }
        check(rejected, "Malformed map accepted");
    }
    bool rejected = false;
    try { parse("S" + std::string(199, '.') + "G"); }
    catch (const std::invalid_argument&) { rejected = true; }
    check(rejected, "Oversized map accepted");
    check(solve(parse("S\r\nG\r\n"), Mode::cost).cost == 1, "Windows line endings");
    check(!solve(parse("S#G"), Mode::steps).found(), "Wall bypass");
    check(!solve(parse("#S\nG#"), Mode::cost).found(), "Row wrap or diagonal");
    check(!solve(parse("S^G"), Mode::step_free).found(), "No step-free route");

    Map quad = fixture("campusroute/maps/quad.txt");
    Route direct = solve(quad, Mode::steps);
    check(direct.steps() == 14 && direct.cost == 26, "Quad direct route");
    check(solve(quad, Mode::cost).cost == 20, "Quad least cost");
    check(solve(quad, Mode::step_free).cost == 24, "Quad step-free cost");
    for (auto mode : modes) {
        verify(quad, mode);
        verify(fixture("campusroute/maps/stairs.txt"), mode);
        verify(fixture("campusroute/maps/market.txt"), mode);
    }

    std::mt19937 random(42);
    const std::string tiles = "...##~^";
    for (int trial = 0; trial < 500; ++trial) {
        int w = 2 + random() % 6, h = 2 + random() % 6;
        std::vector<std::string> rows(h, std::string(w, '.'));
        for (auto& row : rows)
            for (char& c : row) c = tiles[random() % tiles.size()];
        int start = random() % (w * h);
        int goal = (start + 1 + random() % (w * h - 1)) % (w * h);
        rows[start / w][start % w] = 'S';
        rows[goal / w][goal % w] = 'G';
        std::string text;
        for (const auto& row : rows) text += row + "\n";
        Map map = parse(text);
        for (auto mode : modes) verify(map, mode);
    }
    std::cout << "Passed parser and path checks, 3 fixtures and 1,500 random comparisons.\n";
}
