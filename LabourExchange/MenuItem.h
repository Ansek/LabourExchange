#pragma once
#include <string>

class Application;
typedef void(*action)(Application* app);
typedef void(*goto_page)(Application* app, uint8_t id_page);

// Класс пункта меню
class MenuItem
{
private:
	char _code;				// Для отображения номера при вызове
	std::string _title;		// Заголовок пункта меню
	action _act;			// Действие при вызове пункта
	goto_page _gtpage;		// Действие на переход страницы
	uint8_t _id_page;		// Хранит номер страницы для перехода

public:
	MenuItem(char code, std::string title, action act);
	MenuItem(char code, std::string title, goto_page gtpage, uint8_t id_page);

	char getCode() const;
	std::string getTitle() const;

	void invoke(Application* app);	//Вызывает функцию
};