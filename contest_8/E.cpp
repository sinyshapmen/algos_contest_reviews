#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::vector;

class Graph {
 public:
  explicit Graph(size_t n) : n_(n), vertices_(n_ + 1), edges_() {}

  void AddDirectedEdge(size_t from, size_t to, int weight) {
    edges_.push_back({from, to, weight});
  }

  bool FindNegativeCycle(vector<size_t>& cycle) {
    for (size_t vertex = 1; vertex <= n_; ++vertex) {
      vertices_[vertex].dist = 0;
      vertices_[vertex].parent = 0;
    }

    size_t last = 0;
    for (size_t i = 0; i < n_; ++i) {
      last = 0;
      for (const Edge& edge : edges_) {
        if (vertices_[edge.from].dist + edge.weight < vertices_[edge.to].dist) {
          vertices_[edge.to].dist = vertices_[edge.from].dist + edge.weight;
          vertices_[edge.to].parent = edge.from;
          last = edge.to;
        }
      }
    }

    if (last == 0) {
      return false;
    }

    size_t vertex = last;
    for (size_t i = 0; i < n_; ++i) {
      vertex = vertices_[vertex].parent;
    }

    cycle.clear();
    size_t cur = vertex;
    while (true) {
      cycle.push_back(cur);
      cur = vertices_[cur].parent;
      if (cur == vertex && cycle.size() > 1) {
        cycle.push_back(cur);
        break;
      }
    }

    std::reverse(cycle.begin(), cycle.end());
    return true;
  }

 private:
  struct Edge {
    size_t from;
    size_t to;
    int weight;
  };

  struct Vertex {
    long long dist = 0;
    size_t parent = 0;
    size_t tin = 0;
    size_t tout = 0;
  };

  size_t n_;
  vector<Vertex> vertices_;
  vector<Edge> edges_;
};

bool SolveNegativeCycle(Graph& graph, vector<size_t>& cycle) {
  return graph.FindNegativeCycle(cycle);
}

int main() {
  const int kFill = 100000;

  size_t n;
  cin >> n;

  Graph graph(n);
  for (size_t from = 1; from <= n; ++from) {
    for (size_t to = 1; to <= n; ++to) {
      int weight;
      cin >> weight;
      if (weight != kFill) {
        graph.AddDirectedEdge(from, to, weight);
      }
    }
  }

  vector<size_t> cycle;
  if (!SolveNegativeCycle(graph, cycle)) {
    cout << "NO";
    return 0;
  }

  cout << "YES" << "\n";
  cout << cycle.size() << "\n";
  for (size_t vertex : cycle) {
    cout << vertex << ' ';
  }
}