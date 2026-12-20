#include "DateHelper.h"
#include <iostream>
#include <regex>

string parseDeadline(const string& input) {
    // Приводим к нижнему регистру для удобства
    string lower = input;
    for (char& c : lower) c = tolower(c);
    
    // Убираем лишние пробелы
    while (lower.find("  ") != string::npos) {
        lower.replace(lower.find("  "), 2, " ");
    }
    
    time_t now = time(0);
    tm* currentTime = localtime(&now);
    
    // "завтра"
    if (lower == "завтра") {
        currentTime->tm_mday += 1;
        mktime(currentTime);
        char buffer[11];
        strftime(buffer, sizeof(buffer), "%d.%m.%Y", currentTime);
        return string(buffer);
    }
    
    // "послезавтра"
    if (lower == "послезавтра") {
        currentTime->tm_mday += 2;
        mktime(currentTime);
        char buffer[11];
        strftime(buffer, sizeof(buffer), "%d.%m.%Y", currentTime);
        return string(buffer);
    }
    
    // "через N дней" или "через N день" или "через N дня"
    regex daysRegex("через\\s+(\\d+)\\s+дн");
    smatch match;
    if (regex_search(lower, match, daysRegex)) {
        int days = stoi(match[1].str());
        currentTime->tm_mday += days;
        mktime(currentTime);
        char buffer[11];
        strftime(buffer, sizeof(buffer), "%d.%m.%Y", currentTime);
        return string(buffer);
    }
    
    // "через неделю"
    if (lower == "через неделю" || lower == "через 1 неделю") {
        currentTime->tm_mday += 7;
        mktime(currentTime);
        char buffer[11];
        strftime(buffer, sizeof(buffer), "%d.%m.%Y", currentTime);
        return string(buffer);
    }
    
    // "через 2 недели", "через 3 недели"
    regex weeksRegex("через\\s+(\\d+)\\s+недел");
    if (regex_search(lower, match, weeksRegex)) {
        int weeks = stoi(match[1].str());
        currentTime->tm_mday += weeks * 7;
        mktime(currentTime);
        char buffer[11];
        strftime(buffer, sizeof(buffer), "%d.%m.%Y", currentTime);
        return string(buffer);
    }
    
    // "сегодня"
    if (lower == "сегодня") {
        char buffer[11];
        strftime(buffer, sizeof(buffer), "%d.%m.%Y", currentTime);
        return string(buffer);
    }
    
    // Если ничего не подошло — возвращаем как есть (пользователь ввёл дату сам)
    return input;
}