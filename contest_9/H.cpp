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
    size_t to;
    long long capacity;
    long long flow;
    size_t rev;
    int id;
  };

  size_t n_;
  vector<vector<Edge>> adj_;
  vector<int> level_;
  vector<size_t> ptr_;

  bool Bfs(int start, int end, long long delta) {
    fill(level_.begin(), level_.end(), -1);
    level_[start] = 0;
    queue<int> q;
    q.push(start);

    while (!q.empty()) {
      int u = q.front();
      q.pop();
      for (const auto& e : adj_[u]) {
        if (e.capacity - e.flow >= delta && level_[e.to] == -1) {
          level_[e.to] = level_[u] + 1;
          q.push(static_cast<int>(e.to));
        }
      }
    }
    return level_[end] != -1;
  }

  long long Dfs(size_t u, int end, long long pushed, long long delta) {
    if (pushed == 0 || static_cast<int>(u) == end) {
      return pushed;
    }
    for (size_t& i = ptr_[u]; i < adj_[u].size(); ++i) {
      Edge& e = adj_[u][i];
      size_t v = e.to;

      if (level_[v] == level_[u] + 1 && e.capacity - e.flow >= delta) {
        long long tr = Dfs(v, end, std::min(pushed, e.capacity - e.flow), delta);
        if (tr == 0) {
          continue;
        }
        e.flow += tr;
        adj_[v][e.rev].flow -= tr;
        return tr;
      }
    }
    return 0;
  }

 public:
  explicit Graph(size_t n) : n_(n) {
    adj_.resize(n + 1);
    level_.resize(n + 1);
    ptr_.resize(n + 1);
  }

  void Add(size_t u, size_t v, long long c, int id) {
    size_t rev_u = adj_[v].size();
    adj_[u].push_back({v, c, 0, rev_u, id});
    adj_[v].push_back({u, 0, 0, adj_[u].size() - 1, -1});
  }

  long long Solve(int start, int end) {
    long long max_f = 0;
    const long long cDelta = 1LL << 60;
    const long long cMax = 1e18;

    for (long long delta = cDelta; delta > 0; delta = delta / 2) {
      while (Bfs(start, end, delta)) {
        fill(ptr_.begin(), ptr_.end(), 0);
        while (long long pushed = Dfs(start, end, cMax, delta)) {
          max_f += pushed;
        }
      }
    }
    return max_f;
  }

  vector<long long> GetFlows(int m) {
    vector<long long> res(m);
    for (size_t i = 1; i <= n_; ++i) {
      for (const auto& e : adj_[i]) {
        if (e.id != -1) {
          res[e.id] = e.flow;
        }
      }
    }
    return res;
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
    long long c;
    cin >> u >> v >> c;
    g.Add(u, v, c, i);
  }

  cout << g.Solve(1, n) << "\n";
  vector<long long> flows = g.GetFlows(m);
  for (int i = 0; i < m; ++i) {
    cout << flows[i] << "\n";
  }
}