#pragma once

#include "Models.h"
#include "utils.h"
#include <string>
#include <vector>
#include <map>
#include <memory> 
#include<utility>

class FinanceManager {
public:
    FinanceManager();
    ~FinanceManager();
    // Методи управління даними
    void add_wallet(const std::string& name, double initial_balance);
    void add_category(const std::string& name);
    void deposit(int wallet_id, double amount, const std::string& source);
    void record_expense(int wallet_id, int category_id, double amount, const std::string& description);
    void edit_transaction(int transaction_id, double new_amount, const std::string& new_description);
    void delete_transaction(int transaction_id);
    void edit_wallet_name(int wallet_id, const std::string& new_name);
    void edit_category_name(int category_id, const std::string& new_name);

    // Методи генерації звітів та перегляду
   // void generate_expense_report(const std::string& period) const;
   // void generate_income_report(const std::string& period) const;
   // void generate_profit_loss_report(const std::string& period) const;
   // void generate_top_expenses(const std::string& period) const;
   // void generate_top_categories(const std::string& period) const;
    void view_balances() const;

    // НОВІ МЕТОДИ: Збереження звітів у файли
   // void save_expense_report_to_file(const std::string& period, const std::string& filename) const;
    void save_income_report_to_file(const std::string& period, const std::string& filename) const;
    void save_profit_loss_report_to_file(const std::string& period, const std::string& filename) const;
    void save_top_expenses_to_file(const std::string& period, const std::string& filename) const;
    void save_top_categories_to_file(const std::string& period, const std::string& filename) const;
    void save_balances_to_file(const std::string& filename) const;


    // Методи роботи з файлами та відображення даних
    void save_data() const;
    void show_all_transactions() const;
    void show_all_wallets() const;
    void show_all_categories() const;

    const std::vector<Wallet>& getWallets() const { return wallets; }
    const std::vector<Category>& getCategories() const { return categories; }

private:
    std::vector<Wallet> wallets;
    std::vector<Category> categories;
    std::vector<std::unique_ptr<Transaction>> transactions;
    int next_wallet_id = 1;
    int next_category_id = 1;
    int next_transaction_id = 1;
    const std::string WALLETS_FILE = "wallets.txt";
    const std::string CATEGORIES_FILE = "categories.txt";
    const std::string TRANSACTIONS_FILE = "transactions.txt";

    void load_data();
    void save_wallets() const;
    void load_wallets();
    void save_categories() const;
    void load_categories();
    void save_transactions() const;
    void load_transactions();
    Wallet* find_wallet(int id);
    const Wallet* find_wallet(int id) const;
    const Category* find_category(int id) const;
    Transaction* find_transaction(int id);
};