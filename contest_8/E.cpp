#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::vector;

const int cFill = 100000;

struct Edge {
  int u;
  int v;
  int c;
};

int main() {
  int n;
  cin >> n;

  vector<Edge> edges;
  for (int i = 1; i <= n; ++i) {
    for (int j = 1; j <= n; ++j) {
      int a;
      cin >> a;
      if (a != cFill) {
        edges.push_back({i, j, a});
      }
    }
  }

  vector<int> dists(n + 1, 0);
  vector<int> parent(n + 1, -1);
  int last = -1;

  for (int i = 0; i < n; ++i) {
    last = -1;
    for (auto& [u, v, c] : edges) {
      if (dists[u] + c < dists[v]) {
        dists[v] = dists[u] + c;
        parent[v] = u;
        last = v;
      }
    }
  }

  if (last == -1) {
    cout << "NO";
    return 0;
  }

  int x = last;
  for (int i = 0; i < n; ++i) {
    x = parent[x];
  }

  vector<int> cycle;
  int cur = x;

  while (true) {
    cycle.push_back(cur);
    if (cur == x && cycle.size() > 1) {
      break;
    }
    cur = parent[cur];
  }

  std::reverse(cycle.begin(), cycle.end());

  cout << "YES" << "\n";
  cout << cycle.size() << "\n";
  for (int v : cycle) {
    cout << v << " ";
  }
}