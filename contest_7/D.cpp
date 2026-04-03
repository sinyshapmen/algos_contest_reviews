#include <algorithm>
#include <iostream>
#include <vector>
using std::cin;
using std::cout;
using std::vector;

vector<vector<int>> adj;
vector<vector<int>> r_adj;
vector<int> color;
vector<bool> hist;
vector<int> res;
vector<int> comp;

void Dfs1(int v) {
  color[v] = 1;
  for (int u : adj[v]) {
    if (color[u] == 0) {
      Dfs1(u);
    }
  }
  color[v] = 2;
  res.push_back(v);
}

void Dfs2(int v, int c) {
  hist[v] = true;
  comp[v] = c;
  for (int u : r_adj[v]) {
    if (!hist[u]) {
      Dfs2(u, c);
    }
  }
}

int main() {
  int n;
  int m;
  cin >> n >> m;

  adj.resize(n + 1);
  r_adj.resize(n + 1);
  color.resize(n + 1, 0);
  hist.resize(n + 1, false);
  comp.resize(n + 1, 0);

  for (int i = 0; i < m; ++i) {
    int u;
    int v;
    cin >> u >> v;
    adj[u].push_back(v);
    r_adj[v].push_back(u);
  }

  for (int v = 1; v <= n; ++v) {
    if (color[v] == 0) {
      Dfs1(v);
    }
  }

  int cnt = 0;
  for (int i = res.size() - 1; i >= 0; --i) {
    int v = res[i];
    if (!hist[v]) {
      ++cnt;
      Dfs2(v, cnt);
    }
  }

  cout << cnt << '\n';
  for (int v = 1; v <= n; ++v) {
    cout << comp[v] << ' ';
  }
}