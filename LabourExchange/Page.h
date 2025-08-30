#pragma once
#include "MenuItem.h"
#include "Graphics.h"
#include <vector>
#include <string>

// Класс для страницы с меню
class Page
{
protected:
	std::string _title;				// Заголовок страницы
	std::string _status;			// Для отображения последнего действия
	std::string _error;				// Для вывода сообщения об ошибке
	std::vector<MenuItem> _items;	// Содержит пункты страницы меню

public:
	Page();
	Page(std::string title);

	void setTitle(std::string title);
	void setStatus(std::string status);
	void setError(std::string error);

	std::string getTitle() const;
	std::string getStatus() const;
	std::string getError() const;

	void add_item(char code, std::string title, action act = nullptr);	// Добавление пункта меню
	void add_item(char code, std::string title, goto_page gtpage, uint8_t id_page);
	void call_command(Application* app, char cmd);	// Проверяет наличие номера команды
	virtual void draw_page();		// Отрисовка содержимого страницы
	void error_reset();				// Сбрасывает сообщение об ошибке
};