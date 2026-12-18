#include "TaskManager.hpp"

#include <gtest/gtest.h>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <stdexcept>

TEST(TaskTest, NewTask) {
    Task task("Написать отчёт", "Высокий");
    EXPECT_EQ(task.getName(), "Написать отчёт");
    EXPECT_EQ(task.getPriority(), "Высокий");
    EXPECT_EQ(task.getStatus(), "Новая");
}

TEST(TaskTest, RejectsEmptyName) {
    EXPECT_THROW(Task("", "Средний"), std::invalid_argument);
    EXPECT_THROW(Task("   \t", "Низкий"), std::invalid_argument);
}

TEST(TaskTest, RejectsSeveralLines) {
    EXPECT_THROW(Task("Раз\nдва", "Средний"), std::invalid_argument);
}

TEST(TaskTest, ChangesStatus) {
    Task task("Код", "Низкий");
    for (const std::string& status : statuses) {
        task.setStatus(status);
        EXPECT_EQ(task.getStatus(), status);
    }
    EXPECT_EQ(task.getPriority(), "Низкий");
}

TEST(TaskTest, ChangesNameAndPriority) {
    Task task("Код", "Высокий", "В процессе");
    task.setPriority("Средний");
    task.setName("Тесты");
    EXPECT_EQ(task.getName(), "Тесты");
    EXPECT_EQ(task.getPriority(), "Средний");
    EXPECT_EQ(task.getStatus(), "В процессе");
}

TEST(TaskTest, RejectsInvalidChanges) {
    Task task("Отчёт", "Высокий");
    EXPECT_THROW(task.setStatus("Почти"), std::invalid_argument);
    EXPECT_THROW(task.setPriority("Срочный"), std::invalid_argument);
    EXPECT_THROW(task.setName(" "), std::invalid_argument);
    EXPECT_EQ(task.getStatus(), "Новая");
    EXPECT_EQ(task.getPriority(), "Высокий");
    EXPECT_EQ(task.getName(), "Отчёт");
}

TEST(ManagerTest, EmptyList) {
    TaskManager manager;
    std::ostringstream output;
    manager.print(output);
    EXPECT_EQ(manager.size(), 0);
    EXPECT_EQ(manager.completedCount(), 0);
    EXPECT_EQ(output.str(), "Список задач пуст.\n");
}

TEST(ManagerTest, SameNamesAreIndependent) {
    TaskManager manager;
    manager.add(Task("Отчёт", "Низкий"));
    manager.add(Task("Отчёт", "Низкий"));
    manager.get(2).setStatus("В процессе");
    EXPECT_EQ(manager.get(1).getStatus(), "Новая");
    EXPECT_EQ(manager.get(2).getStatus(), "В процессе");
}

TEST(ManagerTest, ChecksTaskNumber) {
    TaskManager manager;
    manager.add(Task("Отчёт", "Средний"));
    EXPECT_THROW(manager.get(0), std::out_of_range);
    EXPECT_THROW(manager.get(2), std::out_of_range);
    EXPECT_THROW(manager.remove(-1), std::out_of_range);
    EXPECT_THROW(manager.remove(2), std::out_of_range);
    EXPECT_EQ(manager.size(), 1);
}

TEST(ManagerTest, RemovesAndRenumbers) {
    TaskManager manager;
    manager.add(Task("Код", "Низкий"));
    manager.add(Task("Тесты", "Средний"));
    manager.remove(1);
    ASSERT_EQ(manager.size(), 1);
    EXPECT_EQ(manager.get(1).getName(), "Тесты");
}

TEST(ManagerTest, CountsCompletedAndReopened) {
    TaskManager manager;
    manager.add(Task("Код", "Высокий", "Завершена"));
    manager.add(Task("Тесты", "Средний", "Отложена"));
    EXPECT_EQ(manager.completedCount(), 1);
    manager.get(1).setStatus("В процессе");
    EXPECT_EQ(manager.completedCount(), 0);
}

TEST(ManagerTest, FiltersByPriority) {
    TaskManager manager;
    manager.add(Task("Код", "Низкий"));
    manager.add(Task("Тесты", "Высокий"));
    std::ostringstream output;
    manager.print(output, "Высокий");
    EXPECT_EQ(output.str(), "2. Тесты | Высокий | Новая\n");
}

TEST(ManagerTest, FiltersByStatus) {
    TaskManager manager;
    manager.add(Task("Код", "Низкий", "Отложена"));
    manager.add(Task("Тесты", "Высокий"));
    std::ostringstream output;
    manager.print(output, "", "Отложена");
    EXPECT_EQ(output.str(), "1. Код | Низкий | Отложена\n");
}

TEST(ManagerTest, CombinesFilters) {
    TaskManager manager;
    manager.add(Task("Код", "Высокий", "Завершена"));
    manager.add(Task("Тесты", "Высокий", "В процессе"));
    manager.add(Task("План", "Низкий", "В процессе"));
    std::ostringstream output;
    manager.print(output, "Высокий", "В процессе");
    EXPECT_EQ(output.str(), "2. Тесты | Высокий | В процессе\n");
    EXPECT_EQ(manager.size(), 3);
}

TEST(ManagerTest, NoMatches) {
    TaskManager manager;
    manager.add(Task("План", "Низкий"));
    std::ostringstream output;
    manager.print(output, "Средний");
    EXPECT_EQ(output.str(), "Подходящих задач нет.\n");
}

class FileTest : public testing::Test {
protected:
    std::string path = "test_" + std::to_string(
        std::chrono::steady_clock::now().time_since_epoch().count()) + ".txt";

    void TearDown() override {
        std::remove(path.c_str());
        std::remove((path + ".tmp").c_str());
    }
};

TEST_F(FileTest, MissingFileStartsEmpty) {
    TaskManager manager;
    manager.load(path);
    EXPECT_EQ(manager.size(), 0);
}

TEST_F(FileTest, SavesAndLoads) {
    TaskManager manager;
    manager.add(Task("Код | отчёт", "Высокий", "Только начата"));
    manager.add(Task("План", "Средний", "В процессе"));
    manager.save(path);

    TaskManager restored;
    restored.load(path);
    ASSERT_EQ(restored.size(), 2);
    EXPECT_EQ(restored.get(1).getName(), "Код | отчёт");
    EXPECT_EQ(restored.get(1).getPriority(), "Высокий");
    EXPECT_EQ(restored.get(1).getStatus(), "Только начата");
    EXPECT_EQ(restored.get(2).getName(), "План");
}

TEST_F(FileTest, SavesAfterChanges) {
    TaskManager manager;
    manager.add(Task("Отчёт", "Высокий"));
    manager.save(path);
    manager.get(1).setStatus("Завершена");
    manager.save(path);
    manager.load(path);
    EXPECT_EQ(manager.size(), 1);
    EXPECT_EQ(manager.completedCount(), 1);
}

TEST_F(FileTest, SavesEmptyList) {
    TaskManager manager;
    manager.add(Task("Задача", "Средний"));
    manager.save(path);
    manager.remove(1);
    manager.save(path);
    manager.load(path);
    EXPECT_EQ(manager.size(), 0);
}

TEST_F(FileTest, BadLineKeepsPreviousList) {
    std::ofstream file(path);
    file << "Высокий|Новая|Код\nНеверная запись\n";
    file.close();

    TaskManager manager;
    manager.add(Task("План", "Средний"));
    EXPECT_THROW(manager.load(path), std::runtime_error);
    ASSERT_EQ(manager.size(), 1);
    EXPECT_EQ(manager.get(1).getName(), "План");
}
