#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::ios;
using std::pair;
using std::vector;
using std::size_t;
using std::max;

void SortMerge(vector<pair<int, int>>& mas, int left_ind, int mid, int right_ind) {
  int mid1 = mid - left_ind + 1;
  int mid2 = right_ind - mid;

  vector<pair<int, int>> left(mid1);
  vector<pair<int, int>> right(mid2);

  for (int i = 0; i < mid1; ++i) {
    left[i] = mas[left_ind + i];
  }
  for (int i = 0; i < mid2; ++i) {
    right[i] = mas[mid + 1 + i];
  }

  size_t count_1 = 0;
  size_t count_2 = 0;
  size_t count_3 = left_ind;

  while (count_1 < static_cast<size_t>(mid1) &&
         count_2 < static_cast<size_t>(mid2)) {
    if (left[count_1] <= right[count_2]) {
      mas[count_3++] = left[count_1++];
    } else {
      mas[count_3++] = right[count_2++];
    }
  }

  while (count_1 < static_cast<size_t>(mid1)) {
    mas[count_3++] = left[count_1++];
  }

  while (count_2 < static_cast<size_t>(mid2)) {
    mas[count_3++] = right[count_2++];
  }
}

void MergeSort(vector<pair<int, int>>& mas, int left, int right) {
  if (left >= right) {
    return;
  }
  int mid = left + (right - left) / 2;
  MergeSort(mas, left, mid);
  MergeSort(mas, mid + 1, right);
  SortMerge(mas, left, mid, right);
}

vector<pair<int, int>> Intervals(vector<pair<int, int>>& mas) {
  vector<pair<int, int>> res;
  if (mas.empty()) {
    return res;
  }

  res.push_back(mas[0]);
  for (size_t i = 1; i < mas.size(); ++i) {
    pair<int, int>& last = res.back();
    if (last.second >= mas[i].first) {
      last.second = max(last.second, mas[i].second);
    } else {
      res.push_back(mas[i]);
    }
  }
  return res;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int size;
  cin >> size;

  vector<pair<int, int>> mas(size);

  for (int i = 0; i < size; ++i) {
    int left, right;
    cin >> left >> right;
    mas[i] = {left, right};
  }

  MergeSort(mas, 0, size - 1);
  vector<pair<int, int>> res = Intervals(mas);

  cout << res.size() << "\n";
  for (auto& out : res) {
    cout << out.first << " " << out.second << "\n";
  }
  return 0;
}