#pragma once
#include "Task.h"

class StudyTask : public Task {
    string subject;
    string deadline;

public:
    StudyTask(int id, string t, string d, Priority p, Status s, string subj, string dl);

    string getType() const override;
    void display() const override;
    void saveToFile(ofstream& out) const override;
};