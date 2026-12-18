#include "WorkTask.h"
#include <iostream>

WorkTask::WorkTask(int id, string t, string d, Priority p, Status s, string proj, int hrs)
    : Task(id, t, d, p, s), project(proj), hours(hrs) {}

string WorkTask::getType() const { return "Рабочая задача"; }

void WorkTask::display() const {
    cout << "[Рабочая] ID: " << id << " | " << title << "\n"
         << "  Проект: " << project << " | Часы: " << hours << "\n"
         << "  Приоритет: " << priorityToStr(priority) << " | Статус: " << statusToStr(status) << "\n\n";
}

void WorkTask::saveToFile(ofstream& out) const {
    out << "WORK|" << id << "|" << title << "|" << description << "|"
        << static_cast<int>(priority) << "|" << static_cast<int>(status) << "|"
        << project << "|" << hours << "\n";
}