#pragma once
#include "planner.hpp"

#include <ostream>

namespace campus {

inline std::string mode_name(Mode mode) {
    if (mode == Mode::steps) return "steps";
    if (mode == Mode::cost) return "cost";
    return "step-free";
}

namespace svg {
inline void label(std::ostream& out, int x, int y, const std::string& text,
                  int size, const char* color) {
    out << "<text x='" << x << "' y='" << y << "' fill='" << color
        << "' font-size='" << size << "'>" << text << "</text>\n";
}

inline void square(std::ostream& out, double x, double y, double size, const char* color) {
    out << "<rect x='" << x << "' y='" << y << "' width='" << size
        << "' height='" << size << "' rx='" << size * 0.18
        << "' fill='" << color << "'/>\n";
}

inline void draw_route(std::ostream& out, const Map& map, const Route& route, int x) {
    const double cell = std::min(316.0 / map.width(), 208.0 / map.height());
    const double left = x + (316 - map.width() * cell) / 2;
    const double top = 63 + (208 - map.height() * cell) / 2;
    auto cx = [&](int id) { return left + (id % map.width() + 0.5) * cell; };
    auto cy = [&](int id) { return top + (id / map.width() + 0.5) * cell; };
    for (int id = 0; id < map.size(); ++id) {
        char c = map.at(id);
        const char* color = c == '#' ? "#1c3a44" : c == '~' ? "#ffae85" :
                            c == '^' ? "#c7adff" : "#42616b";
        square(out, cx(id) - 0.46 * cell, cy(id) - 0.46 * cell, cell * 0.92, color);
    }
    if (!route.found()) return;
    out << "<polyline stroke='#91f2c4' stroke-linecap='round' stroke-linejoin='round'"
        << " fill='none' stroke-width='" << cell * 0.36 << "' points='";
    for (int id : route.path) out << cx(id) << "," << cy(id) << " ";
    out << "'/>\n";
    for (int id : {map.start, map.goal}) {
        out << "<circle cx='" << cx(id) << "' cy='" << cy(id) << "' r='" << cell * 0.55
            << "' fill='#f4faf8'/><text x='" << cx(id) << "' y='" << cy(id) + cell * 0.24
            << "' font-size='" << cell * 0.7 << "' fill='#102932' text-anchor='middle'>"
            << map.at(id) << "</text>\n";
    }
}
}  // namespace svg

inline void draw_comparison(std::ostream& out, const Map& map) {
    const char* titles[] = {"Fewest steps", "Lowest cost", "Step-free"};
    out << "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 1080 390'"
        << " width='1080' height='390' font-family='Arial,Helvetica,sans-serif' font-weight='bold'>\n"
        << "<title>CampusRoute path comparison</title>\n"
        << "<rect width='1080' height='390' fill='#102932' rx='22'/>\n";
    for (int i = 0; i < 3; ++i) {
        int x = 22 + 360 * i;
        Route route = solve(map, modes[i]);
        svg::label(out, x, 43, "0" + std::to_string(i + 1), 21, "#91f2c4");
        svg::label(out, x + 42, 44, titles[i], 27, "#f4faf8");
        svg::draw_route(out, map, route, x);
        const auto metric = route.found()
            ? std::to_string(route.steps()) + " steps   /   " + std::to_string(route.cost) + " cost"
            : "No route";
        svg::label(out, x, 308, metric, 24, route.found() ? "#91f2c4" : "#ffae85");
    }
    out << "<path d='M22 332H1058' stroke='#43606b'/>\n";
    const char* colors[] = {"#91f2c4", "#42616b", "#ffae85", "#c7adff"};
    const char* names[] = {"Chosen route", "Walkway", "Crowded", "Stairs"};
    for (int i = 0; i < 4; ++i) {
        int x = 22 + i * 270;
        svg::square(out, x, 352, 17, colors[i]);
        svg::label(out, x + 29, 368, names[i], 21, "#deedee");
    }
    out << "</svg>\n";
}

}  // namespace campus
