#pragma once
#include "Page.h"
#include "Table.h"

//Класс страницы с таблицей
class TablePage : public Page
{
private:
	Table _table;
	std::string _fileName;	

public:
	TablePage();
	TablePage(std::string title);

	void setFileName(std::string fileName);

	std::string getFileName() const;
	Table& getTable();

	virtual void draw_page();	// Отрисовка страницы
};