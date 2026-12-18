#pragma once

#include <graaflib/types.h>

#include <utility>
#include <vector>

namespace graaf::algorithm::detail {

// Disjoint Set Union to maintain sets of vertices.
//
// parent/rank are indexed directly by vertex_id_t: do_make_set() is called
// once per vertex up front, before any find/merge, so by the time a
// vertex_id_t reaches do_find_set() or do_merge_sets() its slot is already
// there.
inline void do_make_set(vertex_id_t v, std::vector<vertex_id_t>& parent,
                        std::vector<vertex_id_t>& rank) {
  if (v >= parent.size()) {
    parent.resize(v + 1);
    rank.resize(v + 1);
  }
  parent[v] = v;
  rank[v] = 0;
}

inline vertex_id_t do_find_set(vertex_id_t vertex,
                               std::vector<vertex_id_t>& parent) {
  if (vertex == parent[vertex]) {
    return vertex;
  }
  return parent[vertex] = do_find_set(parent[vertex], parent);
}

inline void do_merge_sets(vertex_id_t vertex_a, vertex_id_t vertex_b,
                          std::vector<vertex_id_t>& parent,
                          std::vector<vertex_id_t>& rank) {
  vertex_a = do_find_set(vertex_a, parent);
  vertex_b = do_find_set(vertex_b, parent);

  if (vertex_a != vertex_b) {
    if (rank[vertex_a] < rank[vertex_b]) {
      std::swap(vertex_a, vertex_b);
    }
    parent[vertex_b] = vertex_a;

    if (rank[vertex_a] == rank[vertex_b]) {
      ++rank[vertex_a];
    }
  }
}

}  // namespace graaf::algorithm::detail
