# CampusRoute

**Would you walk six extra steps to skip a crowded passage?** This C++17 route planner compares the fewest steps, the lowest travel cost and the lowest cost without stairs on a fictional campus.

[Try the live map](https://anuragpathak1234.github.io/#campusroute) · [Open in Google Colab](https://colab.research.google.com/github/anuragpathak1234/2D-ARRAY/blob/main/campusroute/try_it.ipynb) · [Read the algorithm](campusroute/planner.hpp) · [See the tests](campusroute/test.cpp)

![Three paths on the same map. The direct route takes 14 steps and costs 26. The stairs take 20 steps and cost 20. The step-free detour takes 24 steps and costs 24.](campusroute/views/quad.svg)

## Why the longer path wins

On the [quad map](campusroute/maps/quad.txt), walking into a regular square costs 1 point. Entering a crowded square costs 5. The start is free.

| Mode | Steps | Cost | Reason |
| --- | ---: | ---: | --- |
| Fewest steps | 14 | 26 | The direct route crosses three crowded squares. Its cost is 11 + 3 × 5. |
| Lowest cost | 20 | 20 | Taking the stairs adds six steps and saves six cost points. |
| Step-free | 24 | 24 | The lower walkway avoids both the stairs and the crowd. |

**Try changing the conditions.** In the [notebook](campusroute/try_it.ipynb), run both cells, check **clear_crowd** and rerun the second cell. All three modes now choose the 14-step path. Turn the crowd back on and close the stairs to see why the lower walkway wins.

## Run locally

From the repository root, use a C++17 compiler and Make.

```sh
make
./build/route campusroute/maps/quad.txt
./build/route campusroute/maps/quad.txt step-free
./build/route campusroute/maps/quad.txt svg > comparison.svg
make test
```

Without Make, compile with `g++ -std=c++17 -O2 campusroute/main.cpp -o route` and run `./route campusroute/maps/quad.txt`.

## Try a different map

| Scenario | What to check | Preview |
| --- | --- | --- |
| [Market](campusroute/maps/market.txt) | An 8-step shortcut costs more than a 12-step detour. | [Compare routes](campusroute/views/market.svg) |
| [Stairs only](campusroute/maps/stairs.txt) | Removing the only stair crossing leaves no step-free route. | [Compare routes](campusroute/views/stairs.svg) |

Use a rectangular text file up to 200 rows by 200 columns with one start `S`, one goal `G`, walkways `.`, walls `#`, stairs `^` and crowds `~`. Movement is horizontal or vertical. This teaching model uses illustrative costs. It has no live campus data and cannot establish real-world accessibility.

The optional mode is `steps`, `cost`, `step-free` or `svg`. A single route prints a marked map and the moves in order. The program exits with 0 on success, 1 when none of the requested routes exists, and 2 on input or usage errors. SVG output includes an explicit label for any missing route.

## How the code works

- [planner.hpp](campusroute/planner.hpp) treats each walkable square as a graph node. Dijkstra’s algorithm expands the lowest score first, recording each predecessor to reconstruct the path. The step count mode sets all edge weights to one. A breadth-first search would also work in that mode.
- [draw.hpp](campusroute/draw.hpp) renders the actual paths as an SVG. Run `make views` to regenerate the comparisons.
- [test.cpp](campusroute/test.cpp) compares 500 seeded random maps across three modes with an independent Bellman–Ford implementation. It also checks path validity, unreachable destinations, malformed input and the three example maps.
- [make_notebook.py](campusroute/make_notebook.py) packages the C++ source and map into a standalone notebook. Regenerate it with `python campusroute/make_notebook.py`.

With **V** grid cells, there are at most four neighbors per cell. The binary heap implementation takes **O(V log V)** time and **O(V)** memory.

This project was developed with AI assistance. The original introductory C++ files remain in the repository root.
