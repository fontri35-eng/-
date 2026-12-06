// Concept PairType требует вывод в ostream и сравнение через ==.
// Pair<std::vector<int>, int> не компилируется: vector нельзя вывести через <<.
// Дополнение: метод SwapParts возвращает пару с переставленными полями.
// Команда reverse room i / reverse course i печатает такую пару.
#include <cstddef>
#include <concepts>
#include <iostream>
#include <string>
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

template <typename T>
concept PairType = requires(const T& a, const T& b, std::ostream& out) {
  out << a;
  { a == b } -> std::convertible_to<bool>;
};

template <PairType A, PairType B>
class Pair {
 public:
  A first;
  B second;

  Pair(const A& a, const B& b) : first(a), second(b) {}

  bool operator==(const Pair& other) const {
    return first == other.first && second == other.second;
  }

  friend std::ostream& operator<<(std::ostream& out, const Pair& p) {
    return out << '(' << p.first << ", " << p.second << ')';
  }

  Pair<B, A> SwapParts() const {
    return Pair<B, A>(second, first);
  }
};

bool CheckEnd(LineInput& in) {
  return in.End();
}

template <typename T>
void Print(const std::vector<T>& records) {
  for (std::size_t i = 0; i < records.size(); ++i) {
    if (i != 0) {
      std::cout << ' ';
    }
    std::cout << records[i];
  }
  std::cout << '\n';
}

template <typename T>
bool ValidIndex(const std::vector<T>& records, int i) {
  return i >= 0 && static_cast<std::size_t>(i) < records.size();
}

template <typename T>
bool Equal(const std::vector<T>& records, int i, int j) {
  if (!ValidIndex(records, i) || !ValidIndex(records, j)) {
    return false;
  }
  if (records[i] == records[j]) {
    std::cout << "equal\n";
  } else {
    std::cout << "not equal\n";
  }
  return true;
}

template <typename T>
bool Reverse(const std::vector<T>& records, int i) {
  if (!ValidIndex(records, i)) {
    return false;
  }
  std::cout << records[i].SwapParts() << '\n';
  return true;
}

bool Find(const std::vector<Pair<std::string, int>>& rooms,
          const std::string& name) {
  for (const auto& p : rooms) {
    if (p.first == name) {
      std::cout << p << '\n';
      return true;
    }
  }
  return false;
}

int main() {
  std::vector<Pair<std::string, int>> rooms;
  std::vector<Pair<int, std::string>> courses;
  std::string line;
  while (std::getline(std::cin, line)) {
    LineInput in(line);
    std::string command;
    std::string journal;
    in.Read(command);
    if (command == "quit" && CheckEnd(in)) {
      break;
    }
    in.Read(journal);
    bool ok = false;
    if (command == "put" && journal == "room") {
      std::string name;
      int aud = 0;
      if (in.Read(name) && in.Read(aud) && CheckEnd(in)) {
        rooms.push_back(Pair<std::string, int>(name, aud));
        ok = true;
      }
    } else if (command == "put" && journal == "course") {
      int slot = 0;
      std::string title;
      if (in.Read(slot) && in.Read(title) && CheckEnd(in)) {
        courses.push_back(Pair<int, std::string>(slot, title));
        ok = true;
      }
    } else if (command == "print" && CheckEnd(in)) {
      if (journal == "room") {
        Print(rooms);
        ok = true;
      } else if (journal == "course") {
        Print(courses);
        ok = true;
      }
    } else if (command == "find" && journal == "room") {
      std::string name;
      if (in.Read(name) && CheckEnd(in)) {
        ok = Find(rooms, name);
      }
    } else if (command == "eq") {
      int i = 0;
      int j = 0;
      if (in.Read(i) && in.Read(j) && CheckEnd(in)) {
        if (journal == "room") {
          ok = Equal(rooms, i, j);
        } else if (journal == "course") {
          ok = Equal(courses, i, j);
        }
      }
    } else if (command == "reverse") {
      int i = 0;
      if (in.Read(i) && CheckEnd(in)) {
        if (journal == "room") {
          ok = Reverse(rooms, i);
        } else if (journal == "course") {
          ok = Reverse(courses, i);
        }
      }
    }
    if (!ok) {
      std::cout << "error\n";
    }
  }
}
