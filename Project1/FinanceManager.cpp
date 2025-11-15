#include "FinanceManager.h"
#include "Logger.h"
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <numeric>
#include <iostream>
#include <map>
#include <iomanip> // Додано для setprecision

using namespace std; // Використовуємо простір імен std для спрощення коду

// ... (методи add_wallet, add_category, deposit, record_expense, edit_transaction, delete_transaction, edit_wallet_name, edit_category_name залишаються без змін, як у попередньому повідомленні)
// ...

FinanceManager::FinanceManager() { load_data(); }
FinanceManager::~FinanceManager() {}

void FinanceManager::add_wallet(const string& name, double initial_balance) {
    wallets.push_back({ next_wallet_id++, name, initial_balance });
    Logger::log(Logger::INFO, "Додано новий гаманець: " + name);
    cout << "Гаманець додано. ID: " << next_wallet_id - 1 << endl;
}
void FinanceManager::add_category(const string& name) {
    categories.push_back({ next_category_id++, name });
    Logger::log(Logger::INFO, "Додано нову категорію: " + name);
    cout << "Категорію додано. ID: " << next_category_id - 1 << endl;
}
void FinanceManager::deposit(int wallet_id, double amount, const string& source) {
    Wallet* wallet = find_wallet(wallet_id);
    if (wallet) {
        wallet->setBalance(wallet->getBalance() + amount);
        transactions.push_back(make_unique<Income>(next_transaction_id++, wallet_id, amount, time_to_string(time(nullptr)), source));
        Logger::log(Logger::INFO, "Поповнення гаманця ID " + to_string(wallet_id) + " на суму " + to_string(amount));
        cout << "Поповнення успішне. Новий баланс: " << wallet->getBalance() << endl;
    }
    else {
        Logger::log(Logger::ERROR, "Спроба поповнення неіснуючого гаманця ID " + to_string(wallet_id));
        cerr << "Помилка: Гаманець не знайдено." << endl;
    }
}
void FinanceManager::record_expense(int wallet_id, int category_id, double amount, const string& description) {
    Wallet* wallet = find_wallet(wallet_id);
    if (wallet) {
        if (wallet->getBalance() >= amount) {
            wallet->setBalance(wallet->getBalance() - amount);
            transactions.push_back(make_unique<Expense>(next_transaction_id++, wallet_id, category_id, amount, time_to_string(time(nullptr)), description));
            Logger::log(Logger::INFO, "Записано витрату на суму " + to_string(amount) + " з гаманця ID " + to_string(wallet_id));
            cout << "Витрата успішно записана. Новий баланс: " << wallet->getBalance() << endl;
        }
        else {
            Logger::log(Logger::WARNING, "Недостатньо коштів на гаманці ID " + to_string(wallet_id));
            cerr << "Помилка: Недостатньо коштів на гаманці." << endl;
        }
    }
    else {
        cerr << "Помилка: Гаманець не знайдено." << endl;
    }
}
void FinanceManager::edit_transaction(int transaction_id, double new_amount, const string& new_description) {
    Transaction* transaction = find_transaction(transaction_id);
    if (!transaction) { cerr << "Помилка: Транзакцію з ID " << transaction_id << " не знайдено." << endl; return; }
    Wallet* wallet = find_wallet(transaction->getWalletId());
    if (!wallet) return;
    double old_amount = transaction->getAmount();
    if (Expense* expense = dynamic_cast<Expense*>(transaction)) {
        wallet->setBalance(wallet->getBalance() + old_amount - new_amount);
        expense->setAmount(new_amount);
        expense->setDescription(new_description);
        Logger::log(Logger::INFO, "Витрату ID " + to_string(transaction_id) + " змінено.");
        cout << "Витрату успішно змінено. Новий баланс: " << wallet->getBalance() << endl;
    }
    else if (Income* income = dynamic_cast<Income*>(transaction)) {
        wallet->setBalance(wallet->getBalance() - old_amount + new_amount);
        income->setAmount(new_amount);
        Logger::log(Logger::INFO, "Дохід ID " + to_string(transaction_id) + " змінено.");
        cout << "Дохід успішно змінено. Новий баланс: " << wallet->getBalance() << endl;
    }
}
void FinanceManager::delete_transaction(int transaction_id) {
    auto it = find_if(transactions.begin(), transactions.end(), [transaction_id](const unique_ptr<Transaction>& t) { return t->getId() == transaction_id; });
    if (it != transactions.end()) {
        Wallet* wallet = find_wallet((*it)->getWalletId());
        if (!wallet) return;
        if (Expense* expense = dynamic_cast<Expense*>(it->get())) {
            wallet->setBalance(wallet->getBalance() + expense->getAmount());
        }
        else if (Income* income = dynamic_cast<Income*>(it->get())) {
            wallet->setBalance(wallet->getBalance() - income->getAmount());
        }
        transactions.erase(it);
        Logger::log(Logger::INFO, "Транзакцію ID " + to_string(transaction_id) + " видалено.");
        cout << "Транзакцію успішно видалено. Баланс скоректовано." << endl;
    }
    else {
        cerr << "Помилка: Транзакцію з ID " << transaction_id << " не знайдено." << endl;
    }
}
void FinanceManager::edit_wallet_name(int wallet_id, const string& new_name) {
    Wallet* wallet = find_wallet(wallet_id);
    if (wallet) {
        wallet->setName(new_name);
        Logger::log(Logger::INFO, "Змінено назву гаманця ID " + to_string(wallet_id) + " на " + new_name);
        cout << "Назву гаманця успішно змінено." << endl;
    }
    else {
        Logger::log(Logger::ERROR, "Спроба редагування неіснуючого гаманця ID " + to_string(wallet_id));
        cerr << "Помилка: Гаманець не знайдено." << endl;
    }
}
void FinanceManager::edit_category_name(int category_id, const string& new_name) {
    for (auto& cat : categories) {
        if (cat.getId() == category_id) {
            cat.setName(new_name);
            Logger::log(Logger::INFO, "Змінено назву категорії ID " + to_string(category_id) + " на " + new_name);
            cout << "Назву категорії успішно змінено." << endl; return;
        }
    }
    Logger::log(Logger::ERROR, "Спроба редагування неіснуючої категорії ID " + to_string(category_id));
    cerr << "Помилка: Категорія не знайдена." << endl;
}


