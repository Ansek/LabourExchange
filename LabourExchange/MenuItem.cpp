#include "MenuItem.h"

MenuItem::MenuItem(char code, std::string title, action act)
{
	_code = code;
	_title = title;
	_act = act;
}

MenuItem::MenuItem(char code, std::string title, goto_page gtpage, uint8_t id_page)
{
	_code = code;
	_title = title;
	_gtpage = gtpage;
	_id_page = id_page;
}

char MenuItem::getCode() const
{
	return _code;
}

std::string MenuItem::getTitle() const
{
	return _title;
}

void MenuItem::invoke(Application* app)
{
	if (_act != nullptr)
		_act(app);					// Вызов функции для действия
	else if (_gtpage != nullptr)
		_gtpage(app, _id_page);		// Вызов функции перехода страницы
}