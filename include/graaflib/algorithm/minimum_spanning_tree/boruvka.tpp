#pragma once

#include <graaflib/edge.h>

#include <algorithm>

#include "boruvka.h"
#include "disjoint_set.h"

namespace graaf::algorithm {

template <typename V, typename E>
std::vector<edge_id_t> boruvka_minimum_spanning_tree(
    const graph<V, E, graph_type::UNDIRECTED>& graph) {
  std::vector<vertex_id_t> parent, rank;
  for (const auto& vertex : graph.get_vertices()) {
    detail::do_make_set(vertex.first, parent, rank);
  }

  // Borrow entries from the immutable edge map. Live IDs can have gaps.
  using entry_t =
      typename undirected_graph<V, E>::edge_id_to_edge_t::value_type;
  std::vector<const entry_t*> cheapest(parent.size(), nullptr);
  std::vector<edge_id_t> forest;
  while (true) {
    std::fill(cheapest.begin(), cheapest.end(), nullptr);
    for (const auto& edge : graph.get_edges()) {
      const auto [u, v] = edge.first;
      const auto a = detail::do_find_set(u, parent);
      const auto b = detail::do_find_set(v, parent);
      if (a == b) continue;

      const auto weight = get_weight(edge.second);
      for (auto component : {a, b}) {
        auto& best = cheapest[component];
        if (!best || weight < get_weight(best->second) ||
            (weight == get_weight(best->second) && edge.first < best->first)) {
          best = &edge;
        }
      }
    }

    const auto previous_size = forest.size();
    for (const auto* edge : cheapest) {
      if (!edge) continue;
      const auto [u, v] = edge->first;
      // Another component may already have selected this edge.
      if (detail::do_find_set(u, parent) == detail::do_find_set(v, parent)) {
        continue;
      }
      detail::do_merge_sets(u, v, parent, rank);
      forest.push_back(edge->first);
    }
    // Disconnected components stop when none has an outgoing edge.
    if (forest.size() == previous_size) return forest;
  }
}

}  // namespace graaf::algorithm
