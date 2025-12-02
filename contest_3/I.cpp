#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::ios;
using std::lower_bound;
using std::merge;
using std::string;
using std::unique;
using std::upper_bound;
using std::vector;

vector<vector<int>> tree;
vector<std::pair<int, int>> seg;

void BuildTree(const vector<int>& mas, int cur, int left, int right) {
  seg[cur] = {left, right};
  if (left == right) {
    tree[cur] = {mas[left]};
    return;
  }
  int mid = (left + right) / 2;
  BuildTree(mas, 2 * cur + 1, left, mid);
  BuildTree(mas, 2 * cur + 2, mid + 1, right);

  tree[cur].resize(tree[2 * cur + 1].size() + tree[2 * cur + 2].size());
  merge(tree[2 * cur + 1].begin(), tree[2 * cur + 1].end(),
        tree[2 * cur + 2].begin(), tree[2 * cur + 2].end(), tree[cur].begin());
}

int FindAmount(int left_rg, int right_rg, int x, int y, int cur) {
  int left = seg[cur].first;
  int right = seg[cur].second;

  if (right < left_rg || left > right_rg) {
    return 0;
  }
  if (left_rg <= left && right <= right_rg) {
    return upper_bound(tree[cur].begin(), tree[cur].end(), y) -
           lower_bound(tree[cur].begin(), tree[cur].end(), x);
  }
  return FindAmount(left_rg, right_rg, x, y, cur * 2 + 1) +
         FindAmount(left_rg, right_rg, x, y, cur * 2 + 2);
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

  tree.assign(4 * size, {});
  seg.assign(4 * size, {0, 0});

  BuildTree(mas, 0, 0, size - 1);

  for (int _ = 0; _ < queries; _++) {
    int left_rg;
    int right_rg;
    int x;
    int y;
    cin >> left_rg >> right_rg >> x >> y;
    left_rg--;
    right_rg--;
    cout << FindAmount(left_rg, right_rg, x, y, 0) << '\n';
  }
}