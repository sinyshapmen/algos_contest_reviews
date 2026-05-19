#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using std::cin;
using std::cout;
using std::min;
using std::queue;
using std::vector;

class Graph {
 private:
  struct Edge {
    size_t from;
    size_t to;
    long long cap;
    size_t id;
  };

  size_t n_;
  vector<vector<long long>> amounts_;
  vector<vector<long long>> flows_;
  vector<int> parent_;
  vector<Edge> edge_list_;

  bool Bfs(size_t start, size_t end) {
    fill(parent_.begin(), parent_.end(), -1);
    queue<int> q;
    q.push(static_cast<int>(start));
    parent_[start] = static_cast<int>(start);

    while (!q.empty()) {
      int u = q.front();
      q.pop();

      for (size_t v = 1; v <= n_; ++v) {
        if (parent_[v] == -1 && (amounts_[u][v] - flows_[u][v] > 0)) {
          parent_[v] = u;
          q.push(static_cast<int>(v));
        }
      }
    }
    return parent_[end] != -1;
  }

 public:
  explicit Graph(size_t n) : n_(n) {
    amounts_.assign(n + 1, vector<long long>(n + 1, 0));
    flows_.assign(n + 1, vector<long long>(n + 1, 0));
    parent_.resize(n + 1);
  }

  void Add(size_t u, size_t v, int c, size_t id) {
    amounts_[u][v] += c;
    amounts_[v][u] += c;
    edge_list_.push_back({u, v, c, id});
  }

  // returns (result_edges, max_flow)
  std::pair<vector<size_t>, long long> SolveResult() {
    size_t start = 1;
    size_t end = n_;
    long long max_flow = 0;
    const long long cMax = 1e18;

    while (Bfs(start, end)) {
      long long path_flow = cMax;
      for (int v = static_cast<int>(end); v > static_cast<int>(start);
           v = parent_[v]) {
        int u = parent_[v];
        path_flow = std::min(path_flow, amounts_[u][v] - flows_[u][v]);
      }
      for (int v = static_cast<int>(end); v > static_cast<int>(start);
           v = parent_[v]) {
        int u = parent_[v];
        flows_[u][v] += path_flow;
        flows_[v][u] -= path_flow;
      }
      max_flow += path_flow;
    }

    Bfs(start, end);
    vector<size_t> result_edges;
    for (size_t i = 0; i < edge_list_.size(); ++i) {
      size_t u = edge_list_[i].from;
      size_t v = edge_list_[i].to;
      if ((parent_[u] != -1 && parent_[v] == -1) ||
          (parent_[v] != -1 && parent_[u] == -1)) {
        result_edges.push_back(edge_list_[i].id);
      }
    }

    return {result_edges, max_flow};
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  cin.tie(nullptr);

  size_t n;
  size_t m;
  cin >> n >> m;
  Graph maing(n);

  for (size_t i = 1; i <= m; ++i) {
    size_t u;
    size_t v;
    int c;
    cin >> u >> v >> c;
    maing.Add(u, v, c, i);
  }

  auto [res_edges, max_flow] = maing.SolveResult();
  cout << res_edges.size() << " " << max_flow << "\n";
  for (size_t id : res_edges) cout << id << ' ';
}