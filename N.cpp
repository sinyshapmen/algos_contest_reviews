#include <iostream>
#include <map>
#include <set>

using std::cin;
using std::cout;
using std::ios;
using std::map;
using std::pair;
using std::set;

struct Interval {
  int l, r;
};

struct CmpLen {
  bool operator()(const Interval& a, const Interval& b) const {
    int len_a = a.r - a.l + 1;
    int len_b = b.r - b.l + 1;
    if (len_a != len_b) {
      return len_a > len_b;
    }
    return a.l < b.l;
  }
};

struct CmpPos {
  bool operator()(const Interval& a, const Interval& b) const {
    return a.l < b.l;
  }
};

int Allocate(set<Interval, CmpLen>& by_len, set<Interval, CmpPos>& by_pos,
             int query_id, int block_size,
             map<int, pair<int, int>>& allocated) {
  if (by_len.empty()) {
    return -1;
  }

  Interval best = *by_len.begin();
  int len = best.r - best.l + 1;

  if (len < block_size) {
    return -1;
  }

  by_len.erase(best);
  by_pos.erase(best);

  if (len > block_size) {
    Interval rest = {best.l + block_size, best.r};
    by_len.insert(rest);
    by_pos.insert(rest);
  }

  allocated[query_id] = {best.l, block_size};
  return best.l;
}

void Deallocate(set<Interval, CmpLen>& by_len, set<Interval, CmpPos>& by_pos,
                int query, map<int, pair<int, int>>& allocated) {
  if (!allocated.contains(query)) {
    return;
  }

  int start = allocated[query].first;
  int len = allocated[query].second;
  int r = start + len - 1;

  allocated.erase(query);

  Interval cur = {start, r};
  auto it = by_pos.lower_bound(cur);

  if (it != by_pos.begin()) {
    auto left = prev(it);
    if (left->r + 1 == cur.l) {
      cur.l = left->l;
      by_len.erase(*left);
      by_pos.erase(left);
    }
  }

  if (it != by_pos.end()) {
    if (cur.r + 1 == it->l) {
      cur.r = it->r;
      by_len.erase(*it);
      by_pos.erase(it);
    }
  }

  by_len.insert(cur);
  by_pos.insert(cur);
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  int q;
  cin >> n >> q;

  set<Interval, CmpLen> by_len;
  set<Interval, CmpPos> by_pos;
  map<int, pair<int, int>> allocated;

  by_len.insert({1, n});
  by_pos.insert({1, n});

  for (int i = 1; i <= q; i++) {
    int k;
    cin >> k;

    if (k > 0) {
      int res = Allocate(by_len, by_pos, i, k, allocated);
      cout << res << "\n";
    } else {
      Deallocate(by_len, by_pos, -k, allocated);
    }
  }

  return 0;
}