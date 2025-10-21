#include <iostream>
#include <vector>
using namespace std;

const int cMod = 10000000 + 4321;
const int cCoef1 = 123;
const int cCoef2 = 45;

vector<int> GenMas(int arraySize, int firstValue, int secondValue) {
  vector<int> array(arraySize);
  array[0] = firstValue;
  if (arraySize > 1) {
    array[1] = secondValue;
  }
  for (int index = 2; index < arraySize; index++) {
    array[index] = (array[index - 1] * cCoef1 + array[index - 2] * cCoef2) % cMod;
  }
  return array;
}

void InsertSort(vector<int>& array) {
  for (size_t currentIndex = 1; currentIndex < array.size(); currentIndex++) {
    size_t position = currentIndex;
    while (position > 0 && array[position] < array[position - 1]) {
      swap(array[position], array[position - 1]);
      position--;
    }
  }
}

int ChoosePivot(vector<int>& array) {
  int size = array.size();
  if (size <= 5) {
    InsertSort(array);
    return array[size / 2];
  }

  vector<int> medians;
  for (int startIndex = 0; startIndex < size; startIndex += 5) {
    int endIndex = min(startIndex + 5, size);
    vector<int> temp(array.begin() + startIndex, array.begin() + endIndex);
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
  size_t currentIndex = 0;
  size_t greaterCount = array.size();

  while (currentIndex < greaterCount) {
    if (array[currentIndex] < pivot) {
      swap(array[currentIndex], array[lessCount]);
      lessCount++;
      currentIndex++;
    }
    else if (array[currentIndex] > pivot) {
      greaterCount--;
      swap(array[currentIndex], array[greaterCount]);
    }
    else {
      currentIndex++;
    }
  }

  if (targetIndex < lessCount) {
    vector<int> leftPart(array.begin(), array.begin() + lessCount);
    return QuickSelect(leftPart, targetIndex + 1);
  }
  if (targetIndex >= greaterCount) {
    vector<int> rightPart(array.begin() + greaterCount, array.end());
    return QuickSelect(rightPart, targetIndex + 1 - greaterCount);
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
  int result = QuickSelect(array, kthElement);
  cout << result << "\n";
  return 0;
}