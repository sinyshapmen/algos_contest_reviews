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
  static constexpr size_t cMaxLevel = 20;
  static constexpr double cProbability = 0.5;

  struct Node {
    int key;
    vector<Node*> next;

    Node(int key_val, size_t level)
        : key(key_val), next(level, nullptr) {
    }
  };

  vector<unique_ptr<Node>> storage_;
  Node* head_;
  size_t level_;
  mt19937 rng_;

  size_t RandomLevel() {
    size_t cur_level = 1;
    uniform_real_distribution<double> dist(0.0, 1.0);

    while (cur_level < cMaxLevel && dist(rng_) < cProbability) {
      ++cur_level;
    }
    return cur_level;
  }

  Node* NewNode(int key, size_t level) {
    storage_.push_back(make_unique<Node>(key, level));
    return storage_.back().get();
  }

 public:
  SkipList() : level_(1), rng_(random_device{}()) {
    head_ = NewNode(-1, cMaxLevel);
  }

  bool Contains(int key) const {
    Node* cur = head_;

    for (size_t cur_level = level_; cur_level-- > 0;) {
      while (cur->next[cur_level] != nullptr &&
             cur->next[cur_level]->key < key) {
        cur = cur->next[cur_level];
      }
    }

    cur = cur->next[0];
    return cur != nullptr && cur->key == key;
  }

  void Insert(int key) {
    vector<Node*> update(cMaxLevel, nullptr);
    Node* cur = head_;

    for (size_t cur_level = level_; cur_level-- > 0;) {
      while (cur->next[cur_level] != nullptr &&
             cur->next[cur_level]->key < key) {
        cur = cur->next[cur_level];
      }
      update[cur_level] = cur;
    }

    cur = cur->next[0];
    if (cur != nullptr && cur->key == key) {
      return;
    }

    size_t new_level = RandomLevel();

    if (new_level > level_) {
      for (size_t cur_level = level_; cur_level < new_level; ++cur_level) {
        update[cur_level] = head_;
      }
      level_ = new_level;
    }

    Node* new_node = NewNode(key, new_level);
    for (size_t cur_level = 0; cur_level < new_level; ++cur_level) {
      new_node->next[cur_level] = update[cur_level]->next[cur_level];
      update[cur_level]->next[cur_level] = new_node;
    }
  }

  void Erase(int key) {
    vector<Node*> update(cMaxLevel, nullptr);
    Node* cur = head_;

    for (size_t cur_level = level_; cur_level-- > 0;) {
      while (cur->next[cur_level] != nullptr &&
             cur->next[cur_level]->key < key) {
        cur = cur->next[cur_level];
      }
      update[cur_level] = cur;
    }

    cur = cur->next[0];
    if (cur == nullptr || cur->key != key) {
      return;
    }

    for (size_t cur_level = 0; cur_level < level_; ++cur_level) {
      if (update[cur_level]->next[cur_level] != cur) {
        break;
      }
      update[cur_level]->next[cur_level] = cur->next[cur_level];
    }
  }
};

enum class Command { Insert, Erase, Contains };

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  SkipList set;

  size_t q = 0;
  cin >> q;

  for (size_t cur = 0; cur < q; ++cur) {
    char cmd_ = 0;
    int value = 0;
    cin >> cmd_char >> value;

    if (cmd_char == '+') {
      set.Insert(value);
    } else if (cmd_char == '-') {
      set.Erase(value);
    } else {
      cout << (set.Contains(value) ? "YES\n" : "NO\n");
    }
  }
}