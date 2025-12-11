#include <iostream>
#include <vector>
#include <optional>

using std::cin;
using std::cout;
using std::ios;
using std::optional;
using std::nullopt;
using std::pair;
using std::swap;
using std::vector;

enum class Command {
  INSERT,
  DEL_MIN,
  SHOW_MIN,
  DEL_MAX,
  SHOW_MAX,
  SIZE,
  CLEAR,
  UNKNOWN
};

Command GetCommand(int code) {
  if (code == 0) {
    return Command::INSERT;
  }
  if (code == 1) {
    return Command::DEL_MIN;
  }
  if (code == 2) {
    return Command::SHOW_MIN;
  }
  if (code == 3) {
    return Command::DEL_MAX;
  }
  if (code == 4) {
    return Command::SHOW_MAX;
  }
  if (code == 5) {
    return Command::SIZE;
  }
  if (code == 6) {
    return Command::CLEAR;
  }
  return Command::UNKNOWN;
}

void Swap(vector<pair<long long, int>>& heap,
          vector<pair<long long, int>>& other_heap,
          uint64_t c_one, uint64_t c_two) {
  if (c_one == c_two) {
    return;
  }
  swap(other_heap[heap[c_one].second].second,
       other_heap[heap[c_two].second].second);
  swap(heap[c_one], heap[c_two]);
}

void SiftUp(vector<pair<long long, int>>& heap,
            vector<pair<long long, int>>& other_heap,
            uint64_t index, bool minim) {
  while (index > 0) {
    uint64_t parent = (index - 1) / 2;
    bool to_swap = minim ? (heap[index].first < heap[parent].first)
                         : (heap[index].first > heap[parent].first);
    if (!to_swap) {
      break;
    }
    Swap(heap, other_heap, index, parent);
    index = parent;
  }
}

void SiftDown(vector<pair<long long, int>>& heap,
              vector<pair<long long, int>>& other_heap,
              uint64_t index, bool minim) {
  uint64_t size = heap.size();
  while (2 * index + 1 < size) {
    uint64_t left = 2 * index + 1;
    uint64_t right = left + 1;
    uint64_t best = index;

    if (left < size) {
      bool better_left = minim ? (heap[left].first < heap[best].first)
                               : (heap[left].first > heap[best].first);
      if (better_left) {
        best = left;
      }
    }

    if (right < size) {
      bool better_right = minim ? (heap[right].first < heap[best].first)
                                : (heap[right].first > heap[best].first);
      if (better_right) {
        best = right;
      }
    }

    if (best == index) {
      break;
    }

    Swap(heap, other_heap, index, best);
    index = best;
  }
}

void Insert(vector<pair<long long, int>>& min_heap,
            vector<pair<long long, int>>& max_heap,
            long long add) {
  uint64_t size = min_heap.size();
  min_heap.push_back({add, size});
  max_heap.push_back({add, size});
  SiftUp(min_heap, max_heap, size, true);
  SiftUp(max_heap, min_heap, size, false);
}

optional<long long> DelMin(vector<pair<long long, int>>& min_heap,
                           vector<pair<long long, int>>& max_heap) {
  if (min_heap.empty()) {
    return nullopt;
  }

  long long res = min_heap[0].first;
  int idx_in_max = min_heap[0].second;

  uint64_t size = min_heap.size();
  Swap(min_heap, max_heap, 0, size - 1);
  min_heap.pop_back();

  if (!min_heap.empty()) {
    SiftDown(min_heap, max_heap, 0, true);
  }

  uint64_t last = max_heap.size() - 1;
  Swap(max_heap, min_heap, idx_in_max, last);
  max_heap.pop_back();

  if (idx_in_max < static_cast<int>(max_heap.size())) {
    SiftUp(max_heap, min_heap, idx_in_max, false);
    SiftDown(max_heap, min_heap, idx_in_max, false);
  }

  return res;
}

optional<long long> DelMax(vector<pair<long long, int>>& max_heap,
                           vector<pair<long long, int>>& min_heap) {
  if (max_heap.empty()) {
    return nullopt;
  }

  long long res = max_heap[0].first;
  int idx_in_min = max_heap[0].second;

  uint64_t size = max_heap.size();
  Swap(max_heap, min_heap, 0, size - 1);
  max_heap.pop_back();

  if (!max_heap.empty()) {
    SiftDown(max_heap, min_heap, 0, false);
  }

  uint64_t last = min_heap.size() - 1;
  Swap(min_heap, max_heap, idx_in_min, last);
  min_heap.pop_back();

  if (idx_in_min < static_cast<int>(min_heap.size())) {
    SiftUp(min_heap, max_heap, idx_in_min, true);
    SiftDown(min_heap, max_heap, idx_in_min, true);
  }

  return res;
}

optional<long long> ShowMin(const vector<pair<long long, int>>& min_heap) {
  if (min_heap.empty()) {
    return nullopt;
  }
  return min_heap[0].first;
}

optional<long long> ShowMax(const vector<pair<long long, int>>& max_heap) {
  if (max_heap.empty()) {
    return nullopt;
  }
  return max_heap[0].first;
}

uint64_t GetSize(const vector<pair<long long, int>>& min_heap) {
  return min_heap.size();
}

void Clear(vector<pair<long long, int>>& min_heap,
           vector<pair<long long, int>>& max_heap) {
  min_heap.clear();
  max_heap.clear();
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  uint64_t q;
  cin >> q;

  vector<pair<long long,int>> min_heap;
  vector<pair<long long,int>> max_heap;

  for (uint64_t i = 0; i < q; ++i) {
    int code;
    cin >> code;

    Command cmd = GetCommand(code);

    switch (cmd) {

      case Command::INSERT: {
        long long x;
        cin >> x;
        Insert(min_heap, max_heap, x);
        cout << "ok\n";
        break;
      }

      case Command::DEL_MIN: {
        auto res = DelMin(min_heap, max_heap);
        if (!res) {
          cout << "error\n";
        } else {
          cout << *res << '\n';
        }
        break;
      }

      case Command::SHOW_MIN: {
        auto res = ShowMin(min_heap);
        if (!res) {
          cout << "error\n";
        } else {
          cout << *res << '\n';
        }
        break;
      }

      case Command::DEL_MAX: {
        auto res = DelMax(max_heap, min_heap);
        if (!res) {
          cout << "error\n";
        } else {
          cout << *res << '\n';
        }
        break;
      }

      case Command::SHOW_MAX: {
        auto res = ShowMax(max_heap);
        if (!res) {
          cout << "error\n";
        } else {
          cout << *res << '\n';
        }
        break;
      }

      case Command::SIZE: {
        cout << GetSize(min_heap) << '\n';
        break;
      }

      case Command::CLEAR: {
        Clear(min_heap, max_heap);
        cout << "ok\n";
        break;
      }

      default:
        break;
    }
  }
  return 0;
}
