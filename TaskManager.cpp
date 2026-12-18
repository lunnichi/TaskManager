#include "TaskManager.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

int TaskManager::size() const {
    return static_cast<int>(tasks.size());
}

int TaskManager::completedCount() const {
    int count = 0;
    for (const Task& task : tasks) {
        if (task.getStatus() == "Завершена") {
            ++count;
        }
    }
    return count;
}

void TaskManager::add(const Task& task) {
    tasks.push_back(task);
}

Task& TaskManager::get(int number) {
    if (number < 1 || number > size()) {
        throw std::out_of_range("Задачи с таким номером нет.");
    }
    return tasks[number - 1];
}

void TaskManager::remove(int number) {
    if (number < 1 || number > size()) {
        throw std::out_of_range("Задачи с таким номером нет.");
    }
    tasks.erase(tasks.begin() + (number - 1));
}

void TaskManager::print(std::ostream& output, const std::string& priority,
                        const std::string& status) const {
    if (tasks.empty()) {
        output << "Список задач пуст.\n";
        return;
    }

    bool found = false;
    for (int i = 0; i < size(); ++i) {
        const Task& task = tasks[i];
        if (!priority.empty() && task.getPriority() != priority) {
            continue;
        }
        if (!status.empty() && task.getStatus() != status) {
            continue;
        }
        output << i + 1 << ". " << task.getName() << " | "
               << task.getPriority() << " | " << task.getStatus() << '\n';
        found = true;
    }
    if (!found) {
        output << "Подходящих задач нет.\n";
    }
}

void TaskManager::load(const std::string& path) {
    std::vector<Task> loaded;
    if (std::filesystem::exists(path)) {
        std::ifstream file(path);
        if (!file) {
            throw std::runtime_error("Не удалось открыть файл " + path);
        }

        std::string line;
        int lineNumber = 0;
        while (std::getline(file, line)) {
            ++lineNumber;
            std::istringstream input(line);
            std::string priority, status, name;
            std::getline(input, priority, '|');
            std::getline(input, status, '|');
            std::getline(input, name);
            try {
                loaded.emplace_back(name, priority, status);
            } catch (const std::invalid_argument& error) {
                throw std::runtime_error("Ошибка в строке " + std::to_string(lineNumber)
                                         + " файла " + path + ". " + error.what());
            }
        }
        if (file.bad()) {
            throw std::runtime_error("Ошибка чтения файла " + path);
        }
    }
    tasks.swap(loaded);
}

void TaskManager::save(const std::string& path) const {
    const std::string temp = path + ".tmp";
    std::ofstream file(temp);
    for (const Task& task : tasks) {
        file << task.getPriority() << '|' << task.getStatus() << '|'
             << task.getName() << '\n';
    }
    file.close();
    if (!file) {
        throw std::runtime_error("Не удалось записать файл " + temp);
    }

    std::error_code error;
    std::filesystem::rename(temp, path, error);
    if (error) {
        throw std::runtime_error("Не удалось заменить файл " + path);
    }
}
