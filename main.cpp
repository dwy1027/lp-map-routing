#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct Edge {
    int to;
    long long weight;
};

struct Graph {
    std::vector<std::string> names;
    std::unordered_map<std::string, int> index;
    std::vector<std::vector<Edge>> adj;
};

static void usage(const char* argv0) {
    std::cerr << "Usage: " << argv0 << " <map-file> <start> <goal>\n"
              << "Map file: one directed edge per line as FROM TO WEIGHT.\n"
              << "Blank lines and lines starting with # are ignored.\n";
}

static int node_id(Graph& graph, const std::string& name) {
    auto found = graph.index.find(name);
    if (found != graph.index.end()) {
        return found->second;
    }
    int id = static_cast<int>(graph.names.size());
    graph.index.emplace(name, id);
    graph.names.push_back(name);
    graph.adj.emplace_back();
    return id;
}

static bool load_map(const std::string& path, Graph& graph, std::string& error) {
    std::ifstream in(path);
    if (!in) {
        error = "cannot open map file: " + path;
        return false;
    }

    std::string line;
    int line_no = 0;
    while (std::getline(in, line)) {
        ++line_no;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::istringstream row(line);
        std::string first;
        if (!(row >> first) || first[0] == '#') {
            continue;
        }

        std::string from = first;
        std::string to;
        long long weight = 0;
        if (!(row >> to >> weight)) {
            error = "invalid edge on line " + std::to_string(line_no) +
                    ": expected FROM TO WEIGHT";
            return false;
        }
        std::string extra;
        if (row >> extra) {
            error = "invalid edge on line " + std::to_string(line_no) +
                    ": unexpected extra field";
            return false;
        }
        if (weight < 0) {
            error = "negative weight on line " + std::to_string(line_no) +
                    ": Dijkstra requires non-negative weights";
            return false;
        }

        int u = node_id(graph, from);
        int v = node_id(graph, to);
        graph.adj[u].push_back({v, weight});
    }

    if (graph.names.empty()) {
        error = "map file contains no edges";
        return false;
    }
    return true;
}

static bool shortest_path(const Graph& graph, int start, int goal,
                          std::vector<int>& path, long long& distance) {
    const long long inf = std::numeric_limits<long long>::max();
    std::vector<long long> dist(graph.names.size(), inf);
    std::vector<int> prev(graph.names.size(), -1);
    using Item = std::pair<long long, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> queue;

    dist[start] = 0;
    queue.push({0, start});

    while (!queue.empty()) {
        auto [cost, u] = queue.top();
        queue.pop();
        if (cost != dist[u]) {
            continue;
        }
        if (u == goal) {
            break;
        }
        for (const Edge& edge : graph.adj[u]) {
            if (cost > inf - edge.weight) {
                continue;
            }
            long long next = cost + edge.weight;
            if (next < dist[edge.to]) {
                dist[edge.to] = next;
                prev[edge.to] = u;
                queue.push({next, edge.to});
            }
        }
    }

    if (dist[goal] == inf) {
        return false;
    }

    distance = dist[goal];
    path.clear();
    for (int at = goal; at != -1; at = prev[at]) {
        path.push_back(at);
        if (at == start) {
            break;
        }
    }
    std::reverse(path.begin(), path.end());
    return !path.empty() && path.front() == start;
}

int main(int argc, char** argv) {
    if (argc != 4) {
        usage(argv[0]);
        return 1;
    }

    Graph graph;
    std::string error;
    if (!load_map(argv[1], graph, error)) {
        std::cerr << error << '\n';
        return 1;
    }

    const std::string start_name = argv[2];
    const std::string goal_name = argv[3];
    auto start_it = graph.index.find(start_name);
    auto goal_it = graph.index.find(goal_name);
    if (start_it == graph.index.end()) {
        std::cerr << "unknown start node: " << start_name << '\n';
        return 1;
    }
    if (goal_it == graph.index.end()) {
        std::cerr << "unknown goal node: " << goal_name << '\n';
        return 1;
    }

    std::vector<int> path;
    long long distance = 0;
    if (!shortest_path(graph, start_it->second, goal_it->second, path, distance)) {
        std::cout << "No path from " << start_name << " to " << goal_name << '\n';
        return 0;
    }

    std::cout << "Path:";
    for (int id : path) {
        std::cout << ' ' << graph.names[id];
    }
    std::cout << "\nDistance: " << distance << '\n';
    return 0;
}
