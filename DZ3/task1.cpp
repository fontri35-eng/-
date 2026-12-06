// Дополнительная команда best: выводит максимальный балл.
// Для пустого журнала бросает StateError.
#include <cstddef>
#include <exception>
#include <iostream>
#include <string>
#include <vector>
#include <utility>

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

class LabError : public std::exception {
};

class ParseError : public LabError {
 public:
  explicit ParseError(const char* message) : message_(message) {}
  const char* what() const noexcept override { return message_; }
 private:
  const char* message_;
};

class RangeError : public LabError {
 public:
  const char* what() const noexcept override { return "score out of range"; }
};

class StateError : public LabError {
 public:
  explicit StateError(const char* message) : message_(message) {}
  const char* what() const noexcept override { return message_; }
 private:
  const char* message_;
};

struct Record {
  int id;
  int score;
};

void Add(std::vector<Record>& records, int id, int score) {
  if (score < 0 || score > 10) {
    throw RangeError();
  }
  records.push_back(Record{id, score});
}

void Undo(std::vector<Record>& records) {
  if (records.size() == 0) {
    throw StateError("nothing to undo");
  }
  std::vector<Record> remaining;
  for (std::size_t i = 0; i + 1 < records.size(); ++i) {
    remaining.push_back(records[i]);
  }
  std::swap(records, remaining);
}

void List(const std::vector<Record>& records) {
  if (records.size() == 0) {
    std::cout << "(empty)\n";
    return;
  }
  for (std::size_t i = 0; i < records.size(); ++i) {
    if (i != 0) {
      std::cout << ' ';
    }
    std::cout << records[i].id << ':' << records[i].score;
  }
  std::cout << '\n';
}

void Best(const std::vector<Record>& records) {
  if (records.size() == 0) {
    throw StateError("empty journal");
  }
  int best = records[0].score;
  for (const Record& r : records) {
    if (r.score > best) {
      best = r.score;
    }
  }
  std::cout << best << '\n';
}

void CheckEnd(LineInput& in) {
  if (!in.End()) {
    throw ParseError("extra arguments");
  }
}

int main() {
  std::vector<Record> records;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      LineInput in(line);
      std::string command;
      if (!(in.Read(command))) {
        throw ParseError("unknown command");
      }
      if (command == "add") {
        int id = 0;
        int score = 0;
        if (!(in.Read(id) && in.Read(score))) {
          throw ParseError("invalid arguments");
        }
        CheckEnd(in);
        Add(records, id, score);
      } else if (command == "undo") {
        CheckEnd(in);
        Undo(records);
      } else if (command == "list") {
        CheckEnd(in);
        List(records);
      } else if (command == "best") {
        CheckEnd(in);
        Best(records);
      } else if (command == "stop") {
        CheckEnd(in);
        break;
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
}
