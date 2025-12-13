#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::ios;
using std::lower_bound;
using std::merge;
using std::upper_bound;
using std::vector;

struct MergeSortTree {
 public:
  explicit MergeSortTree(const vector<int>& mas) {
    size_ = mas.size();
    tree.assign(4 * size_, {});
    seg.assign(4 * size_, {0, 0});
    BuildTree(mas, 0, 0, size_ - 1);
  }

  int Query(size_t left_rg, size_t right_rg, int x, int y) const {
    return FindAmount(left_rg, right_rg, x, y, 0);
  }

 private:
  size_t size_;
  vector<vector<int>> tree;
  vector<std::pair<size_t, size_t>> seg;

  void BuildTree(const vector<int>& mas, size_t cur, size_t left, size_t right) {
    seg[cur] = {left, right};
    if (left == right) {
      tree[cur] = {mas[left]};
      return;
    }

    size_t mid = (left + right) / 2;
    BuildTree(mas, cur * 2 + 1, left, mid);
    BuildTree(mas, cur * 2 + 2, mid + 1, right);

    tree[cur].resize(tree[cur * 2 + 1].size() +
                     tree[cur * 2 + 2].size());

    merge(tree[cur * 2 + 1].begin(), tree[cur * 2 + 1].end(),
          tree[cur * 2 + 2].begin(), tree[cur * 2 + 2].end(),
          tree[cur].begin());
  }

  int FindAmount(size_t left_rg, size_t right_rg, int x, int y,
                 size_t cur) const {
    size_t left = seg[cur].first;
    size_t right = seg[cur].second;

    if (right < left_rg || left > right_rg) {
      return 0;
    }

    if (left_rg <= left && right <= right_rg) {
      return static_cast<int>(
          upper_bound(tree[cur].begin(), tree[cur].end(), y) -
          lower_bound(tree[cur].begin(), tree[cur].end(), x));
    }

    return FindAmount(left_rg, right_rg, x, y, cur * 2 + 1) +
           FindAmount(left_rg, right_rg, x, y, cur * 2 + 2);
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  size_t size;
  size_t queries;
  cin >> size >> queries;

  vector<int> mas(size);
  for (size_t i = 0; i < size; ++i) {
    cin >> mas[i];
  }

  MergeSortTree mst(mas);

  for (size_t i = 0; i < queries; ++i) {
    size_t left_rg;
    size_t right_rg;
    int x;
    int y;

    cin >> left_rg >> right_rg >> x >> y;
    --left_rg;
    --right_rg;

    cout << mst.Query(left_rg, right_rg, x, y) << '\n';
  }
}