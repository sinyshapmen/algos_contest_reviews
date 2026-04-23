#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::min;
using std::sort;
using std::vector;

class Graph {
 public:
  explicit Graph(size_t n)
      : n_(n),
        adj_(n_ + 1),
        vertices_(n_ + 1),
        timer_(0) {}

  void AddEdge(size_t from, size_t to, size_t edge_id) {
    adj_[from].push_back({to, edge_id});
    adj_[to].push_back({from, edge_id});
  }

  void FindBridges() {
    for (size_t vertex = 1; vertex <= n_; ++vertex) {
      if (!vertices_[vertex].used) {
        FindBridgesDfs(vertex, 0);
      }
    }
  }

  vector<size_t> GetBridges() {
    sort(bridges_.begin(), bridges_.end());
    return bridges_;
  }

 private:
  struct Edge {
    size_t to;
    size_t id;
  };

  struct Vertex {
    size_t tin = 0;
    size_t low = 0;
    bool used{};
  };

  void FindBridgesDfs(size_t vertex, size_t parent_edge_id) {
    vertices_[vertex].used = true;
    vertices_[vertex].tin = vertices_[vertex].low = ++timer_;

    for (size_t edge_index = 0; edge_index < adj_[vertex].size(); ++edge_index) {
      const Edge& edge = adj_[vertex][edge_index];

      if (edge.id == parent_edge_id) {
        continue;
      }
      if (vertices_[edge.to].used) {
        vertices_[vertex].low = min(vertices_[vertex].low, vertices_[edge.to].tin);
      } else {
        FindBridgesDfs(edge.to, edge.id);
        vertices_[vertex].low = min(vertices_[vertex].low, vertices_[edge.to].low);
        if (vertices_[edge.to].low > vertices_[vertex].tin) {
          bridges_.push_back(edge.id);
        }
      }
    }
  }

  size_t n_;
  vector<vector<Edge>> adj_;
  vector<Vertex> vertices_;
  size_t timer_;
  vector<size_t> bridges_;
};

int main() {
  size_t n;
  size_t m;
  cin >> n >> m;

  Graph graph(n);

  for (size_t edge_id = 1; edge_id <= m; ++edge_id) {
    size_t from;
    size_t to;
    cin >> from >> to;
    graph.AddEdge(from, to, edge_id);
  }

  graph.FindBridges();
  vector<size_t> ans = graph.GetBridges();

  cout << ans.size() << "\n";
  for (size_t i = 0; i < ans.size(); ++i) {
    cout << ans[i] << "\n";
  }
}