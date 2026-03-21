#include <algorithm>
#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::greater;
using std::lower_bound;
using std::max_element;
using std::reverse;
using std::vector;

vector<int> GetDp(const vector<int>& pts) {
  size_t sz = pts.size();
  vector<int> tail;
  vector<int> dp(sz);

  for (size_t i = 0; i < sz; ++i) {
    if (tail.empty()) {
      tail.push_back(pts[i]);
      dp[i] = 1;
    } else {
      auto pos = lower_bound(tail.begin(), tail.end(), pts[i], greater<int>());

      if (pos == tail.end()) {
        int idx = tail.size();
        tail.push_back(pts[i]);
        dp[i] = idx + 1;
      } else {
        *pos = pts[i];
        dp[i] = pos - tail.begin() + 1;
      }
    }
  }
  return dp;
}

vector<int> GetPts(const vector<int>& dp) {
  if (dp.size() == 1) {
    vector<int> res(1);
    res[0] = 1;
    return res;
  }
  vector<int> res;
  int cur_len = *max_element(dp.begin(), dp.end());
  for (size_t i = dp.size() - 1; i > 0; --i) {
    if (dp[i] == cur_len) {
      res.push_back(static_cast<int>(i) + 1);
      --cur_len;
    }
  }
  if (cur_len == 1) {
    res.push_back(1);
  }
  reverse(res.begin(), res.end());
  return res;
}

int main() {
  size_t sz;
  cin >> sz;
  vector<int> pts(sz);

  for (size_t i = 0; i < sz; ++i) {
    cin >> pts[i];
  }

  vector<int> dp = GetDp(pts);
  vector<int> out = GetPts(dp);

  int max_len = *max_element(dp.begin(), dp.end());
  cout << max_len << "\n";
  for (int x : out) {
    cout << x << " ";
  }
}