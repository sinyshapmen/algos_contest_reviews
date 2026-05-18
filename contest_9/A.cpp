#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::vector;

class Graph {
 public:
  Graph(int n, int k) : n_(n), k_(k), adj_(n) {}

  void AddEdge(int u, int v) { adj_[u].push_back(v); }

  int Solve(vector<int>& pairs) {
    pairs.assign(k_, -1);
    int cnt = 0;
    for (int i = 0; i < n_; ++i) {
      vector<bool> used(n_, false);
      if (Dfs(i, pairs, used)) ++cnt;
    }
    return cnt;
  }

 private:
  bool Dfs(int v, vector<int>& pairs, vector<bool>& used) {
    if (used[v]) return false;
    used[v] = true;
    for (int to : adj_[v]) {
      if (pairs[to] == -1 || Dfs(pairs[to], pairs, used)) {
        pairs[to] = v;
        return true;
      }
    }
    return false;
  }

  int n_;
  int k_;
  vector<vector<int>> adj_;
};

int main() {
  int n;
  int k;
  cin >> n >> k;

  Graph g(n, k);
  for (int i = 0; i < n; ++i) {
    int target;
    while (cin >> target && target != 0) {
      g.AddEdge(i, target - 1);
    }
  }

  vector<int> pairs;
  int cnt = g.Solve(pairs);

  cout << cnt << "\n";
  for (int i = 0; i < k; ++i) {
    if (pairs[i] != -1) {
      cout << pairs[i] + 1 << " " << i + 1 << "\n";
    }
  }
}