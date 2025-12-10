#include <iostream>
#include <string>
#include <vector>

using std::cin;
using std::cout;
using std::getline;
using std::ios;
using std::pair;
using std::string;
using std::swap;
using std::vector;

using Key = long long;

void SwapNodes(vector<pair<Key, int>>& heap, vector<int>& pos, uint64_t n1, uint64_t n2) {
  swap(pos[heap[n1].second], pos[heap[n2].second]);
  swap(heap[n1], heap[n2]);
}

void Insert(vector<pair<Key, int>>& bin_heap, Key add, int query_id,
            vector<int>& pos) {
  bin_heap.push_back({add, query_id});
  pos[query_id] = static_cast<int>(bin_heap.size()) - 1;

  uint64_t index = static_cast<uint64_t>(bin_heap.size()) - 1;
  while (index > 0) {
    uint64_t parent = (index - 1) / 2;
    if (bin_heap[parent].first <= bin_heap[index].first) {
      break;
    }
    SwapNodes(bin_heap, pos, parent, index);
    index = parent;
  }
}

Key GetMin(const vector<pair<Key, int>>& bin_heap) { return bin_heap[0].first; }

void DeleteMin(vector<pair<Key, int>>& bin_heap, vector<int>& pos) {
  uint64_t last = static_cast<uint64_t>(bin_heap.size()) - 1;
  SwapNodes(bin_heap, pos, 0, last);
  pos[bin_heap.back().second] = -1;
  bin_heap.pop_back();

  uint64_t index = 0;
  uint64_t size = static_cast<uint64_t>(bin_heap.size());
  while (2 * index + 1 < size) {
    uint64_t left = 2 * index + 1;
    uint64_t right = left + 1;
    uint64_t smallest = left;

    if (right < size && bin_heap[right].first < bin_heap[left].first) {
      smallest = right;
    }
    if (bin_heap[smallest].first >= bin_heap[index].first) {
      break;
    }
    SwapNodes(bin_heap, pos, index, smallest);
    index = smallest;
  }
}

void DecreaseKey(vector<pair<Key, int>>& bin_heap, vector<int>& pos,
                 int query_id, Key delta) {
  int index_int = pos[query_id];
  if (index_int == -1) {
    return;
  }

  uint64_t index = static_cast<uint64_t>(index_int);
  bin_heap[index].first -= delta;

  while (index > 0) {
    uint64_t parent = (index - 1) / 2;
    if (bin_heap[parent].first <= bin_heap[index].first) {
      break;
    }
    SwapNodes(bin_heap, pos, parent, index);
    index = parent;
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  uint64_t queries;
  cin >> queries;
  cin.ignore();

  vector<pair<Key, int>> bin_heap;
  vector<int> pos(queries + 1, -1);

  for (uint64_t query_id = 1; query_id <= queries; ++query_id) {
    string command;
    cin >> command;

    if (command == "insert") {
      Key x;
      cin >> x;
      Insert(bin_heap, x, static_cast<int>(query_id), pos);
    } else if (command == "getMin") {
      cout << GetMin(bin_heap) << "\n";
    } else if (command == "extractMin") {
      DeleteMin(bin_heap, pos);
    } else if (command == "decreaseKey") {
      uint64_t i;
      Key delta;
      cin >> i >> delta;
      DecreaseKey(bin_heap, pos, static_cast<int>(i), delta);
    }
  }

  return 0;
}