#include "Application.h"

void Application::setActivePage(uint8_t i)
{
	_activePage.push(i);
}

uint8_t Application::count() const
{
	return static_cast<uint8_t>(_pages.size());
}

Page* Application::getActivePage()
{
	if (!_pages.empty())
	{
		uint8_t i = _activePage.top();
		return _pages[i];
	}		
	else
		throw "нет страниц!";
}

void Application::add_page(Page* page)
{
	_pages.push_back(page);
}

void Application::draw_page()
{
	system("cls");
	if (!_activePage.empty())
	{
		getActivePage()->draw_page();
		// Сброс сообщения об ошибке
		getActivePage()->error_reset();
	}
}

char Application::execute_command()
{
	std::string cmd;
	//Считываем всю строку, чтобы исключить команды через пробелы
	while (cmd == "")
		std::getline(std::cin, cmd);
	//Если вводится больше одного символа
	if (cmd.length() > 1)
	{
		getActivePage()->setError("Команда не определена!");
	}
	else
	{
		try
		{
			getActivePage()->call_command(this, cmd[0]);
		}
		catch (std::string err)
		{
			getActivePage()->setError(err);
			return 0;
		}
		catch (const char* err)
		{
			getActivePage()->setError(err);
			return 0;
		}
	}
	return cmd[0];
}

size_t Application::enter_number()
{
	size_t number;
	std::cin >> number;
	if (std::cin.fail())
	{
		std::cin.clear();
		std::cin.ignore(SIZE_MAX, '\n');
		return 0;
	}
	return number;
}

void Application::come_back()
{
	if (_activePage.size() > 1)
		_activePage.pop();
}

void Application::to_main()
{
	while (_activePage.size() > 1)
		_activePage.pop();
}

Page& Application::operator[] (const uint8_t i)
{
	return *_pages[i];
}

Application::~Application()
{
	//Освобождение памяти для каждой страницы
	while (!_pages.empty())
	{
		delete _pages.back();
		_pages.pop_back();
	}
}