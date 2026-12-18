#include "Task.h"
#include <iostream>

string priorityToStr(Priority p) {
    switch (p) {
        case Priority::LOW: return "Низкий";
        case Priority::MEDIUM: return "Средний";
        case Priority::HIGH: return "Высокий";
        case Priority::CRITICAL: return "Критический";
        default: return "Неизвестно";
    }
}

string statusToStr(Status s) {
    switch (s) {
        case Status::TODO: return "К выполнению";
        case Status::IN_PROGRESS: return "В процессе";
        case Status::DONE: return "Выполнено";
        default: return "Неизвестно";
    }
}

Priority strToPriority(int val) { return static_cast<Priority>(val); }
Status strToStatus(int val) { return static_cast<Status>(val); }

Task::Task(int id, string t, string d, Priority p, Status s)
    : id(id), title(t), description(d), priority(p), status(s) {}

int Task::getId() const { return id; }
void Task::setStatus(Status s) { status = s; }
Status Task::getStatus() const { return status; }
Priority Task::getPriority() const { return priority; }