#include "TaskManager.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {

const std::string fileName = "tasks.txt";

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::ios_base::failure("Не удалось прочитать ввод.");
    }
    return line;
}

int readNumber(const std::string& prompt, int min, int max) {
    while (true) {
        std::istringstream input(readLine(prompt));
        int number;
        char extra;
        if (input >> number && !(input >> extra) && number >= min && number <= max) {
            return number;
        }
        std::cout << "Введите целое число от " << min << " до " << max << ".\n";
    }
}

std::string choose(const std::string& title, const std::vector<std::string>& options,
                   bool allowAll = false) {
    std::cout << title << '\n';
    for (std::size_t i = 0; i < options.size(); ++i) {
        std::cout << i + 1 << ". " << options[i] << '\n';
    }
    if (allowAll) {
        std::cout << "0. Все варианты\n";
    }
    int number = readNumber("Выбор: ", allowAll ? 0 : 1, static_cast<int>(options.size()));
    if (number == 0) {
        return "";
    }
    return options[number - 1];
}

void addTask(TaskManager& manager) {
    std::string name = readLine("Название задачи: ");
    if (name.find_first_not_of(" \t") == std::string::npos) {
        std::cout << "Введите название задачи.\n";
        return;
    }
    std::string priority = choose("Приоритет", priorities);
    manager.add(Task(name, priority));
    manager.save(fileName);
    std::cout << "Задача добавлена. Статус — Новая.\n";
}

void editTask(TaskManager& manager, int choice) {
    manager.print(std::cout);
    if (manager.size() == 0) {
        return;
    }
    int number = readNumber("Номер задачи (0 — назад): ", 0, manager.size());
    if (number == 0) {
        return;
    }

    Task& task = manager.get(number);
    switch (choice) {
        case 3:
            task.setStatus(choose("Новый статус", statuses));
            break;
        case 4:
            task.setPriority(choose("Новый приоритет", priorities));
            break;
        case 5:
            task.setName(readLine("Новое название: "));
            break;
        case 6:
            std::cout << "Удалить задачу «" << task.getName() << "»?\n";
            if (readNumber("1 — да, 0 — нет: ", 0, 1) == 0) {
                return;
            }
            manager.remove(number);
            break;
    }
    manager.save(fileName);
    std::cout << "Изменения сохранены.\n";
    manager.print(std::cout);
}

void filterTasks(const TaskManager& manager) {
    std::string priority = choose("Приоритет", priorities, true);
    std::string status = choose("Статус", statuses, true);
    manager.print(std::cout, priority, status);
}

void run(TaskManager& manager) {
    while (true) {
        std::cout << "\n=== Мои задачи ===\n"
                  << "Завершено: " << manager.completedCount() << " из " << manager.size()
                  << "\n1. Добавить задачу\n2. Показать все задачи\n"
                  << "3. Изменить статус\n4. Изменить приоритет\n"
                  << "5. Переименовать задачу\n6. Удалить задачу\n"
                  << "7. Отобрать по приоритету и статусу\n0. Выход\n";

        int choice = readNumber("Выбор: ", 0, 7);
        try {
            switch (choice) {
                case 0:
                    return;
                case 1:
                    addTask(manager);
                    break;
                case 2:
                    manager.print(std::cout);
                    break;
                case 7:
                    filterTasks(manager);
                    break;
                default:
                    editTask(manager, choice);
            }
        } catch (const std::invalid_argument& error) {
            std::cout << error.what() << '\n';
        }
    }
}

}

int main() {
    try {
        TaskManager manager;
        manager.load(fileName);
        run(manager);
    } catch (const std::ios_base::failure& error) {
        if (std::cin.eof()) {
            return 0;
        }
        std::cerr << error.what() << '\n';
        return 1;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// chcp 65001
// g++ -std=c++17 main.cpp Task.cpp TaskManager.cpp -o coursework.exe
// .\coursework.exe
// .\tests.exe