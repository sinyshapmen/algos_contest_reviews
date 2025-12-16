#include <iostream>
#include <string>
#include <vector>

using std::cin;
using std::cout;
using std::size_t;
using std::string;
using std::to_string;
using std::vector;

class SplayTree {
 private:
  struct Node {
    int key;
    Node* left_kid;
    Node* right_kid;
    Node* parent;
    size_t subtree_sz;

    explicit Node(int value)
        : key(value),
          left_kid(nullptr),
          right_kid(nullptr),
          parent(nullptr),
          subtree_sz(1) {}
  };

  vector<Node*> mem_pool_;
  Node* root_ = nullptr;

  static size_t GetSize(Node* cur) {
    return (cur != nullptr) ? cur->subtree_sz : 0U;
  }

  static void Pull(Node* cur) {
    if (cur == nullptr) {
      return;
    }
    cur->subtree_sz = GetSize(cur->left_kid) + GetSize(cur->right_kid) + 1;
  }

  Node* MakeNode(int val) {
    Node* node = new Node(val);
    mem_pool_.push_back(node);
    return node;
  }

  static bool IsLeftKid(Node* cur) {
    return (cur != nullptr) && (cur->parent != nullptr) &&
           cur->parent->left_kid == cur;
  }

  void RightSwitch(Node* parent_v) {
    Node* pivot = parent_v->left_kid;
    if (pivot == nullptr) {
      return;
    }
    Node* grand = parent_v->parent;
    bool parent_was_left = (grand != nullptr) && grand->left_kid == parent_v;

    parent_v->left_kid = pivot->right_kid;
    if (pivot->right_kid != nullptr) {
      pivot->right_kid->parent = parent_v;
    }
    pivot->right_kid = parent_v;
    parent_v->parent = pivot;
    pivot->parent = grand;

    if (grand == nullptr) {
      root_ = pivot;
    } else if (parent_was_left) {
      grand->left_kid = pivot;
    } else {
      grand->right_kid = pivot;
    }
    Pull(parent_v);
    Pull(pivot);
  }

  void LeftSwitch(Node* parent_v) {
    Node* pivot = parent_v->right_kid;
    if (pivot == nullptr) {
      return;
    }
    Node* grand = parent_v->parent;
    bool parent_was_left = (grand != nullptr) && grand->left_kid == parent_v;

    parent_v->right_kid = pivot->left_kid;
    if (pivot->left_kid != nullptr) {
      pivot->left_kid->parent = parent_v;
    }
    pivot->left_kid = parent_v;
    parent_v->parent = pivot;
    pivot->parent = grand;

    if (grand == nullptr) {
      root_ = pivot;
    } else if (parent_was_left) {
      grand->left_kid = pivot;
    } else {
      grand->right_kid = pivot;
    }
    Pull(parent_v);
    Pull(pivot);
  }

  void Zig(Node* cur) {
    if (IsLeftKid(cur)) {
      RightSwitch(cur->parent);
    } else {
      LeftSwitch(cur->parent);
    }
  }

  void Zigzig(Node* cur) {
    Zig(cur->parent);
    Zig(cur);
  }

  void Zigzag(Node* cur) {
    Zig(cur);
    Zig(cur);
  }

  void Splay(Node* cur) {
    if (cur == nullptr) {
      return;
    }
    while (cur->parent != nullptr) {
      Node* parent = cur->parent;
      Node* grand = parent->parent;
      if (grand == nullptr) {
        Zig(cur);
      } else {
        bool node_left = parent->left_kid == cur;
        bool parent_left = grand->left_kid == parent;
        if (node_left == parent_left) {
          Zigzig(cur);
        } else {
          Zigzag(cur);
        }
      }
    }
  }

  Node* FindS(int value) {
    Node* cur = root_;
    Node* last = nullptr;
    while (cur != nullptr) {
      last = cur;
      if (value == cur->key) {
        break;
      }
      cur = (value < cur->key) ? cur->left_kid : cur->right_kid;
    }
    if (last != nullptr) {
      Splay(last);
    }
    return ((root_ != nullptr) && root_->key == value) ? root_ : nullptr;
  }

  static Node* GetMax(Node* cur) {
    while ((cur != nullptr) && (cur->right_kid != nullptr)) {
      cur = cur->right_kid;
    }
    return cur;
  }

 public:
  SplayTree() = default;

  ~SplayTree() {
    for (Node* node : mem_pool_) {
      delete node;
    }
  }

  bool Real(int val) { return FindS(val) != nullptr; }

