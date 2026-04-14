#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::vector;

class Graph {
 public:
  explicit Graph(size_t n)
      : n_(n),
        adj_(n_ + 1),
        rev_adj_(n_ + 1),
        color_(n_ + 1, 0),
        used_(n_ + 1, false),
        comp_(n_ + 1, 0) {}

  void AddEdge(size_t from, size_t to) {
    adj_[from].push_back(to);
    rev_adj_[to].push_back(from);
  }

  size_t BuildScc() {
    for (size_t vertex = 1; vertex <= n_; ++vertex) {
      if (color_[vertex] == 0) {
        Dfs1(vertex);
      }
    }

    size_t comp_cnt = 0;
    for (size_t idx = order_.size(); idx > 0; --idx) {
      size_t vertex = order_[idx - 1];
      if (!used_[vertex]) {
        ++comp_cnt;
        Dfs2(vertex, comp_cnt);
      }
    }
    return comp_cnt;
  }

  const vector<size_t>& GetComp() const {
    return comp_;
  }

 private:
  void Dfs1(size_t vertex) {
    color_[vertex] = 1;
    for (size_t to : adj_[vertex]) {
      if (color_[to] == 0) {
        Dfs1(to);
      }
    }
    color_[vertex] = 2;
    order_.push_back(vertex);
  }

  void Dfs2(size_t vertex, size_t comp_id) {
    used_[vertex] = true;
    comp_[vertex] = comp_id;
    for (size_t to : rev_adj_[vertex]) {
      if (!used_[to]) {
        Dfs2(to, comp_id);
      }
    }
  }

  size_t n_;
  vector<vector<size_t>> adj_;
  vector<vector<size_t>> rev_adj_;
  vector<int> color_;
  vector<bool> used_;
  vector<size_t> order_;
  vector<size_t> comp_;
};

int main() {
  size_t n;
  size_t m;
  cin >> n >> m;

  Graph graph(n);

  for (size_t i = 0; i < m; ++i) {
    size_t from;
    size_t to;
    cin >> from >> to;
    graph.AddEdge(from, to);
  }

  size_t comp_cnt = graph.BuildScc();
  const vector<size_t>& comp = graph.GetComp();

  cout << comp_cnt << '\n';
  for (size_t vertex = 1; vertex <= n; ++vertex) {
    cout << comp[vertex] << ' ';
  }
}