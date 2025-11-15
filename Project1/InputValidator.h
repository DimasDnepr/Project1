#pragma once

#include <iostream>
#include <string>
#include <limits>
#include <vector>

class InputValidator {
public:
    // Статичні методи (можна викликати без створення об'єкта класу)
    static int get_valid_int(const std::string& prompt);
    static double get_valid_double(const std::string& prompt);
    static std::string get_non_empty_string(const std::string& prompt);

    // Шаблонний метод для перевірки існування ідентифікатора в будь-якому списку
    template<typename T>
    static bool exists_in(int id, const std::vector<T>& list) {
        for (const auto& item : list) {
            if (item.getId() == id) {
                return true;
            }
        }
        return false;
    }
};