#include "TablePage.h"

TablePage::TablePage() : Page() {}
TablePage::TablePage(std::string title) : Page(title) {}

void TablePage::setFileName(std::string fileName)
{
	_fileName = fileName;
}

std::string TablePage::getFileName() const
{
	return _fileName;
}

Table& TablePage::getTable()
{
	return _table;
}

void TablePage::draw_page()
{
	Graphics::show_heading(_title);		// Заголовок
	Graphics::show_table(&_table);		// Таблица
	Graphics::show_status_line(this);	// Строка состояния
	Graphics::show_line_menu(_items);	// Горизонтальное меню
	Graphics::show_command_line();		// Строка приглашения
}