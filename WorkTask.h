#pragma once
#include "Task.h"

class WorkTask : public Task {
    string project;
    int hours;

public:
    WorkTask(int id, string t, string d, Priority p, Status s, string proj, int hrs);

    string getType() const override;
    void display() const override;
    void saveToFile(ofstream& out) const override;
};