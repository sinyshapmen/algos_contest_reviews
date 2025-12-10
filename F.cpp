#include <cstdint>
#include <deque>
#include <iostream>
#include <optional>
#include <string>

using std::cin;
using std::cout;
using std::deque;
using std::getline;
using std::ios;
using std::nullopt;
using std::optional;
using std::stoi;
using std::string;

enum class Command {
  ENQUEUE,
  DEQUEUE,
  FRONT,
  SIZE,
  CLEAR,
  MINIM,
  UNKNOWN
};

Command GetCommand(const string& s) {
  if (s == "dequeue") {
    return Command::DEQUEUE;
  }
  if (s == "front") {
    return Command::FRONT;
  }
  if (s == "size") {
    return Command::SIZE;
  }
  if (s == "clear") {
    return Command::CLEAR;
  }
  if (s == "min") {
    return Command::MINIM;
  }
  if (s.rfind("enqueue", 0) == 0) {
    return Command::ENQUEUE;
  }
  return Command::UNKNOWN;
}

bool Enqueue(deque<int>& main, deque<int>& minims, int add) {
  main.push_back(add);
  while (!minims.empty() && minims.back() > add) {
    minims.pop_back();
  }
  minims.push_back(add);
  return true;
}

optional<int> Dequeue(deque<int>& main, deque<int>& minims) {
  if (main.empty()) {
    return nullopt;
  }

  int x = main.front();
  main.pop_front();
  if (x == minims.front()) {
    minims.pop_front();
  }
  return x;
}

optional<int> Front(const deque<int>& main) {
  if (main.empty()) {
    return nullopt;
  }
  return main.front();
}

uint64_t Size(const deque<int>& main) {
  return main.size();
}

bool Clear(deque<int>& main, deque<int>& minims) {
  main.clear();
  minims.clear();
  return true;
}

optional<int> Minim(const deque<int>& minims) {
  if (minims.empty()) {
    return nullopt;
  }
  return minims.front();
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  uint64_t requests;
  cin >> requests;
  cin.ignore();

  deque<int> main;
  deque<int> minims;

  const int cBit = 8;

  for (uint64_t req = 0; req < requests; ++req) {
    string line;
    getline(cin, line);

    Command cmd = GetCommand(line);

    switch (cmd) {
      case Command::ENQUEUE: {
        if (line.size() > cBit) {
          int value = stoi(line.substr(cBit));
          Enqueue(main, minims, value);
          cout << "ok\n";
        }
        break;
      }

      case Command::DEQUEUE: {
        auto res = Dequeue(main, minims);
        if (res) {
          cout << *res << '\n';
        } else {
          cout << "error\n";
        }
        break;
      }

      case Command::FRONT: {
        auto res = Front(main);
        if (res) {
          cout << *res << '\n';
        } else {
          cout << "error\n";
        }
        break;
      }

      case Command::SIZE: {
        cout << Size(main) << '\n';
        break;
      }

      case Command::CLEAR: {
        Clear(main, minims);
        cout << "ok\n";
        break;
      }

      case Command::MINIM: {
        auto res = Minim(minims);
        if (res) {
          cout << *res << '\n';
        } else {
          cout << "error\n";
        }
        break;
      }

      default:
        break;
    }
  }

  return 0;
}