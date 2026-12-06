// Дополнительная команда filter_priority k оставляет заявки с priority >= k.
// Правило задаётся лямбдой с захватом k.
#include <cstddef>
#include <functional>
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

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
 public:
  explicit IsCourse(int course) : course_(course) {}
  bool operator()(const Request& r) const {
    return r.course == course_;
  }
 private:
  int course_;
};

void Filter(std::vector<Request>& requests,
            const std::function<bool(const Request&)>& predicate) {
  std::vector<Request> remaining;
  for (const Request& r : requests) {
    if (predicate(r)) {
      remaining.push_back(r);
    }
  }
  std::swap(requests, remaining);
}

void Sort(std::vector<Request>& requests,
          const std::function<bool(const Request&, const Request&)>& compare) {
  for (std::size_t i = 1; i < requests.size(); ++i) {
    Request r = requests[i];
    std::size_t j = i;
    while (j > 0 && compare(r, requests[j - 1])) {
      requests[j] = requests[j - 1];
      --j;
    }
    requests[j] = r;
  }
}

void Print(const std::vector<Request>& requests) {
  if (requests.size() == 0) {
    std::cout << "(empty)\n";
    return;
  }
  for (std::size_t i = 0; i < requests.size(); ++i) {
    if (i != 0) {
      std::cout << ' ';
    }
    const Request& r = requests[i];
    std::cout << r.id << ':' << r.course << ':' << r.priority;
  }
  std::cout << '\n';
}

bool CheckEnd(LineInput& in) {
  return in.End();
}

int main() {
  std::vector<Request> requests;
  std::string line;
  while (std::getline(std::cin, line)) {
    LineInput in(line);
    std::string command;
    in.Read(command);
    if (command == "quit" && CheckEnd(in)) {
      break;
    }
    if (command == "add") {
      Request r{};
      if (in.Read(r.id) && in.Read(r.course) && in.Read(r.priority) && CheckEnd(in)) {
        requests.push_back(r);
      } else {
        std::cout << "error\n";
      }
    } else if (command == "print" && CheckEnd(in)) {
      Print(requests);
    } else if (command == "filter_course") {
      int c = 0;
      if (in.Read(c) && CheckEnd(in)) {
        Filter(requests, IsCourse(c));
      } else {
        std::cout << "error\n";
      }
    } else if (command == "filter_priority") {
      int k = 0;
      if (in.Read(k) && CheckEnd(in)) {
        Filter(requests, [k](const Request& r) {
          return r.priority >= k;
        });
      } else {
        std::cout << "error\n";
      }
    } else if (command == "sort_priority" && CheckEnd(in)) {
      Sort(requests, [](const Request& a, const Request& b) {
        return a.priority > b.priority;
      });
    } else {
      std::cout << "error\n";
    }
  }
}
