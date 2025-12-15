#include <cstdint>
#include <iostream>
#include <memory>
#include <random>
#include <vector>

using std::cin;
using std::cout;
using std::make_unique;
using std::mt19937;
using std::random_device;
using std::uniform_real_distribution;
using std::unique_ptr;
using std::vector;

class SkipList {
 private:
  static constexpr int cMaxLevel = 20;
  static constexpr double cProbability = 0.5;

  struct Node {
    int key;
    vector<Node*> next;

    explicit Node(int k, int level) : key(k), next(level, nullptr) {}
  };

  vector<unique_ptr<Node>> storage_;
  Node* head_;
  size_t level_;
  mt19937 rng_;

  int RandomLevel() {
    int lvl = 1;
    uniform_real_distribution<double> dist(0.0, 1.0);
    while (dist(rng_) < cProbability && lvl < cMaxLevel) {
      ++lvl;
    }
    return lvl;
  }

  Node* NewNode(int key, int level) {
    storage_.push_back(make_unique<Node>(key, level));
    return storage_.back().get();
  }

 public:
  SkipList() : level_(1), rng_(random_device{}()) {
    head_ = NewNode(-1, cMaxLevel);
  }

  bool Contains(int key) const {
    Node* cur = head_;
    for (size_t i = level_; i-- > 0;) {
      while (cur->next[i] != nullptr && cur->next[i]->key < key) {
        cur = cur->next[i];
      }
    }
    cur = cur->next[0];
    return cur != nullptr && cur->key == key;
  }

  void Insert(int key) {
    vector<Node*> update(cMaxLevel, nullptr);
    Node* cur = head_;

    for (size_t i = level_; i-- > 0;) {
      while (cur->next[i] != nullptr && cur->next[i]->key < key) {
        cur = cur->next[i];
      }
      update[i] = cur;
    }

    cur = cur->next[0];
    if (cur != nullptr && cur->key == key) {
      return;
    }

    size_t new_level = static_cast<size_t>(RandomLevel());
    if (new_level > level_) {
      for (size_t i = level_; i < new_level; ++i) {
        update[i] = head_;
      }
      level_ = new_level;
    }

    Node* new_node = NewNode(key, static_cast<int>(new_level));
    for (size_t i = 0; i < new_level; ++i) {
      new_node->next[i] = update[i]->next[i];
      update[i]->next[i] = new_node;
    }
  }

  void Erase(int key) {
    vector<Node*> update(cMaxLevel, nullptr);
    Node* cur = head_;

    for (size_t i = level_; i-- > 0;) {
      while (cur->next[i] != nullptr && cur->next[i]->key < key) {
        cur = cur->next[i];
      }
      update[i] = cur;
    }

    cur = cur->next[0];
    if (cur == nullptr || cur->key != key) {
      return;
    }

    for (size_t i = 0; i < level_; ++i) {
      if (update[i]->next[i] != cur) {
        break;
      }
      update[i]->next[i] = cur->next[i];
    }
  }
};

enum class Command { Insert, Erase, Contains };

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  SkipList set;

  size_t q;
  cin >> q;

  for (size_t i = 0; i < q; ++i) {
    char c;
    int x;
    cin >> c >> x;

    Command cmd;
    if (c == '+') {
      cmd = Command::Insert;
    } else if (c == '-') {
      cmd = Command::Erase;
    } else {
      cmd = Command::Contains;
    }

    switch (cmd) {
      case Command::Insert:
        set.Insert(x);
        break;
      case Command::Erase:
        set.Erase(x);
        break;
      case Command::Contains:
        cout << (set.Contains(x) ? "YES\n" : "NO\n");
        break;
    }
  }
}