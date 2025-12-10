#include <iostream>
#include <map>
#include <set>
#include <cstdint>

using std::cin;
using std::cout;
using std::ios;
using std::map;
using std::pair;
using std::set;

struct Interval {
  uint64_t left, rigth;
};

struct CmpLen {
  bool operator()(const Interval& a, const Interval& b) const {
    uint64_t len_a = a.rigth - a.left + 1;
    uint64_t len_b = b.rigth - b.left + 1;
    if (len_a != len_b) {
      return len_a > len_b;
    } else {
      return a.left < b.left;
    }
  }
};

struct CmpPos {
  bool operator()(const Interval& a, const Interval& b) const {
    return a.left < b.left;
  }
};

int Allocate(set<Interval, CmpLen>& by_len, set<Interval, CmpPos>& by_pos,
            int query_id, uint64_t block_size,
            map<int, pair<uint64_t, uint64_t>>& allocated) {
  if (by_len.empty()) {
    return -1;
  } else {
    Interval best = *by_len.begin();
    uint64_t len = best.rigth - best.left + 1;

    if (len < block_size) {
      return -1;
    } else {
      by_len.erase(best);
      by_pos.erase(best);

      if (len > block_size) {
        Interval rest = {best.left + block_size, best.rigth};
        by_len.insert(rest);
        by_pos.insert(rest);
      }

      allocated[query_id] = {best.left, block_size};
      return static_cast<int>(best.left);
    }
  }
}

void Deallocate(set<Interval, CmpLen>& by_len, set<Interval, CmpPos>& by_pos,
                int query, map<int, pair<uint64_t, uint64_t>>& allocated) {
  if (!allocated.contains(query)) {
    return;
  } else {
    uint64_t start = allocated[query].first;
    uint64_t len = allocated[query].second;
    uint64_t rigth = start + len - 1;

    allocated.erase(query);

    Interval cur = {start, rigth};
    auto it = by_pos.lower_bound(cur);

    if (it != by_pos.begin()) {
      auto left_it = prev(it);
      if (left_it->rigth + 1 == cur.left) {
        cur.left = left_it->left;
        by_len.erase(*left_it);
        by_pos.erase(left_it);
      }
    }

    if (it != by_pos.end()) {
      if (cur.rigth + 1 == it->left) {
        cur.rigth = it->rigth;
        by_len.erase(*it);
        by_pos.erase(it);
      }
    }

    by_len.insert(cur);
    by_pos.insert(cur);
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  uint64_t n;
  uint64_t q;
  cin >> n >> q;

  set<Interval, CmpLen> by_len;
  set<Interval, CmpPos> by_pos;
  map<int, pair<uint64_t, uint64_t>> allocated;

  by_len.insert({1, n});
  by_pos.insert({1, n});

  for (uint64_t i = 1; i <= q; ++i) {
    int k;
    cin >> k;

    if (k > 0) {
      int res = Allocate(by_len, by_pos, i, static_cast<uint64_t>(k), allocated);
      cout << res << "\n";
    } else {
      Deallocate(by_len, by_pos, -k, allocated);
    }
  }

  return 0;
}