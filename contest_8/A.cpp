#include <iostream>
#include <limits>
#include <queue>
#include <vector>

using std::cin;
using std::cout;
using std::greater;
using std::pair;
using std::priority_queue;
using std::vector;

class Graph {
 public:
  explicit Graph(size_t n) : vertices_(n), adj_(n) {}

  void AddUndirectedEdge(size_t from, size_t to, int weight) {
    AddDirectedEdge(from, to, weight);
    AddDirectedEdge(to, from, weight);
  }

  vector<long long> BuildShortestPaths(size_t start) const {
    const long long kInf = std::numeric_limits<long long>::max() / 4;

    vector<long long> dist(vertices_.size(), kInf);
    dist[start] = 0;

    priority_queue<pair<long long, size_t>, vector<pair<long long, size_t>>, greater<>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
      auto [cur_dist, from] = pq.top();
      pq.pop();

      if (cur_dist > dist[from]) {
        continue;
      }

      for (const Edge& edge : adj_[from]) {
        if (dist[from] + edge.weight < dist[edge.to]) {
          dist[edge.to] = dist[from] + edge.weight;
          pq.push({dist[edge.to], edge.to});
        }
      }
    }

    return dist;
  }

 private:
  struct Edge {
    size_t to;
    int weight;
  };

  struct Vertex {
    size_t tin = 0;
    size_t tout = 0;
  };

  void AddDirectedEdge(size_t from, size_t to, int weight) {
    adj_[from].push_back({to, weight});
  }

  vector<Vertex> vertices_;
  vector<vector<Edge>> adj_;
};

vector<long long> SolveShortestPaths(const Graph& graph, size_t start) {
  return graph.BuildShortestPaths(start);
}

int main() {
  const long long kNull = 2009000999;

  size_t tests;
  cin >> tests;

  for (size_t test_id = 0; test_id < tests; ++test_id) {
    size_t n;
    size_t m;
    cin >> n >> m;

    Graph graph(n);
    for (size_t i = 0; i < m; ++i) {
      size_t from;
      size_t to;
      int weight;
      cin >> from >> to >> weight;
      graph.AddUndirectedEdge(from, to, weight);
    }

    size_t start;
    cin >> start;

    vector<long long> dist = SolveShortestPaths(graph, start);
    for (size_t vertex = 0; vertex < n; ++vertex) {
      if (dist[vertex] >= std::numeric_limits<long long>::max() / 8) {
        cout << kNull;
      } else {
        cout << dist[vertex];
      }
      cout << ' ';
    }
    cout << '\n';
  }
}