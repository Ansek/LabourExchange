#pragma once
#include "Table.h"
#include <fstream>

// Класс для работы с файлами
class FileService
{
	std::string _path;	// Путь к файлу

public:
	FileService(std::string path);

	int count() const;	// Возвращает количество строк в файле

	void fill_table(Table& table);	// Заполняет таблицу данными из файла
	void save_table(Table& table);	// Сохраняет таблицу в файл
};