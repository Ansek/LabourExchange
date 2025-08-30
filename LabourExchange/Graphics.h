#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include "Page.h"
#include "Table.h"
#include "MenuItem.h"

class Page;

// Класс для рисования элементов страницы
class Graphics
{
public:
	static const uint8_t WIDTH = 120;			// Определяет ширину области рисования
	static const uint8_t EMPTY_HEIGHT = 19;		// Высота пустой области по умолчанию
	
	static void line(const char c = '=', const uint16_t s = WIDTH);	// Чертит линию
	static void show_heading(const std::string& title);				// Рисует заголовок
	static void show_menu(const std::vector<MenuItem>& items);		// Рисует пункты меню по вертикали
	static void show_line_menu(const std::vector<MenuItem>& items);	// Рисует пункты меню по горизонтали
	static void show_table(Table* table);							// Рисует таблицу
	static void show_text(std::string text);						// Выводит текстовую информацию
	static void show_status_line(Page* page);						// Выводит статус страницы
	static void show_command_line();								// Выводит строку приглашения
	static void show_empty_area(uint8_t diff);						// Создает пустую область
};
