#include "FileService.h"

FileService::FileService(std::string path)
{
	_path = path;
}

int FileService::count() const
{
	std::ifstream f(_path);
	int count = 0;
	if (f)
	{
		f.seekg(0, std::ios::beg);

		// Подсчет количества строк, путем их чтения 
		std::string temp;
		while (std::getline(f, temp))
			count++;
	}
	else
		throw "Не удалось открыть файл " + _path + "!";
	return count;
}

void FileService::fill_table(Table& table)
{
	std::ifstream f(_path);
	if (f)
	{
		f.seekg(0, std::ios::beg);
		table.clear(); // Очистка предыдущих данных

		std::string temp;
		size_t i = 1;  // Установка стартового индекса строки
		while (std::getline(f, temp))
		{
			std::vector<std::string> row;
			row.push_back(std::to_string(i)); // Помещение индекса
			// Пока не просмотрена вся строка
			while (temp != "")
			{
				//Разбиение строки по разделителю
				std::string::size_type pos = temp.find("&");
				if (pos != std::string::npos)
				{
					row.push_back(temp.substr(0, pos));
					temp = temp.substr(pos + 1);
				}
				else
				{
					row.push_back(temp);
					temp = "";
				}
			}		
			table.add_row(row);
			i++;
		}
	}
	else
		throw "Не удалось открыть файл " + _path + "!";
	f.close();
}

void FileService::save_table(Table& table)
{
	std::ofstream f(_path);
	for (size_t i = 0; i < table.countRow(); i++)
	{
		std::string row;
		//j = 0 - номер идентификатор не записывается
		for (uint8_t j = 1; j < table[i].size(); j++)
		{
			row += table[i][j] + "&";
		}
		f  <<  row << std::endl;
	}
	f.close();
}