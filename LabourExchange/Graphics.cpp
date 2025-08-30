#include "Graphics.h"

void Graphics::line(const char c, const uint16_t s)
{
	std::cout.fill(c);
	std::cout << std::setw(s) << c << std::endl;
	std::cout.fill(' ');
}

void Graphics::show_heading(const std::string &title)
{
	line();
	std::cout << std::setw(WIDTH / 2 - title.length() / 2) << "<" << title << ">" << std::endl;
	line();
}

void Graphics::show_menu(const std::vector<MenuItem> &items)
{
	std::cout << std::endl;
	for (size_t i = 0; i < items.size(); i++)
		std::cout << "  " << items[i].getCode() << ". " << items[i].getTitle() << std::endl;
}

void Graphics::show_line_menu(const std::vector<MenuItem> &items)
{
	line('-');
	std::string line_menu;
	for (size_t i = 0; i < items.size(); i++)
	{
		// Образование строки меню
		std::stringstream ss;
		ss << "  " << items[i].getCode() << ". " << items[i].getTitle() << " ";
		// Проверка на умещение в ширину страницы
		if (line_menu.length() + ss.str().length() > WIDTH)
		{
			std::cout << line_menu << std::endl;
			line_menu = ss.str();
		}
		else
			line_menu += ss.str();
	}
	std::cout << line_menu << std::endl;
}

void Graphics::show_table(Table* table)
{
	// Вывод заголовка таблицы
	std::cout << "|";
	for (uint8_t i = 0; i < table->countCol(); i++)
	{
		uint8_t width = table->getWidth(i);
		uint8_t len = static_cast<uint8_t>(table->getHeader(i).length());
		uint8_t w = width / 2 + len / 2;
		std::cout << std::setw(w) << table->getHeader(i) << std::setw(width - w) << "|";
	}
	std::cout << std::endl;

	// Вывод строк
	line('-');
	size_t i = table->getCurrentRow();			// Начинать вывод с i строки
	size_t n = table->getCurrentRow() + table->getShowRows();  // до n строки
	for (; i < n; i++)
	{
		std::cout << "|";
		// Вывод ячеек по столбцам
		for (uint8_t j = 0; j < table->countCol(); j++)
		{
			uint8_t k = table->getWidth(j) - 1; // Ширина столбца
			std::cout << std::setw(k);
			// Вывод строки, если она есть в строке
			if (i < table->countRow())
			{
				std::string cell = (*table)[i][j];
				// Обрезаем строку, если она не помещается в ячейку
				if (cell.length() > k)
					cell = cell.substr(0, k - 3) + "...";
				std::cout << cell << "|";
			}
			else
				std::cout << " " << "|";
		}
		std::cout << std::endl;
	}
	line('-');

	// Вывод информации о нумерации страниц
	size_t max = table->getMaxNumberPage();
	if (max == 0)
		max = 1;
	std::string num = std::to_string(table->getNumberPage()) + " / " + std::to_string(max);
	std::cout << std::setw(WIDTH / 2 - num.size() / 4) << "<" << num << ">" << std::endl;
}

void Graphics::show_text(std::string text)
{
	while (text != "")
	{
		//Вывод строки в пределах области рисования
		if (text.length() > WIDTH)
		{
			std::cout << text.substr(0, WIDTH) << std::endl;
			text = text.substr(WIDTH);
		}
		else
		{
			std::cout << text << std::endl;
			text = "";
		}
	}
}

void Graphics::show_status_line(Page* page)
{
	line();
	if (page->getError() != "")
		std::cerr << "  Ошибка: " << page->getError() << std::endl;
	else
		std::cout << "  Статус: " << page->getStatus() << std::endl;
}

void Graphics::show_command_line()
{
	line();
	std::cout << "  Введите команду: ";
}

void Graphics::show_empty_area(uint8_t diff)
{
	std::cout << std::endl;
	for (uint8_t i = 0; i < EMPTY_HEIGHT - diff; i++)
		std::cout << std::endl;
}