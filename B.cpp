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

void InsertSort(vector<int>& array) {
  for (size_t i = 1; i < array.size(); ++i) {
    size_t pos = i;
    while (pos > 0 && array[pos] < array[pos - 1]) {
      swap(array[pos], array[pos - 1]);
      --pos;
    }
  }
}

int ChoosePivot(vector<int>& array) {
  size_t size = array.size();

  if (size <= 5) {
    InsertSort(array);
    return array[size / 2];
  }

  vector<int> medians;
  medians.reserve(size / 5 + 1);

  for (size_t start_index = 0; start_index < size; start_index += 5) {
    size_t end_index = min(start_index + 5, size);

    vector<int> temp(array.begin() + start_index,
                     array.begin() + end_index);

    InsertSort(temp);
    medians.push_back(temp[temp.size() / 2]);
  }

  return ChoosePivot(medians);
}

int QuickSelect(vector<int>& array, size_t left, size_t right, size_t target_index) {

  if ((right - left) <= 5) {
    vector<int> temp(array.begin() + left, array.begin() + right);
    InsertSort(temp);
    return temp[target_index];
  }

  vector<int> temp(array.begin() + left, array.begin() + right);
  int pivot = ChoosePivot(temp);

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
    return QuickSelect(array, more, right,
                       target_index - (more - left));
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
  int result = QuickSelect(array,
                   static_cast<size_t>(kth_element));

  cout << result << '\n';
  return 0;
}