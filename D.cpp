#include <cstdint>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::ios;
using std::size_t;
using std::vector;

void MainSort(vector<uint64_t>& array) {
  const int bytesCount = 8;
  const int bitsCount = 256;
  const uint64_t mask = 0xFF;

  vector<uint64_t> temp(array.size());

  for (int byteIndex = 0; byteIndex < bytesCount; ++byteIndex) {

    int count[bitsCount] = {0};

    const uint64_t shift = static_cast<uint64_t>(byteIndex) * bytesCount;

    for (uint64_t value : array) {
      const uint64_t index = (value >> shift) & mask;
      ++count[index];
    }

    for (int i = 1; i < bitsCount; ++i) {
      count[i] += count[i - 1];
    }

    for (int arrayIndex = static_cast<int>(array.size()) - 1; arrayIndex >= 0; --arrayIndex) {
      const uint64_t index = (array[arrayIndex] >> shift) & mask;
      temp[--count[index]] = array[arrayIndex];
    }

    array.swap(temp);
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  size_t size;
  cin >> size;

  vector<uint64_t> array(size);
  for (size_t i = 0; i < size; ++i) {
    cin >> array[i];
  }

  MainSort(array);

  for (uint64_t value : array) {
    cout << value << " ";
  }

  return 0;
}