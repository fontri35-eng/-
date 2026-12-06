// Copy-and-swap: копирующий operator= создаёт копию и вызывает Swap.
// Move-and-swap: перемещающий operator= создаёт объект через std::move и Swap.
// При move a a содержимое сохраняется. После обычного move источник пуст.
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class LineInput {
 public:
  explicit LineInput(const std::string& line) : line_(line) {}

  bool Read(std::string& word) {
    SkipSpaces();
    word = "";
    while (pos_ < line_.size() && !IsSpace(line_[pos_])) {
      word += line_[pos_];
      ++pos_;
    }
    return word.size() != 0;
  }

  bool Read(int& number) {
    std::string word;
    if (!Read(word)) {
      return false;
    }
    std::size_t i = 0;
    bool negative = false;
    if (word[0] == '-' || word[0] == '+') {
      negative = word[0] == '-';
      ++i;
    }
    if (i == word.size()) {
      return false;
    }
    const long long cMax = 2147483647;
    const long long cMinMagnitude = cMax + 1;
    long long value = 0;
    for (; i < word.size(); ++i) {
      if (word[i] < '0' || word[i] > '9') {
        return false;
      }
      value = value * 10 + word[i] - '0';
      if (value > cMinMagnitude) {
        return false;
      }
    }
    if (!negative && value > cMax) {
      return false;
    }
    if (negative) {
      value = -value;
    }
    number = static_cast<int>(value);
    return true;
  }

  bool End() {
    SkipSpaces();
    return pos_ == line_.size();
  }

 private:
  static bool IsSpace(char c) {
    return c == ' ' || c == '\t' || c == '\r';
  }

  void SkipSpaces() {
    while (pos_ < line_.size() && IsSpace(line_[pos_])) {
      ++pos_;
    }
  }

  const std::string& line_;
  std::size_t pos_ = 0;
};

class Draft {
 public:
  Draft() = default;

  ~Draft() {
    delete[] data_;
  }

  Draft(const Draft& other) : size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ != 0) {
      data_ = new char[capacity_];
      for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
      }
    }
  }

  Draft(Draft&& other) noexcept
      : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  Draft& operator=(const Draft& other) {
    Draft copy(other);
    Swap(copy);
    return *this;
  }

  Draft& operator=(Draft&& other) noexcept {
    Draft temp(std::move(other));
    Swap(temp);
    return *this;
  }

  void Swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void append(const std::string& s) {
    std::size_t needed = size_ + s.size();
    if (needed > capacity_) {
      Draft temp;
      temp.data_ = new char[needed];
      temp.capacity_ = needed;
      temp.size_ = size_;
      for (std::size_t i = 0; i < size_; ++i) {
        temp.data_[i] = data_[i];
      }
      Swap(temp);
    }
    for (std::size_t i = 0; i < s.size(); ++i) {
      data_[size_ + i] = s[i];
    }
    size_ = needed;
  }

  void clear() {
    Draft temp;
    Swap(temp);
  }

  friend std::ostream& operator<<(std::ostream& out, const Draft& d) {
    if (d.size_ == 0) {
      return out << "(empty)";
    }
    for (std::size_t i = 0; i < d.size_; ++i) {
      out << d.data_[i];
    }
    return out;
  }

 private:
  char* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;
};

struct NamedDraft {
  std::string name;
  Draft draft;
};

Draft* Find(std::vector<NamedDraft>& drafts, const std::string& name) {
  for (auto& d : drafts) {
    if (d.name == name) {
      return &d.draft;
    }
  }
  return nullptr;
}

bool CheckEnd(LineInput& in) {
  return in.End();
}

int main() {
  std::vector<NamedDraft> drafts;
  std::string line;
  while (std::getline(std::cin, line)) {
    LineInput in(line);
    std::string command;
    std::string name;
    in.Read(command);
    if (command == "quit" && CheckEnd(in)) {
      break;
    }
    if (!(in.Read(name))) {
      std::cout << "error\n";
      continue;
    }
    Draft* d = Find(drafts, name);
    if (command == "new" && CheckEnd(in)) {
      if (d == nullptr) {
        drafts.push_back(NamedDraft{name, Draft()});
      } else {
        d->clear();
      }
    } else if (d == nullptr) {
      std::cout << "error\n";
    } else if (command == "append") {
      std::string s;
      if (in.Read(s) && CheckEnd(in)) {
        d->append(s);
      } else {
        std::cout << "error\n";
      }
    } else if (command == "show" && CheckEnd(in)) {
      std::cout << *d << '\n';
    } else if (command == "copy" || command == "move") {
      std::string src;
      if (!(in.Read(src)) || !CheckEnd(in)) {
        std::cout << "error\n";
        continue;
      }
      Draft* other = Find(drafts, src);
      if (other == nullptr) {
        std::cout << "error\n";
      } else if (command == "copy") {
        *d = *other;
      } else {
        *d = std::move(*other);
      }
    } else {
      std::cout << "error\n";
    }
  }
}
