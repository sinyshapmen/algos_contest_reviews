#include <cstdint>
#include <iostream>
#include <vector>
using namespace std;

void MainSort(vector<uint64_t>& array) {
  const int bytesCount = 8;
  const int bitsCount = 256;
  const auto mask = 0xFF;
  vector<uint64_t> temp(array.size());

  for (int byteIndex = 0; byteIndex < bytesCount; byteIndex++) {
    int count[bitsCount] = {0};

    for (uint64_t value : array) {
      count[(value >> (byteIndex * bytesCount)) & mask]++;
    }

    for (int countIndex = 1; countIndex < bitsCount; countIndex++) {
      count[countIndex] += count[countIndex - 1];
    }

    for (int arrayIndex = array.size() - 1; arrayIndex >= 0; arrayIndex--) {
      uint8_t key = (array[arrayIndex] >> (byteIndex * bytesCount)) & mask;
      temp[--count[key]] = array[arrayIndex];
    }

    array.swap(temp);
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int size;
  cin >> size;
  vector<uint64_t> array(size);

  for (int index = 0; index < size; index++) {
    cin >> array[index];
  }

  MainSort(array);

  for (uint64_t value : array) {
    cout << value << " ";
  }

  return 0;
}