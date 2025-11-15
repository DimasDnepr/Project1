#pragma once

#include <string>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <vector>
#include <utility>

// Конвертує time_t у відформатований рядок YYYY-MM-DD HH:MM:SS
inline std::string time_to_string(const std::time_t& t) {
    std::tm local_time{};
#ifdef _WIN32
    localtime_s(&local_time, &t);
#else
    localtime_r(&t, &local_time);
#endif
    std::stringstream ss;
    ss << std::put_time(&local_time, "%Y-%m-%d %H:%M:%S"); 
    return ss.str();
}

// Перевіряє, чи знаходиться дата транзакції у вказаному діапазоні дат
inline bool is_in_period(const std::string& expense_date, const std::string& start_date, const std::string& end_date) {
    return (expense_date >= start_date && expense_date <= end_date);
}

// Повертає початкову та кінцеву дату для періоду (день, тиждень, місяць)
inline std::pair<std::string, std::string> get_date_range(const std::string& period) {
    std::time_t now = std::time(nullptr);
    std::tm local_time{};
#ifdef _WIN32
    localtime_s(&local_time, &now);
#else
    localtime_r(&now, &local_time);
#endif
    
    std::string start_date, end_date;

    if (period == "day") {
        start_date = end_date = time_to_string(now).substr(0, 10);
    } else if (period == "week") {
        local_time.tm_mday -= local_time.tm_wday;
        std::time_t start_time = std::mktime(&local_time);
        start_date = time_to_string(start_time).substr(0, 10);
        local_time.tm_mday += 6;
        std::time_t end_time = std::mktime(&local_time);
        end_date = time_to_string(end_time).substr(0, 10);
    } else if (period == "month") {
        local_time.tm_mday = 1;
        std::time_t start_time = std::mktime(&local_time);
        start_date = time_to_string(start_time).substr(0, 10);
        local_time.tm_mon++;
        local_time.tm_mday = 0;
        std::time_t end_time = std::mktime(&local_time);
        end_date = time_to_string(end_time).substr(0, 10);
    } else {
        start_date = end_date = "";
    }
    return {start_date, end_date};
}