#include <iostream>
#include <queue>
#include <vector>

using std::cin;
using std::cout;
using std::greater;
using std::pair;
using std::priority_queue;
using std::vector;

const int cInf = 1e9;
const int cNull = 2009000999;

vector<int> GetDists(int n, int s, vector<vector<pair<int, int>>>& db) {
  vector<int> dists(n, cInf);
  dists[s] = 0;

  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
  pq.push({0, s});

  while (!pq.empty()) {
    auto [ds, u] = pq.top();
    pq.pop();

    if (ds > dists[u]) {
      continue;
    }

    for (auto [v, wgh] : db[u]) {
      if (dists[u] + wgh < dists[v]) {
        dists[v] = dists[u] + wgh;
        pq.push({dists[v], v});
      }
    }
  }

  for (int i = 0; i < n; ++i) {
    if (dists[i] == cInf) {
      dists[i] = cNull;
    }
  }

  return dists;
}

int main() {
  int tests;
  cin >> tests;

  while (tests-- != 0) {
    int n;
    int m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> db(n);
    for (int i = 0; i < m; ++i) {
      int u;
      int v;
      int c;
      cin >> u >> v >> c;
      db[u].push_back({v, c});
      db[v].push_back({u, c});
    }

    int s;
    cin >> s;

    vector<int> dists = GetDists(n, s, db);
    for (int i = 0; i < n; ++i) {
      cout << dists[i] << " ";
    }
  }
}