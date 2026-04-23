#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::vector;

class Graph {
 public:
  explicit Graph(size_t n)
      : n_(n),
        adj_(n_ + 1),
        rev_adj_(n_ + 1),
        vertices_(n_ + 1) {}

  void AddEdge(size_t from, size_t to) {
    adj_[from].push_back({to});
    rev_adj_[to].push_back({from});
  }

  size_t BuildScc() {
    for (size_t vertex = 1; vertex <= n_; ++vertex) {
      if (vertices_[vertex].color == 0) {
        BuildOrderDfs(vertex);
      }
    }

    size_t comp_cnt = 0;
    for (size_t idx = order_.size(); idx > 0; --idx) {
      size_t vertex = order_[idx - 1];
      if (!vertices_[vertex].used) {
        ++comp_cnt;
        MarkComponentDfs(vertex, comp_cnt);
      }
    }
    return comp_cnt;
  }

  size_t GetComponent(size_t vertex) const {
    return vertices_[vertex].comp_id;
  }

 private:
  struct Edge {
    size_t to;
  };

  struct Vertex {
    int color = 0;
    bool used{};
    size_t comp_id = 0;
  };

  void BuildOrderDfs(size_t vertex) {
    vertices_[vertex].color = 1;
    for (const Edge& edge : adj_[vertex]) {
      if (vertices_[edge.to].color == 0) {
        BuildOrderDfs(edge.to);
      }
    }
    vertices_[vertex].color = 2;
    order_.push_back(vertex);
  }

  void MarkComponentDfs(size_t vertex, size_t comp_id) {
    vertices_[vertex].used = true;
    vertices_[vertex].comp_id = comp_id;
    for (const Edge& edge : rev_adj_[vertex]) {
      if (!vertices_[edge.to].used) {
        MarkComponentDfs(edge.to, comp_id);
      }
    }
  }

  size_t n_;
  vector<vector<Edge>> adj_;
  vector<vector<Edge>> rev_adj_;
  vector<Vertex> vertices_;
  vector<size_t> order_;
};

int main() {
  size_t n;
  size_t m;
  cin >> n >> m;

  Graph graph(n);

  for (size_t i = 0; i < m; ++i) {
    size_t from;
    size_t to;
    cin >> from >> to;
    graph.AddEdge(from, to);
  }

  size_t comp_cnt = graph.BuildScc();
  cout << comp_cnt << '\n';
  for (size_t vertex = 1; vertex <= n; ++vertex) {
    cout << graph.GetComponent(vertex) << ' ';
  }
}