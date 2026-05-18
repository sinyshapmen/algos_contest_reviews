#include <iostream>
#include <queue>
#include <vector>

using std::cin;
using std::cout;
using std::min;
using std::vector;

class Graph {
 private:
  struct Edge {
    size_t to;
    int capacity;
    int flow;
    int cost;
    size_t rev;
  };

  int n_;
  vector<vector<Edge>> adj_;
  vector<long long> dist_;
  vector<int> parent_edge_;
  vector<int> parent_node_;

  bool Spfa(int start, int end) {
    const long long cMax = 1e18;
    dist_.assign(n_ + 1, cMax);
    parent_node_.assign(n_ + 1, -1);
    parent_edge_.assign(n_ + 1, -1);
    vector<bool> in_queue(n_ + 1, false);
    std::queue<int> q;

    dist_[start] = 0;
    q.push(start);
    in_queue[start] = true;

    while (!q.empty()) {
      int u = q.front();
      q.pop();
      in_queue[u] = false;

      for (size_t i = 0; i < adj_[u].size(); ++i) {
        Edge& e = adj_[u][i];
        if (e.capacity - e.flow > 0 && dist_[e.to] > dist_[u] + e.cost) {
          dist_[e.to] = dist_[u] + e.cost;
          parent_node_[e.to] = u;
          parent_edge_[e.to] = static_cast<int>(i);
          if (!in_queue[e.to]) {
            q.push(static_cast<int>(e.to));
            in_queue[e.to] = true;
          }
        }
      }
    }
    return dist_[end] != cMax;
  }

 public:
  explicit Graph(int n) : n_(n) { adj_.resize(n + 1); }

  void Add(int u, int v, int c, int w) {
    size_t rev_u = adj_[v].size();
    adj_[u].push_back({static_cast<size_t>(v), c, 0, w, rev_u});
    adj_[v].push_back({static_cast<size_t>(u), 0, 0, -w, adj_[u].size() - 1});
  }

  long long Solve(int start, int end) {
    long long min_cost = 0;
    const int cSr = 1e9;

    while (Spfa(start, end)) {
      int path_flow = cSr;
      for (int v = end; v != start; v = parent_node_[v]) {
        int u = parent_node_[v];
        int idx = parent_edge_[v];
        path_flow = min(path_flow, adj_[u][idx].capacity - adj_[u][idx].flow);
      }

      for (int v = end; v != start; v = parent_node_[v]) {
        int u = parent_node_[v];
        int idx = parent_edge_[v];
        adj_[u][idx].flow += path_flow;
        size_t rev_idx = adj_[u][idx].rev;
        adj_[v][rev_idx].flow -= path_flow;
        min_cost += static_cast<long long>(path_flow) * adj_[u][idx].cost;
      }
    }
    return min_cost;
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  int m;
  cin >> n >> m;

  Graph g(n);
  for (int i = 0; i < m; ++i) {
    int u;
    int v;
    int c;
    int w;
    cin >> u >> v >> c >> w;
    g.Add(u, v, c, w);
  }

  cout << g.Solve(1, n);
}