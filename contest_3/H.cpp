#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::ios;
using std::lower_bound;
using std::vector;

struct Event {
  int x;
  int type;
  int y1;
  int y2;
};

struct SegTree {
 public:
  explicit SegTree(const vector<Event>& events) {
    vector<long long> arr;
    arr.reserve(events.size() * 2);

    for (const Event& e : events) {
      arr.push_back(static_cast<long long>(e.y1));
      arr.push_back(static_cast<long long>(e.y2));
    }

    std::sort(arr.begin(), arr.end());

    ys.reserve(arr.size());
    for (size_t i = 0; i < arr.size(); ++i) {
      if (i == 0 || arr[i] != arr[i - 1]) {
        ys.push_back(arr[i]);
      }
    }

    m = static_cast<int>(ys.size()) - 1;

    int size = 4 * m + 5;
    cover.assign(size, 0);
    len.assign(size, 0LL);
  }

  ~SegTree() = default;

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

  long long CoveredLength() const {
    return len[1];
  }

  const vector<long long>& Ys() const {
    return ys;
  }

  int SegmentsCount() const {
    return m;
  }

 private:
  int m;
  vector<long long> ys;
  vector<int> cover;
  vector<long long> len;

  void PushUp(int node, int left, int right) {
    if (cover[node] > 0) {
      len[node] = ys[right + 1] - ys[left];
      return;
    }

    if (left == right) {
      len[node] = 0LL;
      return;
    }

    len[node] = len[node * 2] + len[node * 2 + 1];
  }
};

long long ComputeArea(const vector<Event>& events, SegTree& st) {
  vector<Event> ev = events;

  std::sort(ev.begin(), ev.end(),
            [](const Event& a, const Event& b) { return a.x < b.x; });

  long long area = 0LL;
  long long prev_x = static_cast<long long>(ev[0].x);

  for (size_t i = 0; i < ev.size(); ++i) {
    long long cur_x = static_cast<long long>(ev[i].x);
    long long dx = cur_x - prev_x;

    area += st.CoveredLength() * dx;

    int y1 = ev[i].y1;
    int y2 = ev[i].y2;

    if (y1 < y2) {
      int l = static_cast<int>(
          lower_bound(st.Ys().begin(), st.Ys().end(), y1) - st.Ys().begin());
      int r = static_cast<int>(
          lower_bound(st.Ys().begin(), st.Ys().end(), y2) - st.Ys().begin());

      st.Update(1, 0, st.SegmentsCount() - 1, l, r - 1, ev[i].type);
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
  events.reserve(static_cast<size_t>(n) * 2);

  for (int i = 0; i < n; ++i) {
    int x1;
    int y1;
    int x2;
    int y2;

    cin >> x1 >> y1 >> x2 >> y2;

    events.push_back({x1, +1, y1, y2});
    events.push_back({x2, -1, y1, y2});
  }

  SegTree st(events);
  long long result = ComputeArea(events, st);

  cout << result;
  return 0;
}