#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::min;
using std::pair;
using std::sort;
using std::vector;

vector<vector<pair<int, int>>> adj;
vector<int> pos;
vector<int> low;
int timer = 0;
vector<int> ans;

void Dfs(int v, int parent) {
  pos[v] = low[v] = timer++;
  for (int i = 0; i < (int)adj[v].size(); i++) {
    int u = adj[v][i].first;
    int path = adj[v][i].second;

    if (path == parent) {
      continue;
    }
    if (pos[u] != -1) {
      low[v] = min(low[v], pos[u]);
    } else {
      Dfs(u, path);
      low[v] = min(low[v], low[u]);
      if (low[u] > pos[v]) {
        ans.push_back(path);
      }
    }
  }
}

int main() {
  int n;
  int m;
  cin >> n >> m;

  adj.resize(n + 1);
  pos.assign(n + 1, -1);
  low.assign(n + 1, -1);

  for (int i = 1; i <= m; ++i) {
    int u;
    int v;
    cin >> u >> v;
    adj[u].push_back({v, i});
    adj[v].push_back({u, i});
  }

  for (int i = 1; i <= n; ++i) {
    if (pos[i] == -1) {
      Dfs(i, -1);
    }
  }

  sort(ans.begin(), ans.end());

  cout << ans.size() << "\n";
  for (int i = 0; i < (int)ans.size(); ++i) {
    cout << ans[i] << "\n";
  }
}