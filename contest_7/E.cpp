#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::min;
using std::pair;
using std::sort;
using std::vector;

class Graph {
 public:
  explicit Graph(size_t n)
      : n_(n),
        adj_(n_ + 1),
        tin_(n_ + 1, 0),
        low_(n_ + 1, 0),
        used_(n_ + 1, false),
        timer_(0) {}

  void AddEdge(size_t from, size_t to, size_t edge_id) {
    adj_[from].push_back({to, edge_id});
    adj_[to].push_back({from, edge_id});
  }

  void FindBridges() {
    for (size_t vertex = 1; vertex <= n_; ++vertex) {
      if (!used_[vertex]) {
        Dfs(vertex, 0);
      }
    }
  }

  vector<size_t> GetBridges() {
    sort(bridges_.begin(), bridges_.end());
    return bridges_;
  }

 private:
  void Dfs(size_t vertex, size_t parent_edge) {
    used_[vertex] = true;
    tin_[vertex] = low_[vertex] = ++timer_;

    for (size_t idx = 0; idx < adj_[vertex].size(); ++idx) {
      size_t to = adj_[vertex][idx].first;
      size_t edge_id = adj_[vertex][idx].second;

      if (edge_id == parent_edge) {
        continue;
      }
      if (used_[to]) {
        low_[vertex] = min(low_[vertex], tin_[to]);
      } else {
        Dfs(to, edge_id);
        low_[vertex] = min(low_[vertex], low_[to]);
        if (low_[to] > tin_[vertex]) {
          bridges_.push_back(edge_id);
        }
      }
    }
  }

  size_t n_;
  vector<vector<pair<size_t, size_t>>> adj_;
  vector<size_t> tin_;
  vector<size_t> low_;
  vector<bool> used_;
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