// PrinterGuard моделирует захват общего принтера.
// Дополнение: Rename меняет отображаемое имя захваченного ресурса.
// При исключении released печатается до error, затем IsFree показывает free.
#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
 public:
  explicit PrinterGuard(const std::string& name) : name_(name) {
    if (busy_) {
      throw std::runtime_error("printer is busy");
    }
    busy_ = true;
    std::cout << "acquired " << name_ << '\n';
  }

  ~PrinterGuard() {
    busy_ = false;
    std::cout << "released " << name_ << '\n';
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  void use() const {
    if (busy_) {
      std::cout << "using " << name_ << '\n';
    }
  }

  void Rename(const std::string& name) {
    name_ = name;
  }

  static bool IsFree() {
    return !busy_;
  }

 private:
  std::string name_;
  static bool busy_;
};

bool PrinterGuard::busy_ = false;

void PrintState() {
  if (PrinterGuard::IsFree()) {
    std::cout << "free\n";
  } else {
    std::cout << "busy\n";
  }
}

int main() {
  {
    PrinterGuard printer("lab-printer");
    printer.use();
  }
  PrintState();

  try {
    {
      PrinterGuard printer("lab-printer");
      throw std::runtime_error("simulated failure");
    }
  } catch (const std::exception& e) {
    std::cout << "error: " << e.what() << '\n';
  }
  PrintState();

  {
    PrinterGuard printer("lab-printer");
    printer.Rename("new-name");
    printer.use();
    PrintState();
  }
  PrintState();
}
