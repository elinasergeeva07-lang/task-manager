#include "TaskManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

vector<string> TaskManager::splitString(const string& s, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(s);
    while (getline(tokenStream, token, delimiter)) tokens.push_back(token);
    return tokens;
}

bool TaskManager::isIdTaken(int id) const {
    for (const auto& task : tasks) {
        if (task->getId() == id) return true;
    }
    return false;
}

void TaskManager::addTask(unique_ptr<Task> task) {
    tasks.push_back(move(task));
}

void TaskManager::removeTask(int id) {
    tasks.erase(remove_if(tasks.begin(), tasks.end(),
        [id](const unique_ptr<Task>& t) { return t->getId() == id; }), tasks.end());
}

void TaskManager::displayAll() const {
    if (tasks.empty()) { cout << "Список задач пуст.\n\n"; return; }
    cout << "\n--- Список задач ---\n";
    for (const auto& task : tasks) task->display();
}

void TaskManager::displayByStatus(Status s) const {
    cout << "\n--- Задачи со статусом: " << statusToStr(s) << " ---\n";
    bool found = false;
    for (const auto& task : tasks) {
        if (task->getStatus() == s) { task->display(); found = true; }
    }
    if (!found) cout << "Задач с таким статусом не найдено.\n\n";
}

void TaskManager::saveToFile(const string& filename) {
    ofstream out(filename);
    if (!out) { cout << "Ошибка сохранения!\n"; return; }
    for (const auto& task : tasks) task->saveToFile(out);
    cout << "Задачи сохранены в " << filename << "\n\n";
}

void TaskManager::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in) { cout << "Файл не найден, начинаем с пустого списка.\n\n"; return; }

    tasks.clear();
    nextId = 1;

    string line;
    while (getline(in, line)) {
        vector<string> data = splitString(line, '|');
        if (data.size() < 6) continue;

        int id = stoi(data[1]);
        string title = data[2];
        string desc = data[3];
        Priority p = strToPriority(stoi(data[4]));
        Status s = strToStatus(stoi(data[5]));

        if (isIdTaken(id)) {
            id = getNextId();
        } else {
            if (id >= nextId) nextId = id + 1;
        }

        if (data[0] == "STUDY" && data.size() >= 8) {
            addTask(make_unique<StudyTask>(id, title, desc, p, s, data[6], data[7]));
        } else if (data[0] == "WORK" && data.size() >= 8) {
            addTask(make_unique<WorkTask>(id, title, desc, p, s, data[6], stoi(data[7])));
        }
    }
    cout << "Задачи загружены из " << filename << "\n\n";
}

int TaskManager::getNextId() { return nextId++; }
