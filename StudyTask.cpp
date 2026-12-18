#include "StudyTask.h"
#include <iostream>

StudyTask::StudyTask(int id, string t, string d, Priority p, Status s, string subj, string dl)
    : Task(id, t, d, p, s), subject(subj), deadline(dl) {}

string StudyTask::getType() const { return "Учебная задача"; }

void StudyTask::display() const {
    cout << "[Учебная] ID: " << id << " | " << title << "\n"
         << "  Предмет: " << subject << " | Дедлайн: " << deadline << "\n"
         << "  Приоритет: " << priorityToStr(priority) << " | Статус: " << statusToStr(status) << "\n\n";
}

void StudyTask::saveToFile(ofstream& out) const {
    out << "STUDY|" << id << "|" << title << "|" << description << "|"
        << static_cast<int>(priority) << "|" << static_cast<int>(status) << "|"
        << subject << "|" << deadline << "\n";
}