  void Insert(int val) {
    if (root_ == nullptr) {
      root_ = MakeNode(val);
      return;
    }
    Node* cur = root_;
    Node* parent = nullptr;
    while (cur != nullptr) {
      parent = cur;
      if (val == cur->key) {
        Splay(cur);
        return;
      }
      cur = (val < cur->key) ? cur->left_kid : cur->right_kid;
    }
    Node* node = MakeNode(val);
    node->parent = parent;
    if (val < parent->key) {
      parent->left_kid = node;
    } else {
      parent->right_kid = node;
    }
    for (Node* it = parent; it != nullptr; it = it->parent) {
      Pull(it);
    }
    Splay(node);
  }

  void Erase(int val) {
    Node* node = FindS(val);
    if (node == nullptr) {
      return;
    }
    Node* left_tree = node->left_kid;
    Node* right_tree = node->right_kid;

    if (left_tree != nullptr) {
      left_tree->parent = nullptr;
    }
    if (right_tree != nullptr) {
      right_tree->parent = nullptr;
    }

    if (left_tree == nullptr) {
      root_ = right_tree;
      return;
    }

    root_ = left_tree;
    Node* max_left = GetMax(root_);
    Splay(max_left);
    root_->right_kid = right_tree;
    if (right_tree != nullptr) {
      right_tree->parent = root_;
    }
    Pull(root_);
  }

  bool Next(int val, int& res) {
    Node* cur = root_;
    Node* candidate = nullptr;
    Node* last = nullptr;
    while (cur != nullptr) {
      last = cur;
      if (cur->key > val) {
        candidate = cur;
        cur = cur->left_kid;
      } else {
        cur = cur->right_kid;
      }
    }
    if (candidate != nullptr) {
      Splay(candidate);
      res = candidate->key;
      return true;
    }
    if (last != nullptr) {
      Splay(last);
    }
    return false;
  }

  bool Prev(int val, int& res) {
    Node* cur = root_;
    Node* candidate = nullptr;
    Node* last = nullptr;
    while (cur != nullptr) {
      last = cur;
      if (cur->key < val) {
        candidate = cur;
        cur = cur->right_kid;
      } else {
        cur = cur->left_kid;
      }
    }
    if (candidate != nullptr) {
      Splay(candidate);
      res = candidate->key;
      return true;
    }
    if (last != nullptr) {
      Splay(last);
    }
    return false;
  }

  bool KthStata(size_t idex, int& res) {
    if ((root_ == nullptr) || idex >= GetSize(root_)) {
      return false;
    }
    Node* cur = root_;
    while (cur != nullptr) {
      size_t left_sz = GetSize(cur->left_kid);
      if (idex < left_sz) {
        cur = cur->left_kid;
      } else if (idex == left_sz) {
        break;
      } else {
        idex -= left_sz + 1;
        cur = cur->right_kid;
      }
    }
    if (cur == nullptr) {
      return false;
    }
    Splay(cur);
    res = cur->key;
    return true;
  }
};

enum class Command { Insert, Delete, Exists, Next, Prev, Kth };

static Command ParseCmd(const string& cmd) {
  if (cmd == "insert") {
    return Command::Insert;
  }
  if (cmd == "delete") {
    return Command::Delete;
  }
  if (cmd == "exists") {
    return Command::Exists;
  }
  if (cmd == "next") {
    return Command::Next;
  }
  if (cmd == "prev") {
    return Command::Prev;
  }
  return Command::Kth;
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  SplayTree splay_tr;
  string cmd;
  long long val;

  while (cin >> cmd >> val) {
    Command op = ParseCmd(cmd);
    switch (op) {
      case Command::Insert:
        splay_tr.Insert(static_cast<int>(val));
        break;
      case Command::Delete:
        splay_tr.Erase(static_cast<int>(val));
        break;
      case Command::Exists:
        cout << (splay_tr.Real(static_cast<int>(val)) ? "true\n" : "false\n");
        break;
      case Command::Next: {
        int ans;
        cout << (splay_tr.Next(static_cast<int>(val), ans) ? to_string(ans)
                                                           : "none")
             << '\n';
        break;
      }
      case Command::Prev: {
        int ans;
        cout << (splay_tr.Prev(static_cast<int>(val), ans) ? std::to_string(ans)
                                                           : "none")
             << '\n';
        break;
      }
      case Command::Kth: {
        int ans;
        cout << (val >= 0 && splay_tr.KthStata(static_cast<size_t>(val), ans)
                     ? std::to_string(ans)
                     : "none")
             << '\n';
        break;
      }
    }
  }
}