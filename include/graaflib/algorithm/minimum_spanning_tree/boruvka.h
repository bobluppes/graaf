#pragma once

#include <graaflib/graph.h>
#include <graaflib/types.h>

#include <vector>

namespace graaf::algorithm {

/**
 * Computes a minimum spanning forest using Boruvka's algorithm.
 * Each round selects a lightest outgoing edge per connected component.
 *
 * @param graph An undirected graph.
 * @return The edge IDs of a minimum spanning tree for each component.
 */
template <typename V, typename E>
[[nodiscard]] std::vector<edge_id_t> boruvka_minimum_spanning_tree(
    const graph<V, E, graph_type::UNDIRECTED>& graph);

}  // namespace graaf::algorithm

#include "boruvka.tpp"
