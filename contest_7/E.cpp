#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::max;
using std::vector;

class Bag {
 public:
  Bag(const int& item, const int& size) : items_(item), size_(size) {
    table_.resize(items_ + 1, vector<int>(size_ + 1, 0));
  }

  void CreateDp(const vector<int>& prices, const vector<int>& weights) {
    for (int k = 1; k <= items_; ++k) {
      for (int s = 1; s <= size_; ++s) {
        if (s >= weights[k - 1]) {
          table_[k][s] = max(table_[k - 1][s],
                             table_[k - 1][s - weights[k - 1]] + prices[k - 1]);
        } else {
          table_[k][s] = table_[k - 1][s];
        }
      }
    }
  }

  vector<int> GetAns(int k, int s, const vector<int>& weights) {
    if (k == 0 || s == 0) {
      return {};
    }
    if (table_[k][s] == table_[k - 1][s]) {
      return GetAns(k - 1, s, weights);
    }
    vector<int> ans = GetAns(k - 1, s - weights[k - 1], weights);
    ans.push_back(k);
    return ans;
  }

 private:
  int items_;
  int size_;
  vector<vector<int>> table_;
};

int main() {
  int n;
  int m;
  cin >> n >> m;
  vector<int> weights(n);
  vector<int> prices(n);

  for (int i = 0; i < n; ++i) {
    cin >> weights[i];
  }
  for (int i = 0; i < n; ++i) {
    cin >> prices[i];
  }

  Bag dp(n, m);
  dp.CreateDp(prices, weights);
  vector<int> ans = dp.GetAns(n, m, weights);
  for (size_t i = 0; i < ans.size(); ++i) {
    cout << ans[i] << '\n';
  }
}