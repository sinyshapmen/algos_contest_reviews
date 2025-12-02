#include <climits>
#include <cmath>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::ios;
using std::vector;

struct Node {
  int val;
  int pos;
};

Node MergeMin(const Node& left, const Node& right) {
  if (left.val < right.val) {
    return left;
  }
  return right;
}

vector<vector<Node>> CreateSparse(const vector<int>& mas) {
  int length = static_cast<int>(mas.size());
  int c_log = static_cast<int>(floor(log2(length)) + 1);
  vector<vector<Node>> sparse(c_log, vector<Node>(length));

  for (int i = 0; i < length; ++i) {
    sparse[0][i] = {mas[i], i};
  }
  for (int row = 1; row < c_log; ++row) {
    int half = 1 << (row - 1);
    for (int i = 0; i + (1 << row) <= length; ++i) {
      sparse[row][i] = MergeMin(sparse[row - 1][i], sparse[row - 1][i + half]);
    }
  }
  return sparse;
}

Node RangeMin(int left, int right, const vector<vector<Node>>& sparse) {
  if (left > right) {
    return {INT_MAX, -1};
  }
  int length = right - left + 1;
  int depth = static_cast<int>(floor(log2(length)));
  Node one = sparse[depth][left];
  Node two = sparse[depth][right + 1 - (1 << depth)];
  return MergeMin(one, two);
}

int Query(int left, int right, const vector<vector<Node>>& sparse) {
  left--;
  right--;

  Node ovr_min = RangeMin(left, right, sparse);
  int p = ovr_min.pos;

  Node left_min = RangeMin(left, p - 1, sparse);
  Node right_min = RangeMin(p + 1, right, sparse);

  Node ans = MergeMin(left_min, right_min);
  return ans.val;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int size;
  int queries;
  cin >> size >> queries;

  vector<int> mas(size);
  for (int i = 0; i < size; i++) {
    cin >> mas[i];
  }

  vector<vector<Node>> sparse = CreateSparse(mas);

  for (int _ = 0; _ < queries; _++) {
    int left;
    int right;
    cin >> left >> right;

    cout << Query(left, right, sparse) << '\n';
  }
}