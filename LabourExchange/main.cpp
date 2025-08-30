#include "Application.h"
#include "FileService.h"
#include <windows.h>

using namespace std;

const string PASSWORD = "123";	// Пароль для регистратора
const string FILE_VACANCIES = "..\\Data\\db_vacancies.txt";	// Файл вакансий
const string FILE_EDUCATION = "..\\Data\\db_education.txt";	// Файл курсов
const int8_t SHOW_ROW_TABLES = 15;

//--- Вспомогательные функции ---
void initialize(Application* app);			// Инициализация страниц приложения
void set_insert(Application* app, uint8_t id_page, string title);	// Устанавливает настройки для добавления
void set_update(Application* app, uint8_t id_page, string title);	// Устанавливает настройки для изменения
void set_delete(Application* app, uint8_t id_page, string title);	// Устанавливает настройки для удаления
vector<string> get_row(Application* app);	// Запрашивает номер строки и возвращает её из текущей таблицы

//--- Действия на выбор команды ---
void goto_page_id(Application* app, uint8_t id);	// Переход на новую страницу
void goto_page_table(Application* app, uint8_t id);	// Переход на страницу с таблицей
void goto_admin(Application* app);				// Переход на страницу администратора
void insert_vacancy(Application* app);			// Добавление информации о вакансии
void update_vacancy(Application* app);			// Изменение информации о вакансии
void delete_vacancy(Application* app);			// Удаление информации о вакансии
void insert_education(Application* app);		// Добавление информации о курсе
void update_education(Application* app);		// Изменение информации о курсе
void delete_education(Application* app);		// Удаление информации о курсе
void update_page_table(Application* app);		// Обновляет страницу таблицы
void save_table(Application* app);				// Сохраняет данные в файл
void open_text(Application* app, uint8_t id);	// Отображает текст страницы
void come_back(Application* app);				// Возвращает на одну страницу назад 
void to_main(Application* app);					// Переходит в главное меню

int main()
{
	char c = CHAR_MAX;
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	unique_ptr<Application> app = make_unique<Application>();
	initialize(app.get());
	while (c != '0')
	{
		app->draw_page();			// Отрисовка активной формы
		c = app->execute_command(); // Запрос и выполнение команды
	}
	system("cls");
	return 0;
}

enum id_pages { idMainPage, idVacanTblPage, idEducatTblPage, idAdminPage,
				idVacanEditTblPage,	idVacanEditPage, idVacanTxtPage,
				idEducatEditTblPage, idEducatEditPage, idEducatTxtPage,
				idInfoPage, idTxtPage};
