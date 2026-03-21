#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::vector;

int main() {
  int n;
  cin >> n;

  long long ans = 0;
  for (int lo = 1; lo <= n; ++lo) {
    int hi = 2 * lo - 1;
    if (n - lo < 0) {
      break;
    }
    int target = n - lo;
    vector<long long> dp(target + 1, 0);
    dp[0] = 1;

    for (int x = lo + 1; x <= hi && x <= target + lo; ++x) {
      for (int s = target; s >= x; --s) {
        dp[s] += dp[s - x];
      }
    }

    ans += dp[target];
  }

  cout << ans;
}