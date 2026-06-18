#pragma once
#include "nlohmann/json.hpp"
#include <nlohmann/json_fwd.hpp>
#include <string>

extern nlohmann::json db;

#define DB_PATH "db.json"

struct Task {
  int id;
  std::string title;
  std::string task;
  bool completed;
};

void loadDb();
void saveDb();

int autoIncrementId();
void newTask();
void completeTask();
void listAllTasks();
void listATask();
void deleteAllTask();
void deleteATask();
