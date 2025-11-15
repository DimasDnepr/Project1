#include "InputValidator.h"
#include "Logger.h" // Використовується для логування помилок вводу
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace std; // Використовуємо простір імен std для спрощення коду

// Реалізація безпечного введення цілого числа
int InputValidator::get_valid_int(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) { // Перевірка, чи вдалося прочитати число
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищення буфера
            return value;
        }
        else {
            Logger::log(Logger::WARNING, "Некоректне введення цілого числа користувачем.");
            cerr << "Помилка введення. Будь ласка, введіть ціле число.\n";
            cin.clear(); // Скидання прапора помилки cin
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищення буфера
        }
    }
}

// Реалізація безпечного введення числа з плаваючою крапкою
double InputValidator::get_valid_double(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        else {
            Logger::log(Logger::WARNING, "Некоректне введення числа (double) користувачем.");
            cerr << "Помилка введення. Будь ласка, введіть число.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Реалізація введення непорожнього рядка
string InputValidator::get_non_empty_string(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value); // Читання рядка з пробілами
        if (!value.empty()) {
            return value;
        }
        else {
            Logger::log(Logger::WARNING, "Введення порожнього рядка користувачем.");
            cerr << "Помилка введення. Рядок не може бути порожнім.\n";
        }
    }
}