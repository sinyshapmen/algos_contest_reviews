#include <cmath>
#include <cstdint>
#include <deque>
#include <iostream>
#include <string>

using std::abs;
using std::cin;
using std::cout;
using std::deque;
using std::getline;
using std::ios;
using std::stoi;
using std::string;

void Balance(deque<int>& left, deque<int>& right) {
  while (left.size() < right.size()) {
    left.push_back(right.front());
    right.pop_front();
  }
  while (left.size() > right.size() + 1) {
    right.push_front(left.back());
    left.pop_back();
  }
}

void AddEnd(deque<int>& left, deque<int>& right, int add) {
  right.push_back(add);
  Balance(left, right);
}

void AddMiddle(deque<int>& left, deque<int>& right, int add) {
  right.push_front(add);
  Balance(left, right);
}

int DeleteFirst(deque<int>& left, deque<int>& right) {
  if (left.empty()) {
    left.push_back(right.front());
    right.pop_front();
  }

  int out = left.front();
  left.pop_front();
  Balance(left, right);

  return out;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  uint64_t requests;
  cin >> requests;
  cin.ignore();

  deque<int> left;
  deque<int> right;

  for (uint64_t i = 0; i < requests; ++i) {
    string request;
    getline(cin, request);

    if (request == "-") {
      if (left.empty() && !right.empty()) {
        left.push_back(right.front());
        right.pop_front();
      }
      int res = DeleteFirst(left, right);
      cout << res << '\n';
    } else {
      char operation = request[0];
      int add = stoi(request.substr(2));
      if (operation == '+') {
        AddEnd(left, right, add);
      } else {
        AddMiddle(left, right, add);
      }
    }
  }
  return 0;
}