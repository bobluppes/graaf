#include <graaflib/algorithm/minimum_spanning_tree/boruvka.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <vector>

namespace graaf::algorithm {
namespace {

TEST(BoruvkaTest, EmptyAndIsolatedVertices) {
  undirected_graph<int, int> graph;
  EXPECT_TRUE(boruvka_minimum_spanning_tree(graph).empty());
  const auto a = graph.add_vertex(1);
  graph.add_edge(a, a, -1);
  EXPECT_TRUE(boruvka_minimum_spanning_tree(graph).empty());
}

TEST(BoruvkaTest, JoinsComponentsInLaterRounds) {
  undirected_graph<int, double> graph;
  const auto a = graph.add_vertex(1);
  const auto b = graph.add_vertex(2);
  const auto c = graph.add_vertex(3);
  const auto d = graph.add_vertex(4);
  graph.add_edge(a, b, -1.5);
  graph.add_edge(c, d, 0.0);
  graph.add_edge(b, c, 2.5);
  graph.add_edge(a, d, 2.75);

  auto edges = boruvka_minimum_spanning_tree(graph);
  std::sort(edges.begin(), edges.end());
  const std::vector<edge_id_t> expected{{a, b}, {b, c}, {c, d}};
  EXPECT_EQ(edges, expected);
}

TEST(BoruvkaTest, DisconnectedGraphWithGapsInVertexIds) {
  undirected_graph<int, int> graph;
  const auto a = graph.add_vertex(1);
  const auto removed = graph.add_vertex(2);
  const auto b = graph.add_vertex(3);
  const auto isolated = graph.add_vertex(4);
  const auto c = graph.add_vertex(5);
  const auto d = graph.add_vertex(6);
  graph.remove_vertex(removed);
  graph.add_edge(a, b, 3);
  graph.add_edge(c, d, 7);
  ASSERT_TRUE(graph.has_vertex(isolated));

  auto edges = boruvka_minimum_spanning_tree(graph);
  std::sort(edges.begin(), edges.end());
  const std::vector<edge_id_t> expected{{a, b}, {c, d}};
  EXPECT_EQ(edges, expected);
}

TEST(BoruvkaTest, BreaksEqualWeightTiesByEdgeId) {
  undirected_graph<int, int> graph;
  const auto a = graph.add_vertex(1);
  const auto b = graph.add_vertex(2);
  const auto c = graph.add_vertex(3);
  graph.add_edge(b, c, 1);
  graph.add_edge(a, c, 1);
  graph.add_edge(a, b, 1);

  auto edges = boruvka_minimum_spanning_tree(graph);
  std::sort(edges.begin(), edges.end());
  const std::vector<edge_id_t> expected{{a, b}, {a, c}};
  EXPECT_EQ(edges, expected);
}

}  // namespace
}  // namespace graaf::algorithm
