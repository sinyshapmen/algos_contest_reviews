#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using std::cin;
using std::cout;
using std::min;
using std::queue;
using std::vector;

struct Edge {
  int u;
  int v;
  int c;
  int id;
};

class Graph {
 private:
  int n_;
  vector<vector<long long>> amounts_;
  vector<vector<long long>> flows_;
  vector<int> parent_;
  vector<Edge> edge_list_;

  bool Bfs(int start, int end) {
    fill(parent_.begin(), parent_.end(), -1);
    queue<int> q;
    q.push(start);
    parent_[start] = start;

    while (!q.empty()) {
      int u = q.front();
      q.pop();

      for (int v = 1; v <= n_; ++v) {
        if (parent_[v] == -1 && (amounts_[u][v] - flows_[u][v] > 0)) {
          parent_[v] = u;
          q.push(v);
        }
      }
    }
    return parent_[end] != -1;
  }

 public:
  Graph(int n) : n_(n) {
    amounts_.assign(n + 1, vector<long long>(n + 1, 0));
    flows_.assign(n + 1, vector<long long>(n + 1, 0));
    parent_.resize(n + 1);
  }

  void Add(int u, int v, int c, int id) {
    amounts_[u][v] += c;
    amounts_[v][u] += c;
    edge_list_.push_back({u, v, c, id});
  }

  void Solve() {
    int start = 1;
    int end = n_;
    long long max_flow = 0;
    const long long cMax = 1e18;

    while (Bfs(start, end)) {
      long long path_flow = cMax;
      for (int v = end; v > start; v = parent_[v]) {
        int u = parent_[v];
        path_flow = min(path_flow, amounts_[u][v] - flows_[u][v]);
      }
      for (int v = end; v > start; v = parent_[v]) {
        int u = parent_[v];
        flows_[u][v] += path_flow;
        flows_[v][u] -= path_flow;
      }
      max_flow += path_flow;
    }

    Bfs(start, end);
    vector<int> result_edges;
    for (size_t i = 0; i < edge_list_.size(); ++i) {
      int u = edge_list_[i].u;
      int v = edge_list_[i].v;
      if ((parent_[u] != -1 && parent_[v] == -1) ||
          (parent_[v] != -1 && parent_[u] == -1)) {
        result_edges.push_back(edge_list_[i].id);
      }
    }

    cout << result_edges.size() << " " << max_flow << "\n";
    for (size_t i = 0; i < result_edges.size(); ++i) {
      cout << result_edges[i] << " ";
    }
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  int m;
  cin >> n >> m;
  Graph maing(n);

  for (int i = 1; i <= m; ++i) {
    int u;
    int v;
    int c;
    cin >> u >> v >> c;
    maing.Add(u, v, c, i);
  }

  maing.Solve();
}