#include <fmt/core.h>
#include <iostream>
#include <stdexcept>
#include <string>

#include "task.hpp"

int menu() {
  std::string userInputString = "";

  std::cout << "\n1. New Task\n";
  std::cout << "2. Complete Task\n";
  std::cout << "3. List Tasks\n";
  std::cout << "4. List All Tasks\n";
  std::cout << "5. Delete Task\n";
  std::cout << "6. Delete All Task\n";
  std::cout << "0. Exit\n\n";

  std::getline(std::cin, userInputString);

  return std::stoi(userInputString);
}

void dealWithUserInput(int userInput = 0) {
  switch (userInput) {
  case 1:
    newTask();
    break;
  case 2:
    completeTask();
    break;
  case 3:
    listATask();
    break;
  case 4:
    listAllTasks();
    break;
  case 5:
    deleteATask();
    break;
  case 6:
    deleteAllTask();
    break;
  default:
    throw std::invalid_argument("user input cannot be less than 0");
    break;
  }
}

int main() {
  int userInput = menu();

  try {
    dealWithUserInput(userInput);
  } catch (const std::invalid_argument &e) {
    std::cerr << e.what() << std::endl;
  }

  return 0;
}
