#include "Table.h"

void Table::setCurrentRow(size_t row)
{
	_current_row = row;
}

void Table::setShowRows(size_t rows)
{
	_show_rows = rows;
}

void Table::setNumberPage(size_t number)
{
	_current_row = number * _show_rows - _show_rows;
}

size_t Table::getCurrentRow() const
{
	return _current_row;
}

size_t Table::getShowRows() const
{
	return _show_rows;
}

size_t Table::getNumberPage() const
{
	return static_cast<size_t>(ceil((double)_current_row / _show_rows) + 1);
}

size_t Table::getMaxNumberPage() const
{
	return static_cast<size_t>(ceil((double)_rows.size() / _show_rows));
}

std::string Table::getHeader(uint8_t i) const
{
	return _columns[i].first;
}

uint8_t Table::getWidth(uint8_t i) const
{
	return _columns[i].second;
}

size_t Table::countRow() const
{
	return _rows.size();
}

uint8_t Table::countCol() const
{
	return static_cast<uint8_t>(_columns.size());
}

void Table::add_column(std::string header, uint8_t width)
{
	_columns.push_back(make_pair(header, width));
}

void Table::delete_row(size_t i)
{
	_rows.erase(_rows.cbegin() + i);
	// Обновление нумерации
	for (size_t j = i; j < _rows.size(); j++)
		_rows[j][0] = std::to_string(j + 1);
}

void Table::add_row(std::vector<std::string> row)
{
	// Дополнить "пустыми" если ячеек меньше столбцов
	while (row.size() < _columns.size())
		row.push_back("NULL");
	_rows.push_back(row);
}

bool Table::check_number_page(size_t number)
{
	return number > 0 && number <= getMaxNumberPage();
}

void Table::clear()
{
	// Очистка содержимых строк
	for (size_t i = 0; i < _rows.size(); i++)
		_rows[i].clear();
	// Очистка самих строк
	_rows.clear();
}

std::vector<std::string>& Table::operator [](const size_t i)
{
	return _rows[i];
}