#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using std::cin;
using std::cout;
using std::ios;
using std::string;
using std::vector;

class HashTable {
 private:
  static constexpr size_t cKAlph = 26;
  static constexpr size_t cKTableSize = 1024;
  static constexpr uint64_t cKHashBase = 90341533;
  static constexpr double cKMaxLoad = 0.8;

  size_t table_size_ = cKTableSize;
  vector<vector<vector<int>>> table_;
  size_t cnt_ = 0;

  static vector<int> Encode(const string& word) {
    vector<int> code;
    code.reserve(word.size());

    int code_map[cKAlph];
    for (size_t cur = 0; cur < cKAlph; ++cur) {
      code_map[cur] = -1;
    }

    int cur_code = 0;

    for (char ch : word) {
      int idx = ch - 'a';

      if (code_map[idx] == -1) {
        code_map[idx] = cur_code;
        code.push_back(cur_code);
        ++cur_code;
      } else {
        code.push_back(code_map[idx]);
      }
    }

    return code;
  }

  static uint64_t Hash(const vector<int>& code) {
    uint64_t hash_val = 0;
    for (int val : code) {
      hash_val = hash_val * cKHashBase + static_cast<uint64_t>(val + 1);
    }
    return hash_val;
  }

  size_t GetBucket(const vector<int>& code) const {
    return Hash(code) % table_size_;
  }

  bool OverCheck() const {
    return static_cast<double>(cnt_) / static_cast<double>(table_size_) >
           cKMaxLoad;
  }

  bool IsElem(const string& str) const {
    if (cnt_ == 0) {
      return false;
    }

    vector<int> code = Encode(str);
    size_t bucket = GetBucket(code);

    const vector<vector<int>>& info = table_[bucket];
    for (const vector<int>& vec : info) {
      if (vec == code) {
        return true;
      }
    }

    return false;
  }

  void Rehash() {
    if (!OverCheck()) {
      return;
    }

    size_t new_table_size = table_size_ * 2;
    vector<vector<vector<int>>> new_table(new_table_size);

    for (const vector<vector<int>>& bucket : table_) {
      for (const vector<int>& code : bucket) {
        size_t new_bucket = Hash(code) % new_table_size;
        new_table[new_bucket].push_back(code);
      }
    }

    table_size_ = new_table_size;
    table_.swap(new_table);
  }

 public:
  HashTable() : table_(table_size_) {}

  void Insert(const string& str) {
    if (IsElem(str)) {
      return;
    }

    vector<int> code = Encode(str);
    size_t bucket = GetBucket(code);

    table_[bucket].push_back(code);
    ++cnt_;
    Rehash();
  }

  bool Find(const string& str) { return IsElem(str) ? true : false; }
};

enum class Command { Insert, Find };

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  HashTable data;

  uint64_t queries;
  cin >> queries;

  for (size_t i = 0; i < queries; ++i) {
    char c;
    string str;
    cin >> c >> str;

    Command cmd;
    if (c == '+') {
      cmd = Command::Insert;
    } else {
      cmd = Command::Find;
    }

    switch (cmd) {
      case Command::Insert:
        data.Insert(str);
        break;
      case Command::Find:
        cout << (data.Find(str) ? "YES" : "NO") << '\n';
        break;
    }
  }
}