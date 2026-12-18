#pragma once
#include <string>
#include <fstream>

using namespace std;

enum class Priority { LOW = 1, MEDIUM = 2, HIGH = 3, CRITICAL = 4 };
enum class Status { TODO = 1, IN_PROGRESS = 2, DONE = 3 };

string priorityToStr(Priority p);
string statusToStr(Status s);
Priority strToPriority(int val);
Status strToStatus(int val);

class Task {
protected:
    int id;
    string title;
    string description;
    Priority priority;
    Status status;

public:
    Task(int id, string t, string d, Priority p, Status s);
    virtual ~Task() = default;

    virtual string getType() const = 0;
    virtual void display() const = 0;
    virtual void saveToFile(ofstream& out) const = 0;

    int getId() const;
    void setStatus(Status s);
    Status getStatus() const;
    Priority getPriority() const;
};