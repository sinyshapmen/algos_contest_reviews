#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::sort;
using std::vector;

struct Edge {
  int u;
  int v;
  int weight;

  bool operator<(const Edge& other) const { return weight < other.weight; }
};

int FindSet(int v, vector<int>& parent) {
  if (v == parent[v]) {
    return v;
  }
  return parent[v] = FindSet(parent[v], parent);
}

bool UnionSets(int a, int b, vector<int>& parent) {
  a = FindSet(a, parent);
  b = FindSet(b, parent);
  if (a != b) {
    parent[b] = a;
    return true;
  }
  return false;
}

int main() {
  int n;
  int m;
  cin >> n >> m;

  vector<Edge> edges(m);
  for (int i = 0; i < m; ++i) {
    cin >> edges[i].u >> edges[i].v >> edges[i].weight;
  }

  sort(edges.begin(), edges.end());

  vector<int> parent(n + 1);
  for (int i = 1; i <= n; ++i) {
    parent[i] = i;
  }

  long long ost_weight = 0;
  int edges_cnt = 0;

  for (int i = 0; i < m; ++i) {
    if (UnionSets(edges[i].u, edges[i].v, parent)) {
      ost_weight += edges[i].weight;
      ++edges_cnt;
      if (edges_cnt == n - 1) {
        break;
      }
    }
  }

  cout << ost_weight;
}