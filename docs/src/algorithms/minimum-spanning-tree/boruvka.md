# Borůvka's Algorithm

Borůvka's algorithm finds a minimum spanning forest of an undirected weighted
graph. For a connected graph, the result is a minimum spanning tree.

```cpp
#include <graaflib/algorithm/minimum_spanning_tree/boruvka.h>

graaf::undirected_graph<int, int> graph;
const auto a = graph.add_vertex(1);
const auto b = graph.add_vertex(2);
const auto c = graph.add_vertex(3);
graph.add_edge(a, b, 1);
graph.add_edge(b, c, 2);
graph.add_edge(a, c, 5);

const auto edges = graaf::algorithm::boruvka_minimum_spanning_tree(graph);
// The two selected edges connect a to b and b to c, with total weight 3.
```

The function returns a `std::vector<graaf::edge_id_t>`. Each pair identifies
an edge in the input graph. Isolated vertices contribute no edges.

## How it works

Initially each vertex forms its own component. In each round, scan the edges
and keep the lightest outgoing edge of each component, breaking ties by edge
ID. Merge the components joined by these edges, skipping any pair already
connected during the round. Stop when a round adds no edges.

[Kruskal's algorithm](kruskal.md) sorts the edges globally. Borůvka scans
the edges once per round and grows several trees at once. Both return edge
IDs and handle disconnected graphs. [Prim's algorithm](prim.md) grows one
rooted tree from a chosen vertex and returns an empty optional if the graph
is disconnected.

## Complexity

Each round at least halves the number of components that still have outgoing
edges. For V vertices and E edges there are O(log V) rounds. With dense vertex
IDs, each round scans O(V + E) entries and uses union by rank and path
compression for amortized O(α(V)) disjoint-set operations. The resulting
upper bound is O((V + E) log V α(V)) time and O(V) extra space.

If removing vertices leaves gaps in the IDs, the vectors use one slot per
ID through the largest live ID. Their storage and per-round scan cost scale
with that range.
