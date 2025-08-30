#pragma once
#include <vector>
#include <string>

//Класс для содержания данных в виде таблицы
class Table
{
private:
	std::vector<std::vector<std::string>> _rows;		// Содержит данные строк таблицы
	std::vector<std::pair<std::string, uint8_t>> _columns;	// Содержит информацию о столбцах
	size_t _current_row = 0;	// Указывает номер текущей строки
	size_t _show_rows = 0;		// Устанавливает количество видимых строк

public:
	void setCurrentRow(size_t row);
	void setShowRows(size_t rows);
	void setNumberPage(size_t number);		// Устанавливает текущую строку по номеру страницы

	size_t getCurrentRow() const;
	size_t getShowRows() const;
	size_t getNumberPage() const;			// Возвращает номер текущей страницы
	size_t getMaxNumberPage() const;		// Возвращает максимальный номер страницы
	std::string getHeader(uint8_t i) const;	// Возвращает заголовок столбца
	uint8_t getWidth(uint8_t i) const;		// Возвращает ширину столбца
	size_t countRow() const;				// Возвращает количество строк
	uint8_t countCol() const;				// Возвращает количество столбцов

	void add_column(std::string header, uint8_t width);	// Добавляет столбец
	void add_row(std::vector<std::string> row);			// Добавляет строку
	void delete_row(size_t i);							// Удаляет строку с заданным индексом
	bool check_number_page(size_t number);				// Проверяет существование страницы
	void clear();										// Очищает таблицу

	std::vector<std::string>& operator [](const size_t i); //Возвращает строку 
};