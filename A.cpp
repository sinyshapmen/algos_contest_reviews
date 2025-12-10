#include <cstdint>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::ios;
using std::pair;
using std::vector;
using std::max;

void MergeUp(vector<pair<int, int>>& mas, int left_ind, int mid, int right_ind) {
  int mid1 = mid - left_ind + 1;
  int mid2 = right_ind - mid;

  vector<pair<int, int>> left(mid1);
  vector<pair<int, int>> right(mid2);

  for (uint64_t i = 0; i < mid1; ++i) {
    left[i] = mas[left_ind + i];
  }
  for (uint64_t i = 0; i < mid2; ++i) {
    right[i] = mas[mid + 1 + i];
  }

  uint64_t count_1 = 0;
  uint64_t count_2 = 0;
  uint64_t count_3 = left_ind;

  while (count_1 < mid1 &&
         count_2 < mid2) {
    if (left[count_1] <= right[count_2]) {
      mas[count_3++] = left[count_1++];
    } else {
      mas[count_3++] = right[count_2++];
    }
  }

  while (count_1 < mid1) {
    mas[count_3++] = left[count_1++];
  }

  while (count_2 < mid2) {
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
  MergeUp(mas, left, mid, right);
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

  vector<pair<int, int>> intervs(size);

  for (uint64_t i = 0; i < size; ++i) {
    int left;
    int right;
    cin >> left >> right;
    intervs[i] = {left, right};
  }

  MergeSort(intervs, 0, size - 1);
  vector<pair<int, int>> res = Intervals(intervs);

  cout << res.size() << "\n";
  for (auto& out : res) {
    cout << out.first << " " << out.second << '\n';
  }
  return 0;
}