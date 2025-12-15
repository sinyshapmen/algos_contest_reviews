#include <climits>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

using std::cin;
using std::cout;
using std::ios;
using std::vector;
using std::numeric_limits;

struct SparseTable {
 private:
  struct Node {
    size_t val;
    size_t pos;
  };

  vector<vector<Node>> sparse_;

  static Node MergeMin(const Node& left, const Node& right) {
    if (left.val < right.val) {
      return left;
    }
    return right;
  }

  void Build(const vector<int>& data) {
    size_t length = data.size();
    size_t c_log = static_cast<size_t>(floor(log2(static_cast<long double>(length)))) + 1;

    sparse_.assign(c_log, vector<Node>(length));

    for (size_t cur = 0; cur < length; ++cur) {
      sparse_[0][cur] = {static_cast<size_t>(data[cur]), cur};
    }

    for (size_t row = 1; row < c_log; ++row) {
      size_t half = static_cast<size_t>(1) << (row - 1);
      for (size_t cur = 0; cur + (static_cast<size_t>(1) << row) <= length; ++cur) {
        sparse_[row][cur] = MergeMin(sparse_[row - 1][cur], sparse_[row - 1][cur + half]);
      }
    }
  }

  Node RangeMin(size_t left, size_t right) const {
    if (left > right) {
      return {numeric_limits<size_t>::max(), static_cast<size_t>(-1)};
    }

    size_t length = right - left + 1;
    size_t depth = static_cast<size_t>(floor(log2(static_cast<long double>(length))));

    Node one = sparse_[depth][left];
    Node two = sparse_[depth][right + 1 - (static_cast<size_t>(1) << depth)];
    return MergeMin(one, two);
  }

 public:
  explicit SparseTable(const vector<int>& data) {
    Build(data);
  }

  int Query(int left, int right) const {
    size_t left_index = static_cast<size_t>(left - 1);
    size_t right_index = static_cast<size_t>(right - 1);

    Node ovr_min = RangeMin(left_index, right_index);
    size_t pos = ovr_min.pos;

    Node left_min = RangeMin(left_index, pos - 1);
    Node right_min = RangeMin(pos + 1, right_index);

    Node ans = MergeMin(left_min, right_min);
    return static_cast<int>(ans.val);
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  size_t size;
  size_t queries;
  cin >> size >> queries;

  vector<int> data(size);
  for (size_t cur = 0; cur < size; ++cur) {
    cin >> data[cur];
  }

  SparseTable st(data);

  for (size_t cur = 0; cur < queries; ++cur) {
    int left;
    int right;
    cin >> left >> right;

    cout << st.Query(left, right) << '\n';
  }
}