#include "Task.hpp"

#include <algorithm>
#include <stdexcept>

Task::Task(const std::string& name, const std::string& priority,
           const std::string& status) {
    setName(name);
    setPriority(priority);
    setStatus(status);
}

const std::string& Task::getName() const {
    return name;
}

const std::string& Task::getPriority() const {
    return priority;
}

const std::string& Task::getStatus() const {
    return status;
}

void Task::setName(const std::string& newName) {
    if (newName.find_first_not_of(" \t") == std::string::npos ||
        newName.find_first_of("\r\n") != std::string::npos) {
        throw std::invalid_argument("Введите название задачи в одну строку.");
    }
    name = newName;
}

void Task::setPriority(const std::string& newPriority) {
    if (std::find(priorities.begin(), priorities.end(), newPriority) == priorities.end()) {
        throw std::invalid_argument("Неизвестный приоритет.");
    }
    priority = newPriority;
}

void Task::setStatus(const std::string& newStatus) {
    if (std::find(statuses.begin(), statuses.end(), newStatus) == statuses.end()) {
        throw std::invalid_argument("Неизвестный статус.");
    }
    status = newStatus;
}