void initialize(Application* app)
{
	// Главное меню
	Page* mainPage = new Page("Главное меню электронной биржи труда");
	mainPage->add_item('1', "Каталог вакансий", goto_page_table, idVacanTblPage);
	mainPage->add_item('2', "Профессиональное обучение", goto_page_table, idEducatTblPage);
	mainPage->add_item('3', "Администраторам", goto_admin);
	mainPage->add_item('4', "Информация о программе", goto_page_id, idInfoPage);
	mainPage->add_item('0', "Выйти из программы");
	app->add_page(mainPage);
	app->setActivePage();

	// Таблица с вакансиями
	TablePage* vacanTblPage = new TablePage("Каталог вакансий");
	vacanTblPage->getTable().add_column("№", 6);
	vacanTblPage->getTable().add_column("Дата", 12);
	vacanTblPage->getTable().add_column("Должность", 32);
	vacanTblPage->getTable().add_column("Сфера деятельности", 32);
	vacanTblPage->getTable().add_column("Тип работы", 25);
	vacanTblPage->getTable().add_column("Зарплата", 12);
	vacanTblPage->getTable().setShowRows(SHOW_ROW_TABLES);
	vacanTblPage->add_item('1', "Перейти к странице", update_page_table);
	vacanTblPage->add_item('2', "Посмотреть вакансию", open_text, idVacanTxtPage);
	vacanTblPage->setFileName(FILE_VACANCIES);
	app->add_page(vacanTblPage);

	// Таблица с курсами по проффесиональному обучению
	TablePage* educatTblPage = new TablePage("Профессиональное обучение");
	educatTblPage->getTable().add_column("№", 6);
	educatTblPage->getTable().add_column("Курс", 70);
	educatTblPage->getTable().add_column("Адрес", 43);
	educatTblPage->getTable().setShowRows(SHOW_ROW_TABLES);
	educatTblPage->add_item('1', "Перейти к странице", update_page_table);
	educatTblPage->add_item('2', "Посмотреть информацию о курсе", open_text, idEducatTxtPage);
	educatTblPage->setFileName(FILE_EDUCATION);
	app->add_page(educatTblPage);

	// Меню для администратора
	Page* adminPage = new Page("Администраторам");
	adminPage->add_item('1', "Редактировать информацию о вакансиях", goto_page_table, idVacanEditTblPage);
	adminPage->add_item('2', "Редактировать информацию о проф. обучении", goto_page_table, idEducatEditTblPage);
	app->add_page(adminPage);

	// Таблица с вакансиями для редактирования
	TablePage* vacanEditTblPage = new TablePage();
	*vacanEditTblPage = *vacanTblPage;	// Копирование полей
	vacanEditTblPage->setTitle("Редактирование информации о вакансиях");
	vacanEditTblPage->getTable().setShowRows(SHOW_ROW_TABLES - 1);
	vacanEditTblPage->add_item('3', "Добавить вакансию", insert_vacancy);
	vacanEditTblPage->add_item('4', "Изменить вакансию", update_vacancy);
	vacanEditTblPage->add_item('5', "Удалить вакансию",	delete_vacancy);
	vacanEditTblPage->add_item('8', "В главное меню", to_main);
	app->add_page(vacanEditTblPage);

	// Страница для редактирования вакансии
	EditPage* vacanEditPage = new EditPage(); 
	vacanEditPage->add_field("№");
	vacanEditPage->add_field("Дата", "(0?[1-9]|[12][0-9]|3[01])\\.(0?[1-9]|1[012])\\.((19|20)\\d\\d)"); // Шаблон просто нашел
	vacanEditPage->add_field("Должность");
	vacanEditPage->add_field("Сфера деятельности", "[a-яA-Яa-zA-Z,\\- ]*");
	vacanEditPage->add_field("Тип работы", "[a-яA-Яa-zA-Z ]*");
	vacanEditPage->add_field("Зарплата", "[0-9]*");
	vacanEditPage->add_field("Компания");
	vacanEditPage->add_field("Адрес");
	vacanEditPage->add_field("Контакты");
	vacanEditPage->add_field("Обязанности");
	vacanEditPage->add_field("Требования");
	vacanEditPage->add_field("Условия");
	app->add_page(vacanEditPage);
	// Отдельная страцица для чтения без команды "Сохранить изменение"
	EditPage* vacanTxtPage = new EditPage();
	*vacanTxtPage = *vacanEditPage;
	vacanTxtPage->add_item('8', "В главное меню", to_main);
	app->add_page(vacanTxtPage);
	vacanEditPage->add_item('1', "Сохранить изменения", save_table);

	// Таблица с курсами по проффесиональному обучению для редактирования
	TablePage* educatEditTblPage = new TablePage();
	*educatEditTblPage = *educatTblPage;
	educatEditTblPage->setTitle("Редактирование информации профeccиональном обучении");
	vacanEditTblPage->getTable().setShowRows(SHOW_ROW_TABLES - 1);
	educatEditTblPage->add_item('3', "Добавить информацию", insert_education);
	educatEditTblPage->add_item('4', "Изменить информацию", update_education);
	educatEditTblPage->add_item('5', "Удалить информацию", delete_education);
	educatEditTblPage->add_item('8', "В главное меню", to_main);
	app->add_page(educatEditTblPage);

	// Страница для редактирования информации о курсе профессионального обучения
	EditPage* educatEditPage = new EditPage();
	educatEditPage->add_field("№");
	educatEditPage->add_field("Курс");
	educatEditPage->add_field("Адрес");
	educatEditPage->add_field("Неименование центра");
	educatEditPage->add_field("Контакты");
	app->add_page(educatEditPage);
	// Отдельная страница для чтения, без команды "Сохранить изменение"
	EditPage* educatTxtPage = new EditPage();
	*educatTxtPage = *educatEditPage;
	educatTxtPage->add_item('8', "В главное меню", to_main);
	app->add_page(educatTxtPage);
	educatEditPage->add_item('1', "Сохранить изменения", save_table);

	// Вывод информации о программе
	EditPage* infoPage = new EditPage("Информация о программе");
	infoPage->add_field("Описание");
	infoPage->add_field("Версия");
	infoPage->add_field("Дата последнего изменения");
	infoPage->add_field("Автор");
	infoPage->setData(vector<string> {
			"Программа для электронной биржи труда.",
			"1.003",
			"28 марта 2020 г.",
			"студент группы №4832 Секунов А. Н."});
	app->add_page(infoPage);

	// Вывод текстовой информации
	EditPage* txtPage = new EditPage();
	txtPage->add_item('8', "В главное меню", to_main);
	app->add_page(txtPage);

	// Заполнение общих полей для всех страниц
	for (uint8_t i = 1; i < app->count(); i++)
	{
		(*app)[i].add_item('9', "Назад", come_back);
		(*app)[i].add_item('0', "Выйти из программы");
	}
}

