#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::sort;
using std::vector;

struct Edge {
  size_t from;
  size_t to;
  int weight;

  bool operator<(const Edge& other) const { return weight < other.weight; }
};

class Dsu {
 public:
  explicit Dsu(size_t n) : vertices_(n + 1) {
    for (size_t vertex = 1; vertex <= n; ++vertex) {
      vertices_[vertex].parent = vertex;
    }
  }

  bool Unite(size_t left, size_t right) {
    left = Find(left);
    right = Find(right);
    if (left == right) {
      return false;
    }

    if (vertices_[left].rank < vertices_[right].rank) {
      std::swap(left, right);
    }

    vertices_[right].parent = left;
    if (vertices_[left].rank == vertices_[right].rank) {
      ++vertices_[left].rank;
    }
    return true;
  }

 private:
  struct Vertex {
    size_t parent = 0;
    size_t rank = 0;
    size_t tin = 0;
    size_t tout = 0;
  };

  size_t Find(size_t vertex) {
    if (vertices_[vertex].parent == vertex) {
      return vertex;
    }
    vertices_[vertex].parent = Find(vertices_[vertex].parent);
    return vertices_[vertex].parent;
  }

  vector<Vertex> vertices_;
};

long long SolveMstWeight(size_t n, vector<Edge>& edges) {
  sort(edges.begin(), edges.end());

  Dsu dsu(n);
  long long mst_weight = 0;
  size_t edges_cnt = 0;

  for (size_t i = 0; i < edges.size(); ++i) {
    if (dsu.Unite(edges[i].from, edges[i].to)) {
      mst_weight += edges[i].weight;
      ++edges_cnt;
      if (edges_cnt == n - 1) {
        break;
      }
    }
  }

  return mst_weight;
}

int main() {
  size_t n;
  size_t m;
  cin >> n >> m;

  vector<Edge> edges(m);
  for (size_t i = 0; i < m; ++i) {
    cin >> edges[i].from >> edges[i].to >> edges[i].weight;
  }

  long long mst_weight = SolveMstWeight(n, edges);
  cout << mst_weight;
}