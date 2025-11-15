#pragma once
#include "Models.h"
#include <string>
#include <iostream>

// (Класи Transaction, Expense, Income залишаються без змін)
// Базовий клас для транзакцій (використовується для наслідування та поліморфізму)
class Transaction {
protected:
    // Приховані поля (інкапсуляція), доступні лише в межах класу та його нащадків
    int id;
    int wallet_id;
    double amount;
    std::string date;

public:
    Transaction() = default;
    Transaction(int id, int wallet_id, double amount, const std::string& date)
        : id(id), wallet_id(wallet_id), amount(amount), date(date) {
    }

    // Віртуальний деструктор. Важливий для коректного видалення об'єктів
    // через покажчик на базовий клас (поліморфізм).
    virtual ~Transaction() = default;

    // Чисто віртуальна функція (abstract method). Робить клас Transaction абстрактним.
    // Кожен клас-нащадок зобов'язаний надати свою реалізацію цього методу.
    virtual void print() const = 0;

    // Публічні методи (геттери) для контрольованого доступу до приватних даних
    int getId() const { return id; }
    int getWalletId() const { return wallet_id; }
    double getAmount() const { return amount; }
    std::string getDate() const { return date; }
    // Публічний метод (сеттер) для зміни суми
    void setAmount(double new_amount) { amount = new_amount; }
};

// Клас, що представляє витрату (успадковує від Transaction)
class Expense : public Transaction {
private:
    int category_id;
    std::string description;

public:
    Expense() = default;
    Expense(int id, int wallet_id, int category_id, double amount, const std::string& date, const std::string& description)
        : Transaction(id, wallet_id, amount, date), category_id(category_id), description(description) {
    }

    // Перевизначення (override) віртуального методу print() для конкретної реалізації виводу
    void print() const override;

    // Геттери та сеттер, специфічні для витрат
    int getCategoryId() const { return category_id; }
    std::string getDescription() const { return description; }
    void setDescription(const std::string& new_description) { description = new_description; }
};

// Клас, що представляє дохід (успадковує від Transaction)
class Income : public Transaction {
private:
    std::string source; // Специфічне поле для джерела доходу

public:
    Income() = default;
    Income(int id, int wallet_id, double amount, const std::string& date, const std::string& source)
        : Transaction(id, wallet_id, amount, date), source(source) {
    }

    // Перевизначення методу print() для виводу інформації про дохід
    void print() const override;
    std::string getSource() const { return source; }
};

// Клас, що представляє гаманець (використовує інкапсуляцію)
class Wallet {
private:
    int id;
    std::string name;
    double balance; // Поле type видалено

public:
    Wallet() = default;
    Wallet(int id, const std::string& name, double balance) // Оновлено конструктор
        : id(id), name(name), balance(balance) {
    }

    int getId() const { return id; }
    std::string getName() const { return name; }
    double getBalance() const { return balance; }
    void setBalance(double new_balance) { balance = new_balance; }
    void setName(const std::string& new_name) { name = new_name; }
};


// (Клас Category залишається без змін)
// Клас, що представляє категорію (використовує інкапсуляцію)
class Category {
private:
    // Приватні поля
    int id; std::string name;

public:
    Category() = default;
    Category(int id, const std::string& name)
        : id(id), name(name) {
    }

    // Публічні геттери та сеттер
    int getId() const { return id; }
    std::string getName() const { return name; }
    void setName(const std::string& new_name) { name = new_name; }
};
