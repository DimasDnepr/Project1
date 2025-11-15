#include "Models.h"

void Income::print() const
{
	std::cout << "Дохід ID: " << id << ", Сума: " << amount << ", Дата: " << date
		      << ", Джерело: " << source << std::endl;
}

void Expense::print() const
{
	std::cout << "Витрата ID: " << id << ", Сума: " << amount << ", Дата: " << date
			  << ", Категорія ID: " << category_id << ", Опис: " << description << std::endl;
}
