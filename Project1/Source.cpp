#include "FinanceManager.h"
#include "InputValidator.h"
#include "Logger.h"
#include <iostream>
#include <limits>
#include <string>

using namespace std;// Використовуємо простір імен std для спрощення коду

void show_menu() {
    cout << "\n--- Система управління фінансами ---\n";
    cout << "1. Додати гаманець\n";
    cout << "2. Додати категорію\n";
    cout << "3. Записати дохід\n";
    cout << "4. Записати витрату\n";
    cout << "5. Редагувати транзакцію\n";
    cout << "6. Видалити транзакцію\n";
    cout << "7. Редагувати гаманець\n";
    cout << "8. Редагувати категорію\n";
    cout << "9. Переглянути баланси\n";
    cout << "--- Перегляд звітів ---\n";
    cout << "10. Звіт за витратами\n";
    cout << "11. Звіт за доходами\n";
    cout << "12. Звіт P&L (Прибутки/Збитки)\n";
    cout << "13. ТОП-3 витрат\n";
    cout << "14. ТОП-3 категорій\n";
    cout << "--- Збереження звітів у файл ---\n";
    cout << "15. Зберегти баланси у файл\n";
    cout << "16. Зберегти звіт витрат у файл\n";
    cout << "17. Зберегти звіт доходів у файл\n";
    cout << "18. Зберегти звіт P&L у файл\n";
    cout << "19. Зберегти ТОП-3 витрат у файл\n";
    cout << "20. Зберегти ТОП-3 категорій у файл\n";
    cout << "--- Інші дії ---\n";
    cout << "21. Показати всі транзакції (детально)\n";
    cout << "22. Показати всі гаманці (детально)\n";
    cout << "23. Показати всі категорії (детально)\n";
    cout << "24. Зберегти та вийти\n";
    cout << "Виберіть опцію: ";
}
// Головна функція програми
int main() {
    std::setlocale(LC_ALL, "Russian");
    // ... (ініціалізація змінних) ...
    Logger::log(Logger::INFO, "Програма запущена.");// Запис до логу
    FinanceManager manager;// Створення екземпляра головного менеджера
    int choice;
    string period, name, description, source;
    int id, wallet_id, category_id;
    double amount;
    while (true) {
        show_menu();
        choice = InputValidator::get_valid_int("");

        switch (choice) {
        case 1:
			system("cls");
            name = InputValidator::get_non_empty_string("Назва гаманця: ");
            amount = InputValidator::get_valid_double("Початковий баланс: ");
            manager.add_wallet(name, amount); // Оновлений виклик
            break;
        case 2: // Додати категорію
            system("cls");
            name = InputValidator::get_non_empty_string("Назва категорії: ");
            manager.add_category(name);
            break;
        case 3: // Записати дохід
            system("cls");
            manager.show_all_wallets();
            wallet_id = InputValidator::get_valid_int("ID гаманця: ");
            if (!InputValidator::exists_in(wallet_id, manager.getWallets())) { cerr << "Помилка: Гаманець не існує.\n"; break; }
            amount = InputValidator::get_valid_double("Сума доходу: ");
            source = InputValidator::get_non_empty_string("Джерело доходу: ");
            manager.deposit(wallet_id, amount, source);
            break;
        case 4: // Записати витрату
            system("cls");
            manager.show_all_wallets();
            wallet_id = InputValidator::get_valid_int("ID гаманця: ");
            if (!InputValidator::exists_in(wallet_id, manager.getWallets())) { cerr << "Помилка: Гаманець не існує.\n"; break; }
            manager.show_all_categories();
            category_id = InputValidator::get_valid_int("ID категорії: ");
            if (!InputValidator::exists_in(category_id, manager.getCategories())) { cerr << "Помилка: Категорія не існує.\n"; break; }
            amount = InputValidator::get_valid_double("Сума витрати: ");
            description = InputValidator::get_non_empty_string("Опис: ");
            manager.record_expense(wallet_id, category_id, amount, description);
            break;
        case 5: // Редагувати транзакцію
            system("cls");
            manager.show_all_transactions();
            id = InputValidator::get_valid_int("ID транзакції для редагування: ");
            amount = InputValidator::get_valid_double("Нова сума: ");
            description = InputValidator::get_non_empty_string("Новий опис (для витрат): ");
            manager.edit_transaction(id, amount, description);
            break;
        case 6: // Видалити транзакцію
            system("cls");
            manager.show_all_transactions();
            id = InputValidator::get_valid_int("ID транзакції для видалення: ");
            manager.delete_transaction(id);
            break;
        case 7: // Редагувати гаманець
            system("cls");
            manager.show_all_wallets();
            id = InputValidator::get_valid_int("ID гаманця для редагування: ");
            name = InputValidator::get_non_empty_string("Нова назва: ");
            manager.edit_wallet_name(id, name);
            break;
        case 8: // Редагувати категорію
            system("cls");
            manager.show_all_categories();
            id = InputValidator::get_valid_int("ID категорії для редагування: ");
            name = InputValidator::get_non_empty_string("Нова назва: ");
            manager.edit_category_name(id, name);
            break;
            // ... (попередні кейси)
        case 9:
            system("cls");
            manager.view_balances(); break;

             // ... (наступні кейси)
            // ... (Кейси 1-9 залишаються без змін) ...
        case 10: // <-- Ось пункт "Звіт за витратами"
            // Програма запитує період тут
            //period = InputValidator::get_non_empty_string("Період (day/week/month): "); manager.generate_expense_report(period); break;
        case 11: // <-- Ось пункт "Звіт за доходами"
            // Програма запитує період тут 
            //period = InputValidator::get_non_empty_string("Період (day/week/month): "); manager.generate_income_report(period); break;
        case 12:// <-- Ось пункт "Звіт P&L"
            // Програма запитує період тут
            //period = InputValidator::get_non_empty_string("Період (day/week/month): "); manager.generate_profit_loss_report(period); break;
        case 13:// <-- Ось пункт "ТОП-3 витрат"
            // Програма запитує період тут
            //period = InputValidator::get_non_empty_string("Період (week/month): "); manager.generate_top_expenses(period); break;
            // <-- Ось пункт "ТОП-3 категорій"
                // Програма запитує період тут
        case 14:// period = InputValidator::get_non_empty_string("Період (week/month): "); manager.generate_top_categories(period); break;

            // НОВІ КЕЙСИ: Збереження у файл
        case 15:// filename = InputValidator::get_non_empty_string("Ім'я файлу: "); manager.save_balances_to_file(filename); break;
        case 16: //period = InputValidator::get_non_empty_string("Період (day/week/month): "); filename = InputValidator::get_non_empty_string("Ім'я файлу: "); manager.save_expense_report_to_file(period, filename); break;
        case 17: //period = InputValidator::get_non_empty_string("Період (day/week/month): "); filename = InputValidator::get_non_empty_string("Ім'я файлу: "); manager.save_income_report_to_file(period, filename); break;
        case 18: //period = InputValidator::get_non_empty_string("Період (day/week/month): "); filename = InputValidator::get_non_empty_string("Ім'я файлу: "); manager.save_profit_loss_report_to_file(period, filename); break;
        case 19: //period = InputValidator::get_non_empty_string("Період (week/month): "); filename = InputValidator::get_non_empty_string("Ім'я файлу: "); manager.save_top_expenses_to_file(period, filename); break;
        case 20:// period = InputValidator::get_non_empty_string("Період (week/month): "); filename = InputValidator::get_non_empty_string("Ім'я файлу: "); manager.save_top_categories_to_file(period, filename); break;

            // (Кейси детального відображення оновлено з 15-17 на 21-23)
        case 21: 
            system("cls");
            manager.show_all_transactions(); break;
        case 22: 
            system("cls");
            manager.show_all_wallets(); break;
        case 23: 
            system("cls");
            manager.show_all_categories(); break;

        case 24: // Зберегти та вийти
            system("cls");
            manager.save_data();
            Logger::log(Logger::INFO, "Завершення програми.");
            cout << "Дані збережено. До побачення!" << endl;
            return 0;
        default:
            cerr << "Невірний вибір. Спробуйте ще раз." << endl;
            break;
        }
    }
    return 0;
}