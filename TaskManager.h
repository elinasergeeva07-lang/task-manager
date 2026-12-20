#pragma once
#include "Task.h"
#include "StudyTask.h"
#include "WorkTask.h"
#include <vector>
#include <memory>

class TaskManager {
private:
    vector<unique_ptr<Task>> tasks;
    int nextId = 1;

    vector<string> splitString(const string& s, char delimiter);
    bool isIdTaken(int id) const;

public:
    void addTask(unique_ptr<Task> task);
    void removeTask(int id);
    void displayAll() const;
    void displayByStatus(Status s) const;
    void saveToFile(const string& filename);
    void loadFromFile(const string& filename);
    int getNextId();
};
