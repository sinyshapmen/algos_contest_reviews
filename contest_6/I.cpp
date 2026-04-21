#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <limits>

using std::cin;
using std::cout;
using std::min;
using std::string;
using std::vector;

const int cInf = std::numeric_limits<int>::max();

int Solve(const string& fir, const string& sec, size_t k) {
  size_t n = fir.size();
  size_t m = sec.size();
  vector<vector<vector<int>>> dp(
      n + 1, vector<vector<int>>(m + 1, vector<int>(k + 1, cInf)));

  dp[0][0][0] = 0;

  for (size_t i = 0; i <= n; ++i) {
    for (size_t j = 0; j <= m; ++j) {
      for (size_t d = 0; d <= k; ++d) {
        if (dp[i][j][d] == cInf) {
          continue;
        }
        int cur = dp[i][j][d];
        if (i < n && j < m) {
          int ham_cost = (fir[i] != sec[j]) ? 1 : 0;
          dp[i + 1][j + 1][d] = min(dp[i + 1][j + 1][d], cur + ham_cost);
          if (fir[i] != sec[j] && d + 1 <= k) {
            dp[i + 1][j + 1][d + 1] = min(dp[i + 1][j + 1][d + 1], cur);
          }
          if (fir[i] == sec[j] && d + 1 <= k) {
            dp[i + 1][j + 1][d + 1] = min(dp[i + 1][j + 1][d + 1], cur + 1);
          }
        }
        if (i < n && d + 1 <= k) {
          dp[i + 1][j][d + 1] = min(dp[i + 1][j][d + 1], cur);
        }
        if (j < m && d + 1 <= k) {
          dp[i][j + 1][d + 1] = min(dp[i][j + 1][d + 1], cur);
        }
      }
    }
  }

  int ans = cInf;
  for (size_t d = 0; d <= k; ++d) {
    ans = min(ans, dp[n][m][d]);
  }

  return ans;
}

int main() {
  string fir;
  string sec;
  size_t k;

  cin >> fir >> sec >> k;

  int res = Solve(fir, sec, k);

  if (res == cInf) {
    cout << -1;
  } else {
    cout << res;
  }
}