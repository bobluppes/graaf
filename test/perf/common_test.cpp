#include <common/connected_subgraph.h>
#include <common/dataset.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace perf_common {
namespace {

using edges_t = std::vector<std::pair<std::size_t, std::size_t>>;

TEST(DatasetTest, ReportsOnlyFirstOccurrenceOfEachUndirectedEdge) {
  edges_t edges{};
  read_dataset_edges(dataset::WEB_GOOGLE, [&](auto source, auto target) {
    edges.emplace_back(source, target);
  });

  const edges_t expected{{5, 3}, {5, 1}, {3, 1}, {3, 7},
                         {3, 6}, {1, 6}, {9, 10}};
  EXPECT_EQ(edges, expected);
}

TEST(DatasetTest, ThrowsWhenDatasetIsMissing) {
  EXPECT_THROW(read_dataset_edges(dataset::WEB_BERK_STAN, [](auto, auto) {}),
               std::runtime_error);
}

TEST(ConnectedSubgraphTest, StopsInBreadthFirstOrderAtVertexLimit) {
  auto result{compute_connected_subgraph(dataset::WEB_GOOGLE, 5, 4)};

  // Vertex 3 discovers 7 before 6, with only one slot left.
  const std::vector<std::size_t> expected_vertices{5, 3, 1, 7};
  EXPECT_EQ(result.vertices, expected_vertices);

  // The induced subgraph also includes the non-tree edge (1, 3).
  const edges_t expected_edges{{1, 3}, {1, 5}, {3, 5}, {3, 7}};
  std::sort(result.edges.begin(), result.edges.end());
  EXPECT_EQ(result.edges, expected_edges);
}

TEST(ConnectedSubgraphTest, StaysInStartComponentWhenLimitIsLarger) {
  const auto result{compute_connected_subgraph(dataset::WEB_GOOGLE, 10, 8)};

  const std::vector<std::size_t> expected_vertices{10, 9};
  const edges_t expected_edges{{9, 10}};
  EXPECT_EQ(result.vertices, expected_vertices);
  EXPECT_EQ(result.edges, expected_edges);
}

TEST(ConnectedSubgraphTest, LimitOfOneKeepsOnlyStartVertex) {
  const auto result{compute_connected_subgraph(dataset::WEB_GOOGLE, 5, 1)};

  EXPECT_EQ(result.vertices, std::vector<std::size_t>{5});
  EXPECT_TRUE(result.edges.empty());
}

}  // namespace
}  // namespace perf_common
