#include "EditPage.h"

EditPage::EditPage() : Page() 
{
	_mode = EditPageMode::m_read;
}

EditPage::EditPage(std::string title) : Page(title) 
{ 
	_mode = EditPageMode::m_read;
}

void EditPage::setMode(EditPageMode mode)
{
	_mode = mode;
}

void EditPage::setData(std::vector<std::string> data)
{
	_data = data;
}

EditPageMode EditPage::getMode() const
{
	return _mode;
}

std::vector<std::string> EditPage::getData() const
{
	return _data;
}

void EditPage::add_field(std::string title, std::string s_template)
{
	_fields.push_back(std::make_pair(title, s_template));
	_data.push_back("NULL"); // Синхронное резервирование поля
}

bool EditPage::check_template(uint8_t i, std::string str)
{
	// Проверка строки с помощью регулярного выражания
	std::regex s_template(_fields[i].second);
	return std::regex_match(str, s_template);
}

std::string EditPage::to_string()
{
	std::stringstream ss;
	for (uint8_t i = 0; i < _fields.size(); i++)
	{
		// Вывод заголовка
		ss << _fields[i].first << ": ";
		// Вывод данных
		if (i < _data.size())
			ss << _data[i];
		else
			ss << "NULL";
		ss << std::endl;
	}
	return ss.str();
}

void EditPage::draw_page()
{
	Graphics::show_heading(_title); //Заголовок
	// Вывод сообщения при изменении
	if (_mode == EditPageMode::m_insert || _mode == EditPageMode::m_update)
	{
		std::cout << "  Заполните данные. Для пропуска нажмите \"Enter\"." << std::endl;
		Graphics::line('-');
		std::string temp;
		if (_mode == EditPageMode::m_update)
			std::getline(std::cin, temp); // Очистка ввода

		// i = 0 - идентификационный номер не редактируется
		for (uint8_t i = 1; i < _fields.size(); i++)
		{
			// Вывод старых данных при изменении
			if (_mode == EditPageMode::m_update)
			{
				std::cout << "  Старые данные: " << std::endl << "  " << _fields[i].first << ": " 
					<< _data[i] << std::endl << "  Новые данные: " << std::endl;
			}
			// Ввод данных при добавлении или изменении
			if (_mode == EditPageMode::m_insert || _mode == EditPageMode::m_update)
			{
				std::cout << "  " << _fields[i].first << ": ";
				std::getline(std::cin, temp);
				//Проверка на соответствие шаблону
				if (temp != "")
					while (!check_template(i, temp))
					{
						std::cout << "  Значение не корректно!\n  Повторите ввод: ";
						std::getline(std::cin, temp);
						if (temp == "") // Для пропуска ввода поля
							break; 
					}
				if (temp != "")
					_data[i] = temp;
				else if (_mode == EditPageMode::m_insert)
					_data[i] = "NULL";
			}
			std::cout << std::endl;
		}
	}
	// Вывод данных на отображение при чтении или удалении
	if (_mode == EditPageMode::m_read || _mode == EditPageMode::m_delete)
	{
		size_t count = 0; // Для подсчета занятых строк
		std::string text = this->to_string();
		
		while (text != "")
		{
			size_t i = text.find('\n');			
			
			// Если строка входим в диапазон ширины страницы
			if (i != std::string::npos && i < Graphics::WIDTH - 4) // 4 - размер отступов (2 слева, 2 справа)
			{
				i++;
				std::cout << "  " << text.substr(0, i);
				text = text.substr(i);
				count++;
			}
			else // Вывод до пробела
			{
				std::string temp = text.substr(0, Graphics::WIDTH - 4);
				i = temp.find_last_of(' ');
				if (i != std::string::npos)
				{
					if (i != 0) // Исключение строк без пробелов
					{
						std::cout << "  " << text.substr(0, i) << std::endl;
						count++;
					}
					text = text.substr(i + 1);						
				}
				else
				{
					std::cout << "  " << text;
					text = "";
				}
			}
		}			
		//Отрисовка пустой области
		Graphics::show_empty_area(static_cast<uint8_t>(count - 1));
	}
	// Вывод сообщения при удалении
	if (_mode == EditPageMode::m_delete)
	{
		std::cout << "  Чтобы подтвердить удаление, выберите \"Сохранить изменения\"" << std::endl;
	}
	Graphics::show_line_menu(_items);	// Горизонтальное меню
	Graphics::show_command_line();		// Строка приглашения
}

std::string& EditPage::operator[] (const uint8_t i)
{
	return _data[i];
}
