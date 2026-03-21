#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using std::cin;
using std::cout;
using std::min;
using std::string;
using std::vector;

const int cInf = 1e9;

int main() {
  string fir;
  string sec;
  int k;
  cin >> fir >> sec >> k;

  int n = static_cast<int>(fir.size());
  int m = static_cast<int>(sec.size());
  vector<vector<vector<int>>> dp(
      n + 1, vector<vector<int>>(m + 1, vector<int>(k + 1, cInf)));

  dp[0][0][0] = 0;

  for (int i = 0; i <= n; ++i) {
    for (int j = 0; j <= m; ++j) {
      for (int d = 0; d <= k; ++d) {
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
  for (int d = 0; d <= k; ++d) {
    ans = min(ans, dp[n][m][d]);
  }

  if (ans == cInf) {
    cout << -1;
  } else {
    cout << ans;
  }
}