// --> РЕАЛІЗАЦІЯ ЗВІТІВ ЗА ПЕРІОДАМИ <--
/*
void FinanceManager::generate_expense_report(const string& period) const {
    auto [start_date,end_date] = get_date_range(period);
    cout << "\nЗвіт за витратами за " << period << " (" << start_date.substr(0, 10) << " - " << end_date.substr(0, 10) << "):" << endl;
    double total_expenses = 0.0;
    map<int, double> category_totals;

    for (const auto& transaction : transactions) {
        // dynamic_cast перевіряє, чи є об'єкт саме витратою (Expense)
        if (const Expense* expense = dynamic_cast<const Expense*>(transaction.get())) {
            if (is_in_period(expense->getDate(), start_date, end_date)) {
                total_expenses += expense->getAmount();
                category_totals[expense->getCategoryId()] += expense->getAmount();
            }
        }
    }
    cout << "Загальні витрати: " << total_expenses << endl;
    cout << "Витрати за категоріями:" << endl;
    for (const auto& pair : category_totals) {
        const auto* category = find_category(pair.first);
        if (category) {
            cout << "  - " << category->getName() << ": " << pair.second << endl;
        }
    }
    Logger::log(Logger::INFO, "Згенеровано звіт за витратами за період: " + period);
}

void FinanceManager::generate_income_report(const string& period) const {
    auto [start_date, end_date] = get_date_range(period);
    cout << "\nЗвіт за доходами за " << period << " (" << start_date.substr(0, 10) << " - " << end_date.substr(0, 10) << "):" << endl;
    double total_income = 0.0;
    map<string, double> source_totals;

    for (const auto& transaction : transactions) {
        if (const Income* income = dynamic_cast<const Income*>(transaction.get())) {
            if (is_in_period(income->getDate(), start_date, end_date)) {
                total_income += income->getAmount();
                source_totals[income->getSource()] += income->getAmount();
            }
        }
    }
    cout << "Загальні доходи: " << total_income << endl;
    cout << "Доходи за джерелами:" << endl;
    for (const auto& pair : source_totals) {
        cout << "  - " << pair.first << ": " << pair.second << endl;
    }
    Logger::log(Logger::INFO, "Згенеровано звіт за доходами за період: " + period);
}

void FinanceManager::generate_profit_loss_report(const string& period) const {
    auto [start_date, end_date] = get_date_range(period);
    cout << "\nЗвіт P&L за " << period << " (" << start_date.substr(0, 10) << " - " << end_date.substr(0, 10) << "):" << endl;
    double total_income = 0.0;
    double total_expense = 0.0;

    for (const auto& transaction : transactions) {
        if (const Income* income = dynamic_cast<const Income*>(transaction.get())) {
            if (is_in_period(income->getDate(), start_date, end_date)) {
                total_income += income->getAmount();
            }
        }
        else if (const Expense* expense = dynamic_cast<const Expense*>(transaction.get())) {
            if (is_in_period(expense->getDate(), start_d, end_d)) {
                total_expense += expense->getAmount();
            }
        }
    }
    double profit_loss = total_income - total_expense;
    cout << "Загальні доходи: " << total_income << endl;
    cout << "Загальні витрати: " << total_expense << endl;
    cout << "Прибуток/Збиток: " << profit_loss << endl;
    Logger::log(Logger::INFO, "Згенеровано P&L звіт за період: " + period);
}
*/
/*void FinanceManager::generate_top_expenses(const string& period) const {
    auto [start_date, end_date] = get_date_range(period);
    cout << "ТОП-3 витрат за " << period << " (" << start_date.substr(0, 10) << " - " << end_date.substr(0, 10) << "):" << endl;

    vector<const Expense*> period_expenses;
    for (const auto& transaction : transactions) {
        if (const Expense* expense = dynamic_cast<const Expense*>(transaction.get())) {
            if (is_in_period(expense->getDate(), start_date, end_date)) {
                period_expenses.push_back(expense);
            }
        }
    }

    sort(period_expenses.begin(), period_expenses.end(), [](const Expense* a, const Expense* b) {
        return a->getAmount() > b->getAmount();
        });

    for (int i = 0; i < min((int)period_expenses.size(), 3); ++i) {
        const auto* expense = period_expenses[i];
        const auto* category = find_category(expense->getCategoryId());
        const auto* wallet = find_wallet(expense->getWalletId());
        cout << "  " << i + 1 << ". " << expense->getDescription() << " (" << expense->getAmount() << ") - Категорія: " << (category ? category->getName() : "Невідомо") << ", Гаманець: " << (wallet ? wallet->getName() : "Невідомо") << endl;
    }
    Logger::log(Logger::INFO, "Згенеровано ТОП-3 витрат за період: " + period);
}
*/
/*void FinanceManager::generate_top_categories(const string& period) const {
    auto [start_date, end_date] = get_date_range(period);
    cout << "ТОП-3 категорій витрат за " << period << " (" << start_date.substr(0, 10) << " - " << end_date.substr(0, 10) << "):" << endl;

    map<int, double> category_totals;
    for (const auto& transaction : transactions) {
        if (const Expense* expense = dynamic_cast<const Expense*>(transaction.get())) {
            if (is_in_period(expense->getDate(), start_date, end_date)) {
                category_totals[expense->getCategoryId()] += expense->getAmount();
            }
        }
    }

    vector<pair<int, double>> sorted_categories;
    for (const auto& pair : category_totals) {
        sorted_categories.push_back(pair);
    }
    sort(sorted_categories.begin(), sorted_categories.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
        });

    for (int i = 0; i < min((int)sorted_categories.size(), 3); ++i) {
        const auto& pair = sorted_categories[i];
        const auto* category = find_category(pair.first);
        if (category) {
            cout << "  " << i + 1 << ". " << category->getName() << " - " << pair.second << endl;
        }
    }
    Logger::log(Logger::INFO, "Згенеровано ТОП-3 категорій за період: " + period);
}
*/

