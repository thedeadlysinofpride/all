#include "task.hpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <nlohmann/json_fwd.hpp>
#include <stdexcept>
#include <string>
#include <utility>

nlohmann::json db = nlohmann::json::object();

/// utilities
void loadDb() {
  std::ifstream ifs(DB_PATH);

  if (ifs) {
    try {
      ifs >> db;
    } catch (...) {
      db = nlohmann::json::object();
    }
  } else {
    db = nlohmann::json::object();
  }

  if (!db.is_object())
    db = nlohmann::json::object();
  if (!db.contains("last_id"))
    db["last_id"] = 0;
  if (!db.contains("tasks"))
    db["tasks"] = nlohmann::json::array();
}

void saveDb() {
  std::ofstream ofs(DB_PATH);
  ofs << db.dump(4);
}

int autoIncrementId() {
  if (!db.contains("last_id"))
    db["last_id"] = 0;

  int last = db.value("last_id", 0);
  last += 1;
  db["last_id"] = last;

  return last;
}

int autoDecrementId() {
  if (!db.contains("last_id"))
    db["last_id"] = 0;

  int last = db.value("last_id", 0);
  last -= 1;
  db["last_id"] = last;

  return last;
}

void resetIdBackToZero() {
  int last = db.value("last_id", 0);
  last = 0;
  db["last_id"] = last;
}

/// controllers
void newTask() {
  loadDb();

  std::string title, task, completed;
  std::string possibleAnswerForCompleted[2] = {"true", "false"};

  std::cout << "title: ";
  std::getline(std::cin, title);

  std::cout << "task: ";
  std::getline(std::cin, task);

  std::cout << "completed: ";
  std::cin >> completed;
  std::string lower;
  lower.reserve(completed.size());
  std::transform(
      completed.begin(), completed.end(), std::back_inserter(lower),
      [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
  completed = std::move(lower);

  bool boolCompleted = false;

  for (const auto &ans : possibleAnswerForCompleted) {
    if (ans == completed) {
      if (completed == "true") {
        boolCompleted = true;
      }
      break;
    } else {
      std::invalid_argument("completed key must be either true/false");
    }
  }

  int id = autoIncrementId();

  nlohmann::json item = {
      {"id", id},
      {"title", title},
      {"task", task},
      {"completed", boolCompleted},
  };

  db["tasks"].push_back(std::move(item));

  saveDb();

  std::cout << "saved\n";
}

void completeTask() {
  loadDb();

  int id;
  std::cout << "id: ";
  std::cin >> id;

  for (auto &task : db["tasks"]) {
    if (task["id"] == id) {
      task["completed"] = true;
      break;
    }
  }

  saveDb();
}

void listATask() {
  loadDb();

  int id;
  std::cout << "id: ";
  std::cin >> id;

  bool found = false;

  for (auto &task : db["tasks"]) {
    if (task["id"] == id) {
      std::cout << task.dump(4) << std::endl;
      found = true;
      break;
    }
  }

  if (!found)
    std::cout << "Task not found" << std::endl;
}

void listAllTasks() {
  loadDb();

  std::cout << db["tasks"].dump(4) << std::endl;
}

void deleteATask() {
  loadDb();

  int id;
  std::cout << "id: ";
  std::cin >> id;

  bool found = false;

  for (auto it = db["tasks"].begin(); it != db["tasks"].end(); ++it) {
    if ((*it)["id"] == id) {
      found = true;

      db["tasks"].erase(it);
      db["last_id"] = autoDecrementId();

      break;
    }
  }

  if (!found)
    std::cout << "Task not found" << std::endl;

  saveDb();
}

void deleteAllTask() {
  loadDb();

  for (auto &task : db["tasks"]) {
    db["tasks"].clear();
  }

  resetIdBackToZero();

  saveDb();
}
