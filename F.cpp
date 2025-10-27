#include <deque>
#include <iostream>
#include <string>

using std::cin;
using std::cout;
using std::deque;
using std::getline;
using std::ios;
using std::stoi;
using std::string;
using std::to_string;

string Enqueue(deque<int>& main, deque<int>& minims, int add) {
  main.push_back(add);
  while (!minims.empty() && minims.back() > add) {
    minims.pop_back();
  }
  minims.push_back(add);
  return "ok";
}

string Dequeue(deque<int>& main, deque<int>& minims) {
  if (main.empty()) {
    return "error";
  }
  int to_delete = main.front();
  main.pop_front();
  if (to_delete == minims.front()) {
    minims.pop_front();
  }
  return to_string(to_delete);
}

string Front(deque<int>& main) {
  if (main.empty()) {
    return "error";
  }
  return to_string(main.front());
}

string Size(deque<int>& main) { return to_string(main.size()); }

string Clear(deque<int>& main, deque<int>& minims) {
  main.clear();
  minims.clear();
  return "ok";
}

string Minim(deque<int>& minims) {
  if (minims.empty()) {
    return "error";
  }
  return to_string(minims.front());
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int requests;
  const int cBit = 8;
  cin >> requests;
  cin.ignore();

  deque<int> main;
  deque<int> minims;

  for (int req = 0; req < requests; req++) {
    string request;
    getline(cin, request);

    if (request == "dequeue") {
      string res = Dequeue(main, minims);
      cout << res << "\n";
    } else if (request == "front") {
      string res = Front(main);
      cout << res << "\n";
    } else if (request == "size") {
      string res = Size(main);
      cout << res << "\n";
    } else if (request == "clear") {
      string res = Clear(main, minims);
      cout << res << "\n";
    } else if (request == "min") {
      string res = Minim(minims);
      cout << res << "\n";
    } else if (request.find("enqueue") == 0) {
      if (request.length() > cBit) {
        int value = stoi(request.substr(cBit));
        cout << Enqueue(main, minims, value) << "\n";
      }
    }
  }
  return 0;
}