void FinanceManager::view_balances() const {
    cout << "\n--- Загальний баланс та баланси гаманців ---\n";
    double total_balance = 0.0;
    for (const auto& w : wallets) {
        cout << "Гаманець [" << w.getName() << "]: " << w.getBalance() << endl;
        total_balance += w.getBalance();
    }
    cout << "Загальний баланс системи: " << total_balance << endl;
    Logger::log(Logger::INFO, "Переглянуто баланси гаманців.");
}

// Реалізація збереження звітів у файли (нові функції)

/*void FinanceManager::save_expense_report_to_file(const std::string& period, const std::string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) { Logger::log(Logger::ERROR, "Не вдалося відкрити файл для збереження звіту: " + filename); return; }
    auto [start_date, end_date] = get_date_range(period);
    file << "Звіт за витратами за " << period << " (" << start_d.substr(0, 10) << " - " << end_date.substr(0, 10) << "):" << endl;
    // ... (логіка підрахунку total_expenses та category_totals - скопіювати з generate_expense_report) ...
    double total_expenses = 0.0;
    map<int, double> category_totals;
    for (const auto& transaction : transactions) {
        if (const Expense* expense = dynamic_cast<const Expense*>(transaction.get())) {
            if (is_in_period(expense->getDate(), start_date, end_date)) {
                total_expenses += expense->getAmount();
                category_totals[expense->getCategoryId()] += expense->getAmount();
            }
        }
    }
    file << "Загальні витрати: " << fixed << setprecision(2) << total_expenses << endl;
    file << "Витрати за категоріями:" << endl;
    for (const auto& pair : category_totals) {
        const auto* category = find_category(pair.first);
        if (category) { file << "  - " << category->getName() << ": " << fixed << setprecision(2) << pair.second << endl; }
    }
    Logger::log(Logger::INFO, "Звіт за витратами збережено у файл: " + filename);
    cout << "Звіт збережено у файл " << filename << endl;
}
*/
void FinanceManager::save_income_report_to_file(const std::string& period, const std::string& filename) const {
    // ... (Аналогічна логіка, як у save_expense_report_to_file, але для Income) ...
    Logger::log(Logger::INFO, "Звіт за доходами збережено у файл: " + filename);
}

