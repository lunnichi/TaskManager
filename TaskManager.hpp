#pragma once

#include "Task.hpp"

#include <ostream>

class TaskManager {
    std::vector<Task> tasks;

public:
    int size() const;
    int completedCount() const;
    void add(const Task& task);
    Task& get(int number);
    void remove(int number);

    void print(std::ostream& output, const std::string& priority = "",
               const std::string& status = "") const;

    void load(const std::string& path);
    void save(const std::string& path) const;
};
