#pragma once
#include "Page.h"
#include <vector>
#include <regex>

enum class EditPageMode { m_read, m_insert, m_update, m_delete };

class EditPage : public Page
{
private:
	std::vector<std::pair<std::string, std::string>> _fields;	// Содержит поле и шаблон данных
	std::vector<std::string> _data;					// Хранит содержимое согласно полю из _fields
	EditPageMode _mode;								// Режим работы страницы, для отображения

public:
	EditPage();
	EditPage(std::string title);

	void setMode(EditPageMode mode);
	void setData(std::vector<std::string> data);

	EditPageMode getMode() const;
	std::vector<std::string> getData() const;

	void add_field(std::string title, std::string stemplate = ".*");  // Добавляет поле и шаблон для него
	bool check_template(uint8_t i, std::string str);		// Проверяет строки на принадлежность шаблону
	std::string to_string();		// Вывод полей в виде строки
	virtual void draw_page();		// Отрисовка содержимого страницы

	std::string& operator[] (const uint8_t i);		// Индексатор для данных поля
};