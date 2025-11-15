#include "Logger.h"
#include "utils.h" // Потрібен для time_to_string
#include <iostream>
#include <ctime>

using namespace std; // Використовуємо простір імен std

const string Logger::LOG_FILE = "app.log";
mutex Logger::log_mutex;

string Logger::level_to_string(LogLevel level) {
    switch (level) {
    case INFO: return "INFO";
    case WARNING: return "WARNING";
    case ERROR: return "ERROR";
    default: return "UNKNOWN";
    }
}

void Logger::log(LogLevel level, const string& message) {
    lock_guard<mutex> lock(log_mutex); // Захоплюємо м'ютекс перед записом

    ofstream file(LOG_FILE, ios_base::app); // Відкриваємо файл у режимі дозапису
    if (file.is_open()) {
        string timestamp = time_to_string(time(nullptr));
        file << "[" << timestamp << "] [" << level_to_string(level) << "]: " << message << endl;
        file.close();
    }
    else {
        cerr << "Помилка: Не вдалося відкрити файл логування." << endl;
    }
}