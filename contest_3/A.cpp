#include <climits>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::ios;
using std::vector;

struct SparseTable {
  struct Node {
    int val;
    int pos;
  };

  vector<vector<Node>> sparse_;

  static Node MergeMin(const Node& left, const Node& right) {
    if (left.val < right.val) {
      return left;
    }
    return right;
  }

  explicit SparseTable(const vector<int>& data) {
    Build(data);
  }

  void Build(const vector<int>& data) {
    int length = static_cast<int>(data.size());
    int c_log = static_cast<int>(floor(log2(length)) + 1);
    sparse_.assign(c_log, vector<Node>(length));

    for (int i = 0; i < length; ++i) {
      sparse_[0][i] = {data[i], i};
    }
    for (int row = 1; row < c_log; ++row) {
      int half = 1 << (row - 1);
      for (int i = 0; i + (1 << row) <= length; ++i) {
        sparse_[row][i] =
            MergeMin(sparse_[row - 1][i], sparse_[row - 1][i + half]);
      }
    }
  }

  Node RangeMin(int left, int right) const {
    if (left > right) {
      return {INT_MAX, -1};
    }
    int length = right - left + 1;
    int depth = static_cast<int>(floor(log2(length)));
    Node one = sparse_[depth][left];
    Node two = sparse_[depth][right + 1 - (1 << depth)];
    return MergeMin(one, two);
  }

  int Query(int left, int right) const {
    --left;
    --right;

    Node ovr_min = RangeMin(left, right);
    int p = ovr_min.pos;

    Node left_min = RangeMin(left, p - 1);
    Node right_min = RangeMin(p + 1, right);

    Node ans = MergeMin(left_min, right_min);
    return ans.val;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int size;
  int queries;
  cin >> size >> queries;

  vector<int> data(size);
  for (uint64_t i = 0; i < size; ++i) {
    cin >> data[i];
  }

  SparseTable st(data);

  for (uint64_t _ = 0; _ < queries; ++_) {
    int left;
    int right;
    cin >> left >> right;

    cout << st.Query(left, right) << '\n';
  }
}