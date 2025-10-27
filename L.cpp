#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::ios;
using std::pair;
using std::swap;
using std::vector;

const int cKInsertCommand = 0;
const int cKDelMinCommand = 1;
const int cKShowMinCommand = 2;
const int cKDelMaxCommand = 3;
const int cKShowMaxCommand = 4;
const int cKSizeCommand = 5;
const int cKClearCommand = 6;

void Swap(vector<pair<long long, int>>& heap,
          vector<pair<long long, int>>& other_heap, int c_one, int c_two) {
  if (c_one == c_two) {
    return;
  }
  swap(other_heap[heap[c_one].second].second,
       other_heap[heap[c_two].second].second);
  swap(heap[c_one], heap[c_two]);
}

void SiftUp(vector<pair<long long, int>>& heap,
            vector<pair<long long, int>>& other_heap, int index, bool minim) {
  while (index > 0) {
    int parent = (index - 1) / 2;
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
              vector<pair<long long, int>>& other_heap, int index, bool minim) {
  int size = static_cast<int>(heap.size());
  while (2 * index + 1 < size) {
    int left = 2 * index + 1;
    int right = left + 1;
    int best = index;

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
            vector<pair<long long, int>>& max_heap, long long add) {
  int size = static_cast<int>(min_heap.size());
  min_heap.push_back({add, size});
  max_heap.push_back({add, size});
  SiftUp(min_heap, max_heap, size, true);
  SiftUp(max_heap, min_heap, size, false);
  cout << "ok\n";
}

void DelMin(vector<pair<long long, int>>& min_heap,
            vector<pair<long long, int>>& max_heap) {
  if (min_heap.empty()) {
    cout << "error\n";
    return;
  }

  long long res = min_heap[0].first;
  int idx_in_max = min_heap[0].second;

  int size = static_cast<int>(min_heap.size());
  Swap(min_heap, max_heap, 0, size - 1);
  min_heap.pop_back();

  if (!min_heap.empty()) {
    SiftDown(min_heap, max_heap, 0, true);
  }

  int last = static_cast<int>(max_heap.size()) - 1;
  Swap(max_heap, min_heap, idx_in_max, last);
  max_heap.pop_back();

  if (idx_in_max < static_cast<int>(max_heap.size())) {
    SiftUp(max_heap, min_heap, idx_in_max, false);
    SiftDown(max_heap, min_heap, idx_in_max, false);
  }

  cout << res << '\n';
}

void DelMax(vector<pair<long long, int>>& max_heap,
            vector<pair<long long, int>>& min_heap) {
  if (max_heap.empty()) {
    cout << "error\n";
    return;
  }

  long long res = max_heap[0].first;
  int idx_in_min = max_heap[0].second;

  int size = static_cast<int>(max_heap.size());
  Swap(max_heap, min_heap, 0, size - 1);
  max_heap.pop_back();

  if (!max_heap.empty()) {
    SiftDown(max_heap, min_heap, 0, false);
  }

  int last = static_cast<int>(min_heap.size()) - 1;
  Swap(min_heap, max_heap, idx_in_min, last);
  min_heap.pop_back();

  if (idx_in_min < static_cast<int>(min_heap.size())) {
    SiftUp(min_heap, max_heap, idx_in_min, true);
    SiftDown(min_heap, max_heap, idx_in_min, true);
  }

  cout << res << '\n';
}

void ShowMin(const vector<pair<long long, int>>& min_heap) {
  if (min_heap.empty()) {
    cout << "error\n";
  } else {
    cout << min_heap[0].first << '\n';
  }
}

void ShowMax(const vector<pair<long long, int>>& max_heap) {
  if (max_heap.empty()) {
    cout << "error\n";
  } else {
    cout << max_heap[0].first << '\n';
  }
}

void Size(const vector<pair<long long, int>>& min_heap) {
  cout << min_heap.size() << '\n';
}

void Clear(vector<pair<long long, int>>& min_heap,
           vector<pair<long long, int>>& max_heap) {
  min_heap.clear();
  max_heap.clear();
  cout << "ok\n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int q;
  cin >> q;

  vector<pair<long long, int>> min_heap;
  vector<pair<long long, int>> max_heap;

  for (int i = 0; i < q; ++i) {
    int cmd;
    cin >> cmd;

    if (cmd == cKInsertCommand) {
      long long x;
      cin >> x;
      Insert(min_heap, max_heap, x);
    } else if (cmd == cKDelMinCommand) {
      DelMin(min_heap, max_heap);
    } else if (cmd == cKShowMinCommand) {
      ShowMin(min_heap);
    } else if (cmd == cKDelMaxCommand) {
      DelMax(max_heap, min_heap);
    } else if (cmd == cKShowMaxCommand) {
      ShowMax(max_heap);
    } else if (cmd == cKSizeCommand) {
      Size(min_heap);
    } else if (cmd == cKClearCommand) {
      Clear(min_heap, max_heap);
    }
  }

  return 0;
}