#include "Page.h"

Page::Page() {}

Page::Page(std::string title)
{
	_title = title;
}

void Page::setTitle(std::string title)
{
	_title = title;
}

void Page::setStatus(std::string status)
{
	_status = status;
}

void Page::setError(std::string error)
{
	_error = error;
}

std::string Page::getTitle() const
{
	return _title;
}

std::string Page::getStatus() const
{
	return _status;
}

std::string Page::getError() const
{
	return _error;
}

void Page::add_item(char code, std::string title, action act)
{
	MenuItem item(code, title, act);
	_items.push_back(item);
}

void Page::add_item(char code, std::string title, goto_page gtpage, uint8_t id_page)
{
	MenuItem item(code, title, gtpage, id_page);
	_items.push_back(item);
}


void Page::draw_page()
{
	Graphics::show_heading(_title);		// Заголовок
	Graphics::show_menu(_items);		// Вертикальное меню
	uint8_t s = static_cast<uint8_t>(_items.size());
	Graphics::show_empty_area(s);		// Пустота
	Graphics::show_status_line(this);	// Статус страницы
	Graphics::show_command_line();		// Строка приглашения
}

void Page::call_command(Application* app, char cmd)
{
	// Просмотр всех текущих команд
	for (auto item : _items)
		if (item.getCode() == cmd)
		{
			item.invoke(app);
			return;
		}
	// Если команда не найдена, то сообщить об ошибке
	std::stringstream ss;
	ss << "Команда \"" << cmd << "\" не найдена!";
	throw ss.str();
}

void Page::error_reset()
{
	_error = "";
}