// Устанавливает настройки для добавления
void set_insert(Application* app, uint8_t id_page, string title)
{
	// Переход на новую страницу
	app->setActivePage(id_page);
	app->getActivePage()->setTitle(title);
	// Установка отображения для добавления
	auto page_edit = dynamic_cast<EditPage*>(app->getActivePage());
	page_edit->setMode(EditPageMode::m_insert);
}

// Устанавливает настройки для изменения
void set_update(Application* app, uint8_t id_page, string title)
{
	// Получение данных о строке
	auto row = get_row(app);
	// Переход на новую страницу
	app->setActivePage(id_page);
	app->getActivePage()->setTitle(title);
	// Настройка данных на изменение
	auto page_edit = dynamic_cast<EditPage*>(app->getActivePage());
	page_edit->setMode(EditPageMode::m_update);
	page_edit->setData(row);
}

// Устанавливает настройки для удаления
void set_delete(Application* app, uint8_t id_page, string title)
{
	// Получение данных о строке
	auto row = get_row(app);
	// Переход на новую страницу
	app->setActivePage(id_page);
	app->getActivePage()->setTitle(title);
	// Настройка данных на удаление
	auto page_edit = dynamic_cast<EditPage*>(app->getActivePage());
	page_edit->setMode(EditPageMode::m_delete);
	page_edit->setData(row);
}

// Запрашивает номер строки и возвращает её из текущей таблицы
vector<string> get_row(Application * app)
{
	// Получение номера строки
	size_t i = app->enter_number();
	if (i > 0)
	{
		i--; // Нумерация в таблице с 1
		auto page_tbl = dynamic_cast<TablePage*>(app->getActivePage());

		// Проверка, что такой номер есть в строке
		if (i < page_tbl->getTable().countRow())
			return page_tbl->getTable()[i];
		else
			throw "Строки №" + to_string(i + 1) + " нет в таблице!";
	}
	else
		throw "Значение не определено!";
}

//--- Действия на выбор команды ---

// Переход на страницу администратора
void goto_admin(Application* app)
{
	cout << "  Для входа введите пароль: ";
	string pas;
	cin >> pas;
	// Проверка пароля администратора
	if (pas == PASSWORD)
	{
		app->setActivePage(idAdminPage);
		app->getActivePage()->setStatus("Успешная авторизация!");
	}
	else
		throw "Пароль неверный!";
}

// Переход на новую страницу
void goto_page_id(Application* app, uint8_t id)
{
	app->setActivePage(id);
	app->getActivePage()->setStatus("Осуществлен переход.");
}

// Переход на страницу с таблицей
void goto_page_table(Application* app, uint8_t id)	
{
	app->setActivePage(id);
	app->getActivePage()->setStatus("Осуществлен переход.");

	auto page_tbl = dynamic_cast<TablePage*>(app->getActivePage());
	// Заполнение таблицы данными из файла
	FileService file(page_tbl->getFileName());
	file.fill_table(page_tbl->getTable());
}

// Добавление информации о вакансии
void insert_vacancy(Application* app)
{
	set_insert(app, idVacanEditPage, "Добавление новой вакансии");
}

