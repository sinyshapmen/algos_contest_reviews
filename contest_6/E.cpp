#include <iostream>
#include <vector>
#include <algorithm>

using std::cin;
using std::cout;
using std::max;
using std::vector;

class Bag {
 public:
  Bag(size_t item, size_t size) : items_(item), size_(size) {
    table_.resize(items_ + 1, vector<int>(size_ + 1, 0));
  }

  void CreateDp(const vector<int>& prices, const vector<int>& weights) {
    for (size_t k = 1; k <= items_; ++k) {
      for (size_t s = 1; s <= size_; ++s) {
        if (s >= static_cast<size_t>(weights[k - 1])) {
          table_[k][s] = max(table_[k - 1][s],
                             table_[k - 1][s - weights[k - 1]] + prices[k - 1]);
        } else {
          table_[k][s] = table_[k - 1][s];
        }
      }
    }
  }

  vector<size_t> GetAns(size_t k, size_t s, const vector<int>& weights) {
    if (k == 0 || s == 0) {
      return {};
    }
    if (table_[k][s] == table_[k - 1][s]) {
      return GetAns(k - 1, s, weights);
    }
    vector<size_t> ans = GetAns(k - 1, s - weights[k - 1], weights);
    ans.push_back(k);
    return ans;
  }

 private:
  size_t items_;
  size_t size_;
  vector<vector<int>> table_;
};

void Solve(size_t n, size_t m) {
  vector<int> weights(n);
  vector<int> prices(n);

  for (size_t i = 0; i < n; ++i) {
    cin >> weights[i];
  }
  for (size_t i = 0; i < n; ++i) {
    cin >> prices[i];
  }

  Bag dp(n, m);
  dp.CreateDp(prices, weights);
  vector<size_t> ans = dp.GetAns(n, m, weights);
  
  for (size_t i = 0; i < ans.size(); ++i) {
    cout << ans[i] << '\n';
  }
}

int main() {
  size_t n;
  size_t m;
  cin >> n >> m;
  
  Solve(n, m);
}