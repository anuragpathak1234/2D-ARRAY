"""Generate a self-contained Colab notebook from the current C++ sources."""
import json
from pathlib import Path

ROOT = Path(__file__).parent
cells = []


def add(kind, source):
    cell = {"cell_type": kind, "source": source.splitlines(keepends=True), "metadata": {}}
    if kind == "code":
        cell.update({"outputs": [], "execution_count": None, "metadata": {"cellView": "form"}})
    cells.append(cell)


add("markdown", """# CampusRoute · How much is a shortcut worth?

Run the two cells in order. The first compiles the included C++17 code in a temporary directory. The second lets you change conditions on a fictional campus.

On the map, S is the start and G is the goal. A regular move costs 1 point. A crowded tile costs 5 points. The step-free option rules out stairs. These are illustrative costs.

[Read the C++ source](https://github.com/anuragpathak1234/2D-ARRAY/tree/main/campusroute)""")

setup = """# @title 1. Compile CampusRoute
import subprocess
import tempfile
from pathlib import Path
from IPython.display import SVG, display

workspace = tempfile.TemporaryDirectory()
folder = Path(workspace.name)
"""
for filename in ["planner.hpp", "draw.hpp", "main.cpp"]:
    source = (ROOT / filename).read_text(encoding="utf-8")
    setup += f"(folder / {filename!r}).write_text({source!r}, encoding='utf-8')\n"
setup += """binary = folder / "route"
subprocess.run(["g++", "-std=c++17", "-O2", str(folder / "main.cpp"),
                "-o", str(binary)], check=True)
print("Compiled. Run the next cell to view the three routes.")"""
add("code", setup)
grid = (ROOT / "maps/quad.txt").read_text(encoding="utf-8")
add("code", '''# @title 2. Set conditions, then run this cell again
clear_crowd = False  # @param {type:"boolean"}
close_stairs = False  # @param {type:"boolean"}
close_lower_path = False  # @param {type:"boolean"}

rows = """''' + grid + '''""".splitlines()
if clear_crowd:
    rows = [row.replace("~", ".") for row in rows]
if close_stairs:
    rows = [row.replace("^", "#") for row in rows]
if close_lower_path:
    rows[-2] = "#" * len(rows[-2])

layout = folder / "quad.txt"
layout.write_text(chr(10).join(rows), encoding="utf-8")
command = [str(binary), str(layout)]
print(subprocess.check_output(command, text=True))
display(SVG(data=subprocess.check_output(command + ["svg"], text=True)))''')
add("markdown", """## Try an experiment

1. Start with all boxes unchecked. The shortest route costs 26 points and the cheapest costs 20.
2. Check **clear_crowd**. Why do all three routes agree?
3. Restore the crowd and close the stairs. The 24-step path now beats the direct route by two cost points.
4. Close the lower path too. Which route remains?

The shortest-path engine is Dijkstra’s algorithm. Changing the costs changes which path wins. Changing which tiles are allowed changes which paths are possible.

This example was developed with AI assistance.""")
book = {"nbformat": 4, "nbformat_minor": 4, "cells": cells,
        "metadata": {"kernelspec": {"name": "python3", "language": "python", "display_name": "Python 3"}}}
(ROOT / "try_it.ipynb").write_text(json.dumps(book, indent=1, ensure_ascii=False) + "\n", encoding="utf-8")
