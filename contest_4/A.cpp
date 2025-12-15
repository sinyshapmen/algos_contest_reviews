#include <iostream>

using std::cin;
using std::cout;
using std::ios;

class Avl {
 private:
  struct Node {
    int key;
    unsigned char height;
    Node* left;
    Node* right;
    explicit Node(int val)
        : key(val), height(1), left(nullptr), right(nullptr) {}
  };

  Node* root_ = nullptr;

  static void Clear(Node* cur) {
    if (cur == nullptr) {
      return;
    }
    Clear(cur->left);
    Clear(cur->right);
    delete cur;
  }

  static unsigned char Height(const Node* cur) {
    if (cur != nullptr) {
      return cur->height;
    }
    return 0;
  }

  static int CurBalance(const Node* cur) {
    if (cur == nullptr) {
      return 0;
    }
    return Height(cur->right) - Height(cur->left);
  }

  static void UpdHeight(Node* cur) {
    int left_kid = Height(cur->left);
    int right_kid = Height(cur->right);
    cur->height = (left_kid > right_kid ? left_kid : right_kid) + 1;
  }

  static Node* RightSwitch(Node* cur) {
    if (cur == nullptr || cur->left == nullptr) {
      return cur;
    }
    Node* new_root = cur->left;
    cur->left = new_root->right;
    new_root->right = cur;
    UpdHeight(cur);
    UpdHeight(new_root);
    return new_root;
  }

  static Node* LeftSwitch(Node* cur) {
    if (cur == nullptr || cur->right == nullptr) {
      return cur;
    }
    Node* new_root = cur->right;
    cur->right = new_root->left;
    new_root->left = cur;
    UpdHeight(cur);
    UpdHeight(new_root);
    return new_root;
  }

  static Node* Balance(Node* cur) {
    UpdHeight(cur);
    if (CurBalance(cur) >= 2) {
      if (CurBalance(cur->right) < 0) {
        cur->right = RightSwitch(cur->right);
      }
      return LeftSwitch(cur);
    }
    if (CurBalance(cur) <= -2) {
      if (CurBalance(cur->left) > 0) {
        cur->left = LeftSwitch(cur->left);
      }
      return RightSwitch(cur);
    }
    return cur;
  }

  static Node* InsertVal(Node* cur, int val) {
    if (cur == nullptr) {
      return new Node(val);
    }
    if (val < cur->key) {
      cur->left = InsertVal(cur->left, val);
    } else if (val > cur->key) {
      cur->right = InsertVal(cur->right, val);
    } else {
      return cur;
    }
    return Balance(cur);
  }

 public:
  Avl() = default;
  ~Avl() { Clear(root_); }

  void Insert(int val) { root_ = InsertVal(root_, val); }

  int LowerBound(const int cVal) {
    Node* cur = root_;
    int res = -1;

    while (cur != nullptr) {
      if (cur->key >= cVal) {
        res = cur->key;
        cur = cur->left;
      } else {
        cur = cur->right;
      }
    }
    return res;
  }
};

enum class Command { Insert, LowerBound };

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Avl avl_tree;

  int queries;
  const int cMod = 1'000'000'000;
  int last = 0;
  bool prev_lb = false;

  cin >> queries;

  for (int i = 0; i < queries; ++i) {
    char com;
    int val;
    cin >> com >> val;

    Command cmd = (com == '+') ? Command::Insert : Command::LowerBound;

    switch (cmd) {
      case Command::Insert:
        if (prev_lb) {
          val = (val + last) % cMod;
        }
        avl_tree.Insert(val);
        prev_lb = false;
        break;

      case Command::LowerBound:
        last = avl_tree.LowerBound(val);
        cout << last << '\n';
        prev_lb = true;
        break;
    }
  }
}