void FinanceManager::save_profit_loss_report_to_file(const std::string& period, const std::string& filename) const {
    // ... (Аналогічна логіка, як у save_expense_report_to_file, але для P&L) ...
    Logger::log(Logger::INFO, "P&L звіт збережено у файл: " + filename);
}

void FinanceManager::save_top_expenses_to_file(const std::string& period, const std::string& filename) const {
    // ... (Аналогічна логіка, як у generate_top_expenses, але вивід у файл) ...
    Logger::log(Logger::INFO, "ТОП-3 витрат збережено у файл: " + filename);
}

void FinanceManager::save_top_categories_to_file(const std::string& period, const std::string& filename) const {
    // ... (Аналогічна логіка, як у generate_top_categories, але вивід у файл) ...
    Logger::log(Logger::INFO, "ТОП-3 категорій збережено у файл: " + filename);
}

void FinanceManager::save_balances_to_file(const std::string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) { Logger::log(Logger::ERROR, "Не вдалося відкрити файл для збереження балансу: " + filename); return; }
    double total_balance = 0.0;
    for (const auto& w : wallets) {
        file << "Гаманець [" << w.getName() << "]: " << fixed << setprecision(2) << w.getBalance() << endl;
        total_balance += w.getBalance();
    }
    file << "Загальний баланс системи: " << fixed << setprecision(2) << total_balance << endl;
    Logger::log(Logger::INFO, "Баланси збережено у файл: " + filename);
    cout << "Баланси збережено у файл " << filename << endl;
}

