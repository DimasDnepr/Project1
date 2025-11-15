#pragma once

#include <string>
#include <fstream>
#include <mutex>

class Logger {
public:
    enum LogLevel { INFO, WARNING, ERROR }; // Рівні важливості логів

    // Статичний метод для запису повідомлення в лог
    static void log(LogLevel level, const std::string& message);

private:
    static const std::string LOG_FILE; // Ім'я файлу логів
    static std::mutex log_mutex; // М'ютекс для безпеки багатопотокового запису
    static std::string level_to_string(LogLevel level); // Допоміжна функція
};