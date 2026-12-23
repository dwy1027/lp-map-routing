# lp-map-routing

Command-line C++ program that reads a weighted directed graph from a text file and prints a shortest path and its total distance using Dijkstra's algorithm.

This is a standalone exercise. It does not parse OpenStreetMap XML and does not include a map viewer.

## Status

The program can load an edge list, reject invalid input, and print either the reconstructed path or a message when the goal is unreachable. OpenStreetMap import and a graphical interface are unfinished.

## Requirements

- A C++17 compiler such as `g++`
- `make` (optional; the compiler command below also works)

## Build and run

```sh
make
./lp-map-routing maps/four-nodes.txt 0 3
```

Or compile directly:

```sh
g++ -Wall -Wextra -O2 -std=c++17 main.cpp -o lp-map-routing
./lp-map-routing maps/four-nodes.txt 0 3
```

Expected output for that command:

```text
Path: 0 2 1 3
Distance: 3
```

Named nodes work the same way:

```sh
./lp-map-routing maps/places.txt Campus Park
```

## Map file format

Each non-empty line that does not start with `#` is one directed edge:

```text
FROM TO WEIGHT
```

`FROM` and `TO` are node names without spaces. `WEIGHT` must be a non-negative integer. Example:

```text
Campus Library 4
Campus Station 2
Station Library 1
```

Usage:

```text
./lp-map-routing <map-file> <start> <goal>
```

If the start and goal are the same node, the path contains only that node and the distance is 0. If no path exists, the program prints `No path from <start> to <goal>`.

## Tests

```sh
make test
```

The tests cover the original four-node graph, a named map, an unreachable goal, and a few input errors.

## License

MIT. See [LICENSE](LICENSE).