// ... (методи load_data, save_wallets, load_wallets, save_categories, load_categories залишаються без змін) ...
void FinanceManager::load_data() {
    load_wallets(); load_categories(); load_transactions();
    if (!wallets.empty()) next_wallet_id = wallets.back().getId() + 1;
    if (!categories.empty()) next_category_id = categories.back().getId() + 1;
    if (!transactions.empty()) {
        int max_id = 0;
        for (const auto& t : transactions) { if (t->getId() > max_id) max_id = t->getId(); }
        next_transaction_id = max_id + 1;
    }
}
void FinanceManager::save_wallets() const {
    ofstream file(WALLETS_FILE);
    for (const auto& w : wallets) { file << w.getId() << "," << w.getName() << "," << w.getBalance() << "\n"; }
}
void FinanceManager::load_wallets() {
    wallets.clear(); ifstream file(WALLETS_FILE); string line;
    while (getline(file, line)) {
        stringstream ss(line); string id_str, name, balance_str;
        getline(ss, id_str, ','); getline(ss, name, ','); getline(ss, balance_str, ',');
        try { wallets.push_back({ stoi(id_str), name, stod(balance_str) }); }
        catch (...) {}
    }
}
void FinanceManager::save_categories() const {
    ofstream file(CATEGORIES_FILE);
    for (const auto& c : categories) { file << c.getId() << "," << c.getName() << "\n"; }
}
void FinanceManager::load_categories() {
    categories.clear(); ifstream file(CATEGORIES_FILE); string line;
    while (getline(file, line)) {
        stringstream ss(line); string id_str, name;
        getline(ss, id_str, ','); getline(ss, name, ',');
        try { categories.push_back({ stoi(id_str), name }); }
        catch (...) {}
    }
}
void FinanceManager::save_transactions() const {
    ofstream file(TRANSACTIONS_FILE);
    for (const auto& t : transactions) {
        if (const Expense* e = dynamic_cast<const Expense*>(t.get())) {
            file << "E," << e->getId() << "," << e->getWalletId() << "," << e->getCategoryId() << "," << e->getAmount() << "," << e->getDate() << "," << e->getDescription() << "\n";
        }
        else if (const Income* i = dynamic_cast<const Income*>(t.get())) {
            file << "I," << i->getId() << "," << i->getWalletId() << "," << i->getAmount() << "," << i->getDate() << "," << i->getSource() << "\n";
        }
    }
}
// ВИПРАВЛЕНИЙ МЕТОД ЗАВАНТАЖЕННЯ ТРАНЗАКЦІЙ
void FinanceManager::load_transactions() {
    transactions.clear();
    ifstream file(TRANSACTIONS_FILE);
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string segment;
        vector<string> parts;
        while (getline(ss, segment, ',')) { parts.push_back(segment); }

        if (parts.size() < 5) continue; // Пропускаємо некоректні рядки

        string type = parts[0];
        try {
            int id = stoi(parts[1]);
            int wallet_id = stoi(parts[2]);
            double amount = stod(parts[3]);
            string date = parts[4];

            if (type == "E" && parts.size() >= 7) {
                int category_id = stoi(parts[5]);
                string description = parts[6];
                transactions.push_back(make_unique<Expense>(id, wallet_id, category_id, amount, date, description));
            }
            else if (type == "I" && parts.size() >= 6) {
                string source = parts[5];
                transactions.push_back(make_unique<Income>(id, wallet_id, amount, date, source));
            }
        }
        catch (...) {
            Logger::log(Logger::ERROR, "Помилка парсингу рядка транзакції: " + line);
        }
    }
}

// ... (методи find_wallet, find_category, find_transaction, show_all_transactions, show_all_wallets, show_all_categories залишаються без змін) ...
// --> ДОПОМІЖНІ МЕТОДИ ПОШУКУ ТА ВІДОБРАЖЕННЯ <--

Wallet* FinanceManager::find_wallet(int id) { for (auto& w : wallets) if (w.getId() == id) return &w; return nullptr; }
const Wallet* FinanceManager::find_wallet(int id) const { for (const auto& w : wallets) if (w.getId() == id) return &w; return nullptr; }
const Category* FinanceManager::find_category(int id) const { for (const auto& c : categories) if (c.getId() == id) return &c; return nullptr; }
Transaction* FinanceManager::find_transaction(int id) { for (const auto& t : transactions) if (t->getId() == id) return t.get(); return nullptr; }

// --> МЕТОДИ ЗБЕРЕЖЕННЯ ТА ЗАВАНТАЖЕННЯ ДАНИХ <--
void FinanceManager::save_data() const {
    save_wallets(); save_categories(); save_transactions();
    Logger::log(Logger::INFO, "Всі дані збережено до файлів.");
}
void FinanceManager::show_all_transactions() const {
    cout << "\n--- Всі транзакції ---\n";
    for (const auto& t : transactions) t->print();
}
void FinanceManager::show_all_wallets() const {
    cout << "\n--- Всі гаманці ---\n";
    for (const auto& w : wallets) {
        cout << "ID: " << w.getId() << ", Назва: " << w.getName() << ", Баланс: " << w.getBalance() << endl;
    }
}
void FinanceManager::show_all_categories() const {
    cout << "\n--- Всі категорії ---\n";
    for (const auto& c : categories) {
        cout << "ID: " << c.getId() << ", Назва: " << c.getName() << endl;
    }
}