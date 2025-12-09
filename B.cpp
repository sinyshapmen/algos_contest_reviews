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

const int cMod = 10004321;
const int cCoef1 = 123;
const int cCoef2 = 45;

vector<int> GenMas(int arraySize, int firstValue, int secondValue) {
  vector<int> array(arraySize);
  array[0] = firstValue;

  if (arraySize > 1) {
    array[1] = secondValue;
  }

  for (int index = 2; index < arraySize; ++index) {
    array[index] =
        (array[index - 1] * cCoef1 + array[index - 2] * cCoef2) % cMod;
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

  for (size_t startIndex = 0; startIndex < size; startIndex += 5) {
    size_t endIndex = min(startIndex + 5, size);

    vector<int> temp(array.begin() + startIndex,
                     array.begin() + endIndex);

    InsertSort(temp);
    medians.push_back(temp[temp.size() / 2]);
  }

  return ChoosePivot(medians);
}

int QuickSelect(vector<int>& array, size_t kthSmallest) {
  size_t targetIndex = kthSmallest - 1;

  if (array.size() <= 5) {
    InsertSort(array);
    return array[targetIndex];
  }

  int pivot = ChoosePivot(array);

  size_t lessCount = 0;
  size_t current = 0;
  size_t greaterCount = array.size();

  while (current < greaterCount) {
    if (array[current] < pivot) {
      swap(array[current], array[lessCount]);
      ++lessCount;
      ++current;
    } else if (array[current] > pivot) {
      --greaterCount;
      swap(array[current], array[greaterCount]);
    } else {
      ++current;
    }
  }

  if (targetIndex < lessCount) {
    vector<int> left(array.begin(), array.begin() + lessCount);
    return QuickSelect(left, targetIndex + 1);
  }

  if (targetIndex >= greaterCount) {
    vector<int> right(array.begin() + greaterCount, array.end());
    return QuickSelect(right, targetIndex + 1 - greaterCount);
  }

  return pivot;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int arraySize;
  int kthElement;
  int firstValue;
  int secondValue;

  cin >> arraySize >> kthElement >> firstValue >> secondValue;

  vector<int> array = GenMas(arraySize, firstValue, secondValue);
  int result = QuickSelect(array, static_cast<size_t>(kthElement));

  cout << result << "\n";
  return 0;
}