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
    auto pos = lower_bound(tail.begin(), tail.end(), pts[i], greater<int>());

    if (pos == tail.end()) {
      tail.push_back(pts[i]);
      dp[i] = static_cast<int>(tail.size());
    } else {
      *pos = pts[i];
      dp[i] = static_cast<int>(pos - tail.begin() + 1);
    }
  }
  return dp;
}

vector<size_t> GetIndices(const vector<int>& dp) {
  if (dp.empty()) {
    return {};
  }
  
  vector<size_t> res;
  int cur_len = *max_element(dp.begin(), dp.end());
  
  for (size_t i = dp.size(); i > 0; --i) {
    if (dp[i - 1] == cur_len) {
      res.push_back(i);
      --cur_len;
    }
    if (cur_len == 0) {
      break;
    }
  }
  
  reverse(res.begin(), res.end());
  return res;
}

void Solve(size_t sz) {

  vector<int> pts(sz);
  for (size_t i = 0; i < sz; ++i) {
    cin >> pts[i];
  }

  vector<int> dp = GetDp(pts);
  vector<size_t> out = GetIndices(dp);

  cout << out.size() << "\n";
  for (size_t i = 0; i < out.size(); ++i) {
    cout << out[i] << "";
  }
}

int main() {
  size_t sz;
  cin >> sz;

  Solve(sz);
}