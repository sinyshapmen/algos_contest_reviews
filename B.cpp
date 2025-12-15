#include <iostream>
#include <vector>
#include <algorithm>

using std::cin;
using std::cout;
using std::ios;
using std::swap;
using std::vector;
using std::size_t;
using std::min;

const int cKMod = 10004321;
const int cKCoef1 = 123;
const int cKCoef2 = 45;

vector<int> GenMas(int array_size, int first_value, int second_value) {
  vector<int> array(array_size);
  array[0] = first_value;

  if (array_size > 1) {
    array[1] = second_value;
  }

  for (int index = 2; index < array_size; ++index) {
    array[index] =
        (array[index - 1] * cKCoef1 + array[index - 2] * cKCoef2) % cKMod;
  }
  return array;
}

void InsertSort(vector<int>& array, size_t left, size_t right) {
  for (size_t cur = left + 1; cur < right; ++cur) {
    size_t pos = cur;
    while (pos > left && array[pos] < array[pos - 1]) {
      swap(array[pos], array[pos - 1]);
      --pos;
    }
  }
}

int ChoosePivot(vector<int>& array, size_t left, size_t right) {
  size_t size = right - left;

  if (size <= 5) {
    InsertSort(array, left, right);
    return array[left + size / 2];
  }

  vector<int> medians;
  medians.reserve((size + 4) / 5);

  for (size_t cur = left; cur < right; cur += 5) {
    size_t block_right = min(cur + 5, right);

    InsertSort(array, cur, block_right);
    medians.push_back(array[cur + (block_right - cur) / 2]);
  }

  return ChoosePivot(medians, 0, medians.size());
}

int QuickSelect(vector<int>& array, size_t left, size_t right, size_t target_index) {

  if ((right - left) <= 5) {
    InsertSort(array, left, right);
    return array[left + target_index];
  }

  int pivot = ChoosePivot(array, left, right);

  size_t less = left;
  size_t cur = left;
  size_t more = right;

  while (cur < more) {
    if (array[cur] < pivot) {
      swap(array[cur], array[less]);
      ++less;
      ++cur;
    } else if (array[cur] > pivot) {
      --more;
      swap(array[cur], array[more]);
    } else {
      ++cur;
    }
  }

  if (target_index < less - left) {
    return QuickSelect(array, left, less, target_index);
  }

  if (target_index >= more - left) {
    return QuickSelect(array, more, right, target_index - (more - left));
  }

  return pivot;
}

int QuickSelect(vector<int>& array, size_t kth_smallest) {
  return QuickSelect(array, 0, array.size(), kth_smallest - 1);
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int array_size;
  int kth_element;
  int first_value;
  int second_value;

  cin >> array_size >> kth_element >> first_value >> second_value;

  vector<int> array = GenMas(array_size, first_value, second_value);
  int result = QuickSelect(array, static_cast<size_t>(kth_element));

  cout << result << '\n';
}