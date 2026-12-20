#include "TaskManager.h"
#include "DateHelper.h"
#include <iostream>
#include <limits>

using namespace std;

void showMenu() {
    cout << "1. Добавить учебную задачу\n"
         << "2. Добавить рабочую задачу\n"
         << "3. Показать все задачи\n"
         << "4. Показать задачи по статусу\n"
         << "5. Удалить задачу по ID\n"
         << "6. Сохранить в файл\n"
         << "7. Загрузить из файла\n"
         << "0. Выход\n"
         << "Выберите действие: ";
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    TaskManager manager;
    int choice;

    while (true) {
        showMenu();
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 0) break;

        if (choice == 1 || choice == 2) {
            string title, desc;
            int pVal, sVal;
            cout << "Название: "; getline(cin, title);
            cout << "Описание: "; getline(cin, desc);
            cout << "Приоритет (1-Низкий, 2-Средний, 3-Высокий, 4-Критический): "; cin >> pVal;
            cout << "Статус (1-К выполнению, 2-В процессе, 3-Выполнено): "; cin >> sVal;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            int id = manager.getNextId();
            Priority p = strToPriority(pVal);
            Status s = strToStatus(sVal);

            if (choice == 1) {
                string subj, dl;
                cout << "Предмет: "; getline(cin, subj);
                cout << "Дедлайн (можно написать 'завтра', 'через 3 дня', 'через неделю'): "; 
                getline(cin, dl);
                dl = parseDeadline(dl);
                cout << "Дедлайн установлен: " << dl << "\n";
                manager.addTask(make_unique<StudyTask>(id, title, desc, p, s, subj, dl));
            } else {
                string proj; int hrs;
                cout << "Проект: "; getline(cin, proj);
                cout << "Оценка в часах: "; cin >> hrs;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                manager.addTask(make_unique<WorkTask>(id, title, desc, p, s, proj, hrs));
            }
            cout << "Задача добавлена!\n\n";
        }
        else if (choice == 3) manager.displayAll();
        else if (choice == 4) {
            int sVal;
            cout << "Статус (1-К выполнению, 2-В процессе, 3-Выполнено): "; cin >> sVal;
            manager.displayByStatus(strToStatus(sVal));
        }
        else if (choice == 5) {
            int id; cout << "Введите ID задачи: "; cin >> id;
            manager.removeTask(id);
            cout << "Задача удалена (если существовала).\n\n";
        }
        else if (choice == 6) manager.saveToFile("tasks.txt");
        else if (choice == 7) manager.loadFromFile("tasks.txt");
        else cout << "Неверный ввод!\n\n";
    }
    return 0;
}
