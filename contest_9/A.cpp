#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::vector;

bool Dfs(int v, const vector<vector<int>>& adj, vector<int>& pairs,
         vector<bool>& used) {
  if (used[v]) {
    return false;
  }
  used[v] = true;

  for (int to : adj[v]) {
    if (pairs[to] == -1 || Dfs(pairs[to], adj, pairs, used)) {
      pairs[to] = v;
      return true;
    }
  }

  return false;
}

int main() {
  int n;
  int k;
  cin >> n >> k;

  vector<vector<int>> adj(n);
  for (int i = 0; i < n; ++i) {
    int target;
    while (cin >> target && target != 0) {
      adj[i].push_back(target - 1);
    }
  }

  vector<int> pairs(k, -1);
  int cnt = 0;

  for (int i = 0; i < n; ++i) {
    vector<bool> used(n, false);
    if (Dfs(i, adj, pairs, used)) {
      ++cnt;
    }
  }

  cout << cnt << "\n";
  for (int i = 0; i < k; ++i) {
    if (pairs[i] != -1) {
      cout << pairs[i] + 1 << " " << i + 1 << "\n";
    }
  }
}