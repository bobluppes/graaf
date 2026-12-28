#include <graaflib/algorithm/minimum_spanning_tree/prim.h>
#include <gtest/gtest.h>
#include <utils/scenarios/scenarios.h>

#include <functional>
#include <unordered_set>
#include <vector>

namespace graaf::algorithm {

namespace {

using utils::scenarios::vertex_id_for;
using graph_t = undirected_graph<int, int>;
using mst_tree_t = tree<vertex_id_t, int>;

struct branch {
  int weight;
  int vertex_value;
  std::vector<branch> children{};
};

void add_branches(const graph_t& graph, mst_tree_t::tree_node& parent,
                  const std::vector<branch>& branches) {
  for (const auto& [weight, vertex, children] : branches) {
    auto* child{parent.add_child(weight, vertex_id_for(graph, vertex))};
    add_branches(graph, *child, children);
  }
}

[[nodiscard]] mst_tree_t expected_tree(const graph_t& graph, vertex_id_t root,
                                       const std::vector<branch>& branches) {
  mst_tree_t result{root};
  add_branches(graph, *result.root(), branches);
  return result;
}

// Recursive on purpose: only used in this test file to compare the small,
// hand-built trees below, so recursion depth is bounded by construction and
// can never approach a real call-stack limit. graaf::tree deliberately does
// not expose this as operator== - a general-purpose comparison would need to
// either accept that risk for arbitrarily large trees or take on much more
// complexity to avoid it, and no production code needs tree equality today.
[[nodiscard]] bool trees_equal(const mst_tree_t::tree_node& lhs,
                               const mst_tree_t::tree_node& rhs);

// A child, keyed by the edge value towards it and its subtree. Equality
// recurses back into trees_equal, so two child_keys are equal iff their
// whole subtrees are. Hashing only needs to agree with that (equal children
// always have the same root vertex, since trees_equal checks that first),
// not capture the full subtree, so hashing just the root vertex is enough.
struct child_key {
  int edge_value;
  const mst_tree_t::tree_node* node;

  [[nodiscard]] bool operator==(const child_key& other) const {
    return edge_value == other.edge_value && trees_equal(*node, *other.node);
  }
};

struct child_key_hash {
  [[nodiscard]] std::size_t operator()(const child_key& key) const {
    return std::hash<vertex_id_t>{}(key.node->value);
  }
};

bool trees_equal(const mst_tree_t::tree_node& lhs,
                 const mst_tree_t::tree_node& rhs) {
  if (lhs.value != rhs.value) {
    return false;
  }

  const auto children_of{[](const auto& node) {
    std::unordered_set<child_key, child_key_hash> children{};
    for (const auto& link : node.children) {
      children.insert(child_key{link.value, link.child.get()});
    }
    return children;
  }};

  // unordered_set::operator== compares the two sets element for element
  // regardless of insertion order, using child_key::operator== (which
  // recurses back into trees_equal) - so the order-independent matching of
  // children is handled entirely by the standard library, not hand-rolled
  // here.
  return children_of(lhs) == children_of(rhs);
}

[[nodiscard]] bool trees_equal(const mst_tree_t& lhs, const mst_tree_t& rhs) {
  return trees_equal(*lhs.root(), *rhs.root());
}

}  // namespace

TEST(PrimMstTest, SingleVertex) {
  // GIVEN
  graph_t graph{};
  const auto start_vertex{graph.add_vertex(10)};

  const mst_tree_t expected{start_vertex};

  // WHEN
  const auto mst{prim_minimum_spanning_tree(graph, start_vertex)};

  // THEN - The mst is a single node with no children
  ASSERT_TRUE(mst.has_value());
  ASSERT_TRUE(trees_equal(*mst, expected));
}

TEST(PrimMstTest, DisconnectedGraph) {
  // GIVEN
  graph_t graph{};
  const auto start_vertex{graph.add_vertex(10)};
  [[maybe_unused]] const auto vertex_1{graph.add_vertex(20)};
  [[maybe_unused]] const auto vertex_2{graph.add_vertex(30)};

  graph.add_edge(start_vertex, vertex_1, 100);

  // WHEN
  const auto mst{prim_minimum_spanning_tree(graph, start_vertex)};

  // THEN - No MST as we cannot span the graph
  ASSERT_FALSE(mst.has_value());
}

TEST(PrimMstTest, SingleEdge) {
  // GIVEN
  graph_t graph{};

  const auto start_vertex{graph.add_vertex(10)};
  const auto vertex_1{graph.add_vertex(20)};

  graph.add_edge(start_vertex, vertex_1, 100);

  const auto expected{expected_tree(graph, start_vertex, {{100, 20}})};

  // WHEN
  const auto mst{prim_minimum_spanning_tree(graph, start_vertex)};

  // THEN
  ASSERT_TRUE(mst.has_value());
  ASSERT_TRUE(trees_equal(*mst, expected));
}

TEST(PrimMstTest, TreeGraphStartAtRoot) {
  // GIVEN
  const auto scenario{utils::scenarios::create_tree_scenario<graph_t>()};

  // We start at the root node of the tree
  const auto start_vertex{vertex_id_for(scenario.graph, 10)};

  // Since the graph is a tree we expect all edges in the graph, oriented
  // away from the start vertex.
  const std::vector<branch> branches{
      {100, 20},
      {200, 30, {{300, 40}, {400, 50}}},
  };
  const auto expected{expected_tree(scenario.graph, start_vertex, branches)};

  // WHEN
  const auto mst{prim_minimum_spanning_tree(scenario.graph, start_vertex)};

  // THEN
  ASSERT_TRUE(mst.has_value());
  ASSERT_TRUE(trees_equal(*mst, expected));
}

TEST(PrimMstTest, TreeGraphStartAtLeaf) {
  // GIVEN
  const auto scenario{utils::scenarios::create_tree_scenario<graph_t>()};

  // We start at a leaf node of the tree
  const auto start_vertex{vertex_id_for(scenario.graph, 40)};

  // Since the graph is a tree we expect all edges in the graph, now oriented
  // outwards from the leaf we started at instead of the original root.
  const std::vector<branch> branches{
      {300, 30, {{200, 10, {{100, 20}}}, {400, 50}}},
  };
  const auto expected{expected_tree(scenario.graph, start_vertex, branches)};

  // WHEN
  const auto mst{prim_minimum_spanning_tree(scenario.graph, start_vertex)};

  // THEN
  ASSERT_TRUE(mst.has_value());
  ASSERT_TRUE(trees_equal(*mst, expected));
}

TEST(PrimMstTest, SimpleGraph) {
  // GIVEN
  const auto scenario{
      utils::scenarios::create_simple_graph_scenario<graph_t>()};
  const auto start_vertex{vertex_id_for(scenario.graph, 20)};

  const std::vector<branch> branches{
      {100, 10},
      {200, 30, {{400, 40, {{500, 50}}}}},
  };
  const auto expected{expected_tree(scenario.graph, start_vertex, branches)};

  // WHEN
  const auto mst{prim_minimum_spanning_tree(scenario.graph, start_vertex)};

  // THEN
  ASSERT_TRUE(mst.has_value());
  ASSERT_TRUE(trees_equal(*mst, expected));
}

}  // namespace graaf::algorithm
