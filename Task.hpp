#pragma once

#include <string>
#include <vector>

inline const std::vector<std::string> priorities = {
    "Низкий", "Средний", "Высокий"
};

inline const std::vector<std::string> statuses = {
    "Новая", "Только начата", "В процессе", "Отложена", "Завершена"
};

class Task {
    std::string name;
    std::string priority;
    std::string status;

public:
    Task(const std::string& name, const std::string& priority,
         const std::string& status = "Новая");

    const std::string& getName() const;
    const std::string& getPriority() const;
    const std::string& getStatus() const;

    void setName(const std::string& newName);
    void setPriority(const std::string& newPriority);
    void setStatus(const std::string& newStatus);
};
