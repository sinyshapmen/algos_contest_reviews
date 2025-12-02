#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::ios;
using std::lower_bound;
using std::pair;
using std::string;
using std::vector;

struct Event {
  int x;
  int type;
  int y1;
  int y2;
};

struct SegTree {
  int m;
  vector<long long> ys;
  vector<int> cover;
  vector<long long> len;

  static SegTree Build(const vector<Event>& events) {
    SegTree st;

    vector<long long> arr;
    arr.reserve(events.size() * 2);

    for (const Event& e : events) {
      arr.push_back(static_cast<long long>(e.y1));
      arr.push_back(static_cast<long long>(e.y2));
    }

    std::sort(arr.begin(), arr.end());

    vector<long long> uniq;
    uniq.reserve(arr.size());

    for (int i = 0; i < (int)arr.size(); i++) {
      if (i == 0 || arr[i] != arr[i - 1]) {
        uniq.push_back(arr[i]);
      }
    }

    st.ys = uniq;
    st.m = static_cast<int>(st.ys.size()) - 1;

    int size = 4 * st.m + 5;

    st.cover = vector<int>(size, 0);
    st.len = vector<long long>(size, 0LL);

    return st;
  }

  void PushUp(int node, int left, int right) {
    if (cover[node] > 0) {
      long long full = ys[right + 1] - ys[left];
      len[node] = full;
      return;
    }

    if (left == right) {
      len[node] = 0LL;
      return;
    }

    long long v = len[node * 2] + len[node * 2 + 1];
    len[node] = v;
  }

  void Update(int node, int left, int right, int ql, int qr, int val) {
    if (qr < left || right < ql) {
      return;
    }

    if (ql <= left && right <= qr) {
      cover[node] += val;
      PushUp(node, left, right);
      return;
    }

    int mid = (left + right) / 2;

    Update(node * 2, left, mid, ql, qr, val);
    Update(node * 2 + 1, mid + 1, right, ql, qr, val);

    PushUp(node, left, right);
  }
};

long long ComputeArea(const vector<Event>& events, SegTree& st) {
  vector<Event> ev = events;

  std::sort(ev.begin(), ev.end(),
            [](const Event& a, const Event& b) { return a.x < b.x; });

  long long area = 0LL;

  long long prev_x = static_cast<long long>(ev[0].x);

  for (int i = 0; i < (int)ev.size(); i++) {
    long long cur_x = static_cast<long long>(ev[i].x);
    long long dx = cur_x - prev_x;

    long long covered_y = st.len[1];
    area += covered_y * dx;

    int y1 = ev[i].y1;
    int y2 = ev[i].y2;

    if (y1 < y2) {
      int l = static_cast<int>(lower_bound(st.ys.begin(), st.ys.end(), y1) -
                               st.ys.begin());
      int r = static_cast<int>(lower_bound(st.ys.begin(), st.ys.end(), y2) -
                               st.ys.begin());
      st.Update(1, 0, st.m - 1, l, r - 1, ev[i].type);
    }

    prev_x = cur_x;
  }

  return area;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  vector<Event> events;
  events.reserve(n * 2);

  for (int i = 0; i < n; i++) {
    int x1;
    int y1;
    int x2;
    int y2;

    cin >> x1 >> y1 >> x2 >> y2;

    Event e1 = {x1, +1, y1, y2};
    Event e2 = {x2, -1, y1, y2};
    events.push_back(e1);
    events.push_back(e2);
  }

  SegTree st = SegTree::Build(events);

  long long result = ComputeArea(events, st);

  cout << result;
  return 0;
}