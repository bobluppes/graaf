#include <fmt/core.h>
#include <graaflib/algorithm/shortest_path/dijkstra_shortest_path.h>
#include <gtest/gtest.h>
#include <utils/fixtures/fixtures.h>

namespace graaf::algorithm {

namespace {

template <typename T>
struct DijkstraShortestPathTest : public testing::Test {
  using graph_t = typename T::first_type;
  using edge_t = typename T::second_type;
};

TYPED_TEST_SUITE(DijkstraShortestPathTest,
                 utils::fixtures::weighted_graph_types);

template <typename T>
struct DijkstraShortestPathSignedTypesTest : public testing::Test {
  using graph_t = typename T::first_type;
  using edge_t = typename T::second_type;
};

TYPED_TEST_SUITE(DijkstraShortestPathSignedTypesTest,
                 utils::fixtures::weighted_graph_signed_types);

struct read_counting_edge : public weighted_edge<int> {
  explicit read_counting_edge(int weight) : weight{weight} {}

  [[nodiscard]] int get_weight() const noexcept override {
    ++reads;
    return weight;
  }

  int weight{};
  mutable int reads{0};
};

}  // namespace

TYPED_TEST(DijkstraShortestPathTest, DijkstraMinimalShortestPath) {
  // GIVEN
  using graph_t = typename TestFixture::graph_t;
  using edge_t = typename TestFixture::edge_t;
  using weight_t = decltype(get_weight(std::declval<edge_t>()));

  graph_t graph{};

  const auto vertex_id_1{graph.add_vertex(10)};

  // WHEN;
  const auto path = dijkstra_shortest_path(graph, vertex_id_1, vertex_id_1);

  // THEN
  const graph_path<weight_t> expected_path{{vertex_id_1}, 0};
  ASSERT_EQ(path, expected_path);
}

TYPED_TEST(DijkstraShortestPathTest, DijkstraNoAvailablePath) {
  // GIVEN
  using graph_t = typename TestFixture::graph_t;

  graph_t graph{};

  const auto vertex_id_1{graph.add_vertex(10)};
  const auto vertex_id_2{graph.add_vertex(20)};

  // WHEN;
  const auto path = dijkstra_shortest_path(graph, vertex_id_1, vertex_id_2);

  // THEN
  ASSERT_FALSE(path.has_value());
}

TYPED_TEST(DijkstraShortestPathTest, DijkstraSimpleShortestPath) {
  // GIVEN
  using graph_t = typename TestFixture::graph_t;
  using edge_t = typename TestFixture::edge_t;
  using weight_t = decltype(get_weight(std::declval<edge_t>()));

  graph_t graph{};

  const auto vertex_id_1{graph.add_vertex(10)};
  const auto vertex_id_2{graph.add_vertex(20)};
  graph.add_edge(vertex_id_1, vertex_id_2, edge_t{static_cast<weight_t>(3)});

  // WHEN
  const auto path = dijkstra_shortest_path(graph, vertex_id_1, vertex_id_2);

  // THEN
  const graph_path<weight_t> expected_path{{vertex_id_1, vertex_id_2}, 3};
  ASSERT_EQ(path, expected_path);
}

TYPED_TEST(DijkstraShortestPathTest, DijkstraMoreComplexShortestPath) {
  // GIVEN
  using graph_t = typename TestFixture::graph_t;
  using edge_t = typename TestFixture::edge_t;
  using weight_t = decltype(get_weight(std::declval<edge_t>()));

  graph_t graph{};

  const auto vertex_id_1{graph.add_vertex(10)};
  const auto vertex_id_2{graph.add_vertex(20)};
  const auto vertex_id_3{graph.add_vertex(30)};
  const auto vertex_id_4{graph.add_vertex(40)};
  const auto vertex_id_5{graph.add_vertex(50)};

  graph.add_edge(vertex_id_1, vertex_id_2, edge_t{static_cast<weight_t>(1)});
  graph.add_edge(vertex_id_2, vertex_id_3, edge_t{static_cast<weight_t>(2)});
  graph.add_edge(vertex_id_1, vertex_id_3, edge_t{static_cast<weight_t>(3)});
  graph.add_edge(vertex_id_3, vertex_id_4, edge_t{static_cast<weight_t>(4)});
  graph.add_edge(vertex_id_4, vertex_id_5, edge_t{static_cast<weight_t>(5)});
  graph.add_edge(vertex_id_3, vertex_id_5, edge_t{static_cast<weight_t>(6)});

  // WHEN
  const auto path = dijkstra_shortest_path(graph, vertex_id_1, vertex_id_5);

  // THEN
  const graph_path<weight_t> expected_path{
      {vertex_id_1, vertex_id_3, vertex_id_5}, 9};
  ASSERT_EQ(path, expected_path);
}

TYPED_TEST(DijkstraShortestPathTest, DijkstraCyclicShortestPath) {
  // GIVEN
  using graph_t = typename TestFixture::graph_t;
  using edge_t = typename TestFixture::edge_t;
  using weight_t = decltype(get_weight(std::declval<edge_t>()));

  graph_t graph{};

  const auto vertex_id_1{graph.add_vertex(10)};
  const auto vertex_id_2{graph.add_vertex(20)};
  const auto vertex_id_3{graph.add_vertex(30)};
  const auto vertex_id_4{graph.add_vertex(40)};
  const auto vertex_id_5{graph.add_vertex(50)};

  graph.add_edge(vertex_id_1, vertex_id_2, edge_t{static_cast<weight_t>(1)});
  graph.add_edge(vertex_id_2, vertex_id_3, edge_t{static_cast<weight_t>(2)});
  graph.add_edge(vertex_id_3, vertex_id_4, edge_t{static_cast<weight_t>(3)});
  graph.add_edge(vertex_id_4, vertex_id_2, edge_t{static_cast<weight_t>(4)});
  graph.add_edge(vertex_id_3, vertex_id_5, edge_t{static_cast<weight_t>(5)});

  // WHEN
  const auto path = dijkstra_shortest_path(graph, vertex_id_1, vertex_id_5);

  // THEN
  const graph_path<weight_t> expected_path{
      {vertex_id_1, vertex_id_2, vertex_id_3, vertex_id_5}, 8};
  ASSERT_EQ(path, expected_path);
}

TYPED_TEST(DijkstraShortestPathSignedTypesTest, DijkstraNegativeWeight) {
  // GIVEN
  using graph_t = typename TestFixture::graph_t;
  using edge_t = typename TestFixture::edge_t;
  using weight_t = decltype(get_weight(std::declval<edge_t>()));

  graph_t graph{};

  const auto vertex_id_1{graph.add_vertex(10)};
  const auto vertex_id_2{graph.add_vertex(20)};
  graph.add_edge(vertex_id_1, vertex_id_2, edge_t{static_cast<weight_t>(-1)});

  //  THEN
  ASSERT_THROW(
      {
        try {
          // Call the get_edge function for non-existing vertices
          [[maybe_unused]] const auto path{
              dijkstra_shortest_path(graph, vertex_id_1, vertex_id_2)};
          // If the above line doesn't throw an exception, fail the test
          FAIL()
              << "Expected std::invalid_argument exception, but no exception "
                 "was thrown.";
        } catch (const std::invalid_argument &ex) {
          // Verify that the exception message contains the expected error
          // message
          EXPECT_EQ(
              ex.what(),
              fmt::format(
                  "Negative edge weight [{}] between vertices [{}] -> [{}].",
                  -1, vertex_id_1, vertex_id_2));
          throw;
        }
      },
      std::invalid_argument);
}

TEST(DijkstraShortestPathEdgeScanTest, DijkstraScansEachVertexOnce) {
  // GIVEN
  directed_graph<int, read_counting_edge> graph{};

  const auto start{graph.add_vertex(0)};
  const auto hub{graph.add_vertex(1)};
  const auto shortcut{graph.add_vertex(2)};
  const auto leaf{graph.add_vertex(3)};
  const auto unreachable{graph.add_vertex(4)};

  graph.add_edge(start, hub, read_counting_edge{10});
  graph.add_edge(start, shortcut, read_counting_edge{1});
  graph.add_edge(shortcut, hub, read_counting_edge{1});
  graph.add_edge(hub, leaf, read_counting_edge{1});

  // WHEN
  const auto path{dijkstra_shortest_path(graph, start, unreachable)};

  // THEN
  ASSERT_FALSE(path.has_value());
  ASSERT_EQ(graph.get_edge(hub, leaf).reads, 1);
}

}  // namespace graaf::algorithm
