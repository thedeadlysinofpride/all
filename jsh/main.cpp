#include <algorithm>
#include <cstdlib>
#include <fmt/core.h>
#include <fmt/format.h>
#include <iostream>
#include <string>

static inline void trim_inplace(std::string &s) {
  // trim left
  s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
            return !std::isspace(ch);
          }));

  // trim right
  s.erase(std::find_if(s.rbegin(), s.rend(),
                       [](unsigned char ch) { return !std::isspace(ch); })
              .base(),
          s.end());
}
static inline std::string trim(std::string s) {
  trim_inplace(s);
  return s;
}

void resolveCommands(std::string command, std::string args) {

  if (command == "ls") {
    system("ls");
  } else if (command == "pwd") {
    system("pwd");
  } else if (command == "echo") {
    system(fmt::format("echo {}", args));
  }
}

int main() {
  std::string input;

  system("clear");

  while (true) {
    std::cout << "  ";
    std::getline(std::cin, input);
    input = trim(input);

    if (input == "exit") {
      system("clear");
      std::exit(0);
    }

    resolveCommands(input);
  }

  return 0;
}