// Изменение информации о вакансии
void update_vacancy(Application* app)
{
	std::cout << "  Введите номер изменяемой вакансии: ";
	set_update(app, idVacanEditPage, "Изменение информации о вакансии");
}

// Удаление информации о вакансии
void delete_vacancy(Application* app)
{
	std::cout << "  Введите номер удаляемой вакансии: ";
	set_delete(app, idVacanEditPage, "Удаление информации о вакансии");
}

// Добавление информации о курсе
void insert_education(Application* app)
{
	set_insert(app, idEducatEditPage, "Добавление нового курса");
}

// Изменение информации о курсе
void update_education(Application* app)
{
	std::cout << "  Введите номер изменяемого курса: ";
	set_update(app, idEducatEditPage, "Изменение информации о курсе");
}

// Удаление информации о курсе
void delete_education(Application* app)
{
	std::cout << "  Введите номер удаляемого курса: ";
	set_delete(app, idEducatEditPage, "Удаление информации о курсе");
}

// Обновляет страницу таблицы
void update_page_table(Application* app)
{
	cout << "  Введите номер страницы: ";
	size_t i = app->enter_number();
	// Проверка номера
	auto page_tbl = dynamic_cast<TablePage*>(app->getActivePage());
	if (page_tbl->getTable().check_number_page(i))
		page_tbl->getTable().setNumberPage(i);
	else
		throw "Страницы номер " + to_string(i) + " не существует!";
}

// Сохраняет данные в файл
void save_table(Application* app)
{
	auto page_edit = dynamic_cast<EditPage*>(app->getActivePage());
	app->come_back();
	auto page_tbl = dynamic_cast<TablePage*>(app->getActivePage());
	// Получает измененые данные
	vector<string> row = page_edit->getData();
	size_t i = 0;
	//Выбор изменения 
	switch (page_edit->getMode())
	{
	case EditPageMode::m_insert:	// Добавление
		row[0] = to_string(page_tbl->getTable().countRow() + 1); // №
		page_tbl->getTable().add_row(row);
		page_tbl->setStatus("Запись успешно добавлена.");
		break;
	case EditPageMode::m_update:	// Изменение
		i = atoi(row[0].c_str()) - 1;
		page_tbl->getTable()[i] = row;
		page_tbl->setStatus("Запись успешно изменена.");
		break;
	case EditPageMode::m_delete:	// Удаление
		i = atoi(row[0].c_str()) - 1;
		page_tbl->getTable().delete_row(i);
		page_tbl->setStatus("Запись успешно удалена.");
		break;
	default:
		throw "Не определен тип изменения!";
	};
	// Сохранение изменений в файл
	FileService file(page_tbl->getFileName());
	file.save_table(page_tbl->getTable());
}

// Отображает текст страницы
void open_text(Application* app, uint8_t id)
{
	std::cout << "  Укажите номер строки для просмотра: ";
	// Получение данных о строке
	auto row = get_row(app);
	// Получения заголовка таблицы
	auto page_tbl = dynamic_cast<TablePage*>(app->getActivePage());
	string title = page_tbl->getTitle();
	// Переход на новую страницу
	app->setActivePage(id);
	app->getActivePage()->setTitle(title);
	// Установка отображения для чтения
	auto page_edit = dynamic_cast<EditPage*>(app->getActivePage());
	page_edit->setMode(EditPageMode::m_read);
	page_edit->setData(row);
}

// Возвращает на одну страницу назад 
void come_back(Application* app)
{
	std::string message;
	auto page_edit = dynamic_cast<EditPage*>(app->getActivePage());
	if (page_edit != nullptr && page_edit->getTitle() != "Информация о программе")
		switch (page_edit->getMode())
		{
		case EditPageMode::m_insert:
			message = "Отмена добавления.";
			break;
		case EditPageMode::m_update:
			message = "Отмена изменения.";
			break;
		case EditPageMode::m_delete:
			message = "Отмена удаления.";
			break;
		case EditPageMode::m_read:
			message = "Возврат к списку.";
			break;
		}
	else
		message = "Возврат на предыдущую страницу.";
	app->come_back();
	app->getActivePage()->setStatus(message);
}

// Переходит в главное меню
void to_main(Application* app)
{
	app->to_main();
	app->getActivePage()->setStatus("Возврат в главное меню.");
}