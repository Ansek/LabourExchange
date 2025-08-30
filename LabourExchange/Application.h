#pragma once
#include "Page.h"
#include "EditPage.h"
#include "TablePage.h"
#include <stack>
#include <vector>

// Класс управляющий приложением
class Application
{
private:
	std::stack<uint8_t> _activePage;	// Стек номеров вызванных страниц
	std::vector<Page*> _pages;			// Массив всех страниц

public:
	void setActivePage(uint8_t i = 0);	// Устанавливают новую активную страницу

	uint8_t count() const;				// Возвращает количество страниц	
	Page* getActivePage();				// Возвращает текущую активную страницу

	void add_page(Page* page);			// Добавляет новую страницу
	void draw_page();					// Вызывает функцию рисования текущей страницы
	char execute_command();				// Запрашивает и выполняет команду
	size_t enter_number();				// Запрашивает число
	void come_back();					// Переход на предыдущую страницу
	void to_main();						// Переход в главное меню

	Page& operator[] (const uint8_t i);	// Доступ к страницам

	~Application();
};