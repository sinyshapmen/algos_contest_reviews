#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::vector;

long long Solve(size_t n) {
  long long total_ans = 0;
  for (size_t lo = 1; lo <= n; ++lo) {
    size_t hi = 2 * lo - 1;
    size_t target = n - lo;
    
    vector<long long> dp(target + 1, 0);
    dp[0] = 1;

    for (size_t x = lo + 1; x <= hi && x <= target + lo; ++x) {
      for (size_t s = target; s >= x; --s) {
        dp[s] += dp[s - x];
      }
    }

    total_ans += dp[target];
  }
  return total_ans;
}

int main() {
  size_t n;
  cin >> n;

  cout << Solve(n);
}