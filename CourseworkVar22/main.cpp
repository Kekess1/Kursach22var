#include "Agency.h"
#include "Crypto.h"
#include <iostream>
#include <string>
#include <limits>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

// Очистка экрана
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Пауза в консоли
void pause() {
    std::cout << "\nНажмите Enter для продолжения...";
    // На всякий случай: если в буфере остался '\n' от предыдущего std::cin >>
    if (std::cin.peek() == '\n') {
        std::cin.ignore();
    }
    std::cin.get();
}

// ===================== Валидация пользовательского ввода =====================

// Удаление пробелов в начале и в конце строки
static std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Проверка, что в строке нет цифр и нет других недопустимых символов.
// Допускаются: буквы русские и латинские, пробел, дефис, точка.
// Реализация работает с UTF-8: байт 0xC0..0xFF — начало многобайтовой
// последовательности кириллицы; такие байты считаем «буквенными».
static bool isOnlyLetters(const std::string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        // Цифры — категорически запрещены
        if (c >= '0' && c <= '9') return false;
        // Допустимые ASCII-символы: латинские буквы, пробел, дефис, точка
        if (c < 0x80) {
            bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')
                      || c == ' ' || c == '-' || c == '.';
            if (!ok) return false;
        }
        // Многобайтные UTF-8 символы (в основном кириллица) — считаем буквами.
        // Полная Unicode-категоризация требует ICU, но для практических
        // целей этой проверки достаточно.
    }
    return true;
}

// Ввод непустой строки, состоящей только из букв (и пробелов/дефисов/точек)
static std::string inputLettersOnly(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        std::getline(std::cin, line);
        line = trim(line);
        if (line.empty()) {
            std::cout << "  Ошибка: поле не может быть пустым. Повторите ввод." << std::endl;
            continue;
        }
        if (!isOnlyLetters(line)) {
            std::cout << "  Ошибка: разрешены только буквы (без цифр и спецсимволов). "
                         "Повторите ввод." << std::endl;
            continue;
        }
        return line;
    }
}

// Максимально допустимая дата рождения (граничное значение по заданию)
static const Date MAX_BIRTH_DATE(3, 6, 2026); // 03.06.2026

// Ввод соискателя с клавиатуры
Candidate* inputCandidate() {
    long long id;
    std::string sdate;
    int gender, experience;

    std::cout << "Введите учётный номер (целое число): ";
    while (!(std::cin >> id)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Ошибка: ожидается целое число. Повторите: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Поля ФИО — только буквы, не пустые
    std::string sname = inputLettersOnly("Фамилия  (только буквы): ");
    std::string fname = inputLettersOnly("Имя      (только буквы): ");
    std::string mname = inputLettersOnly("Отчество (только буквы): ");

    // Дата рождения: корректный формат + не позже 03.06.2026
    while (true) {
        std::cout << "Дата рождения (формат ДД.ММ.ГГГГ, не позже 03.06.2026): ";
        std::getline(std::cin, sdate);
        if (!Date::isValid(sdate)) {
            std::cout << "  Ошибка: некорректный формат или несуществующая дата." << std::endl;
            continue;
        }
        Date bdate(sdate);
        if (bdate > MAX_BIRTH_DATE) {
            std::cout << "  Ошибка: дата рождения не может быть позже "
                      << MAX_BIRTH_DATE << "." << std::endl;
            continue;
        }
        break;
    }

    // Пол
    while (true) {
        std::cout << "Пол (0 = Ж, 1 = М): ";
        if (std::cin >> gender && (gender == 0 || gender == 1)) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Ошибка: допустимы только значения 0 или 1." << std::endl;
    }

    // Образование и специальность — только буквы, не пустые
    std::string education = inputLettersOnly(
        "Образование    (только буквы, например: высшее / среднее): ");
    std::string specialty = inputLettersOnly(
        "Специальность  (только буквы, например: программист): ");

    // Стаж работы
    while (true) {
        std::cout << "Стаж работы, лет (целое неотрицательное число): ";
        if (std::cin >> experience && experience >= 0 && experience <= 100) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Ошибка: ожидается число от 0 до 100." << std::endl;
    }

    return new Candidate(id, sname, fname, mname, Date(sdate), gender,
                         education, specialty, experience);
}

void printMenu() {
    std::cout << "\n=== КАДРОВОЕ АГЕНТСТВО (вариант 22) ===" << std::endl;
    std::cout << "1.  Показать всех соискателей" << std::endl;
    std::cout << "2.  Добавить нового соискателя" << std::endl;
    std::cout << "3.  Удалить соискателя по ID" << std::endl;
    std::cout << "4.  Изменить данные соискателя" << std::endl;
    std::cout << "5.  Найти соискателя по ID" << std::endl;
    std::cout << "---  Задачи информационного поиска (по варианту 22) ---" << std::endl;
    std::cout << "6.  Список претендентов на определённую вакансию" << std::endl;
    std::cout << "7.  Список претендентов определённой специальности" << std::endl;
    std::cout << "8.  Количество претендентов спец-сти со стажем >= N" << std::endl;
    std::cout << "--- Работа с файлами ---" << std::endl;
    std::cout << "9.  Сохранить базу в зашифрованный файл" << std::endl;
    std::cout << "10. Загрузить базу из зашифрованного файла" << std::endl;
    std::cout << "11. Загрузить демо-данные" << std::endl;
    std::cout << "0.  Выход" << std::endl;
    std::cout << "Выбор: ";
}

// Заполнение демо-данными для быстрой проверки
void loadDemoData(Agency& agency) {
    agency.addCandidate(new Candidate(1001, "Иванов",   "Иван",      "Иванович",
        Date("15.03.1985"), 1, "высшее", "Программист", 8));
    agency.addCandidate(new Candidate(1002, "Петров",   "Пётр",      "Петрович",
        Date("22.07.1990"), 1, "высшее", "Программист", 4));
    agency.addCandidate(new Candidate(1003, "Сидорова", "Анна",      "Сергеевна",
        Date("05.11.1988"), 0, "высшее", "Бухгалтер",   12));
    agency.addCandidate(new Candidate(1004, "Кузнецов", "Алексей",   "Викторович",
        Date("12.01.1992"), 1, "среднее", "Программист", 2));
    agency.addCandidate(new Candidate(1005, "Смирнова", "Елена",     "Александровна",
        Date("30.09.1983"), 0, "высшее", "Бухгалтер",   15));
    agency.addCandidate(new Candidate(1006, "Морозов",  "Дмитрий",   "Олегович",
        Date("18.06.1995"), 1, "высшее", "Программист", 11));
    agency.addCandidate(new Candidate(1007, "Васильева","Мария",     "Игоревна",
        Date("03.12.1991"), 0, "высшее", "Менеджер",    6));
    std::cout << "Загружено 7 демо-записей." << std::endl;
}

int main() {
#ifdef _WIN32
    // Поддержка кириллицы в консоли Windows
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    Agency agency("Кадровое агентство 'Профи'", "VAR22_KEY_2026");

    int choice = -1;
    while (choice != 0) {
        clearScreen();
        std::cout << "ПРОГРАММА \"КАДРОВОЕ АГЕНТСТВО\" (КУРСОВАЯ РАБОТА, ВАРИАНТ 22)" << std::endl;
        std::cout << "Дисциплина: Языки программирования. РТУ МИРЭА, кафедра КБ-2." << std::endl;
        std::cout << "Записей в базе: " << agency.size() << std::endl;

        printMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Некорректный выбор пункта меню." << std::endl;
            pause();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        try {
            switch (choice) {
            case 1:
                clearScreen();
                std::cout << "=== СПИСОК СОИСКАТЕЛЕЙ ===" << std::endl << std::endl;
                agency.showCandidates();
                break;

            case 2: {
                clearScreen();
                std::cout << "=== ДОБАВЛЕНИЕ НОВОГО СОИСКАТЕЛЯ ===" << std::endl << std::endl;
                Candidate* c = inputCandidate();
                if (agency.hasCandidate(c->getId())) {
                    std::cout << "Соискатель с ID " << c->getId() << " уже существует." << std::endl;
                    delete c;
                } else {
                    agency.addCandidate(c);
                    std::cout << "Соискатель успешно добавлен." << std::endl;
                }
                break;
            }

            case 3: {
                clearScreen();
                std::cout << "=== УДАЛЕНИЕ СОИСКАТЕЛЯ ===" << std::endl << std::endl;
                std::cout << "Введите ID для удаления: ";
                long long id;
                if (std::cin >> id) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    if (agency.removeCandidate(id))
                        std::cout << "Запись удалена." << std::endl;
                    else
                        std::cout << "Запись не найдена." << std::endl;
                } else {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Некорректный ввод." << std::endl;
                }
                break;
            }

            case 4: {
                clearScreen();
                std::cout << "=== ИЗМЕНЕНИЕ ДАННЫХ СОИСКАТЕЛЯ ===" << std::endl << std::endl;
                std::cout << "Введите ID соискателя для изменения: ";
                long long id;
                if (std::cin >> id) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    agency.showCandidateChangeDialog(id);
                } else {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Некорректный ввод." << std::endl;
                }
                break;
            }

            case 5: {
                clearScreen();
                std::cout << "=== ПОИСК СОИСКАТЕЛЯ ПО ID ===" << std::endl << std::endl;
                std::cout << "Введите ID для поиска: ";
                long long id;
                if (std::cin >> id) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    Candidate* c = agency.findCandidate(id);
                    if (c) {
                        c->fullIntroduce();
                        std::cout << std::endl;
                    } else {
                        std::cout << "Соискатель с ID " << id << " не найден." << std::endl;
                    }
                } else {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Некорректный ввод." << std::endl;
                }
                break;
            }

            case 6: {
                clearScreen();
                std::cout << "=== ПРЕТЕНДЕНТЫ НА ВАКАНСИЮ (задача 1 варианта 22) ===" << std::endl << std::endl;
                std::cout << "Введите название вакансии (специальность): ";
                std::string spec;
                std::getline(std::cin, spec);
                std::cout << std::endl;
                agency.var22query1(spec);
                break;
            }

            case 7: {
                clearScreen();
                std::cout << "=== ПРЕТЕНДЕНТЫ ПО СПЕЦИАЛЬНОСТИ (задача 2 варианта 22) ===" << std::endl << std::endl;
                std::cout << "Введите специальность: ";
                std::string spec;
                std::getline(std::cin, spec);
                std::cout << std::endl;
                agency.var22query2(spec);
                break;
            }

            case 8: {
                clearScreen();
                std::cout << "=== КОЛИЧЕСТВО ПРЕТЕНДЕНТОВ ПО СТАЖУ (задача 3 варианта 22) ===" << std::endl << std::endl;
                std::cout << "Специальность: ";
                std::string spec;
                std::getline(std::cin, spec);
                std::cout << "Минимальный стаж, лет: ";
                int e;
                if (std::cin >> e) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << std::endl;
                    agency.var22query3(spec, e);
                } else {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Некорректный ввод." << std::endl;
                }
                break;
            }

            case 9: {
                clearScreen();
                std::cout << "=== СОХРАНЕНИЕ БАЗЫ В ЗАШИФРОВАННЫЙ ФАЙЛ ===" << std::endl << std::endl;
                std::cout << "Имя файла для сохранения [database.enc]: ";
                std::string fn;
                std::getline(std::cin, fn);
                if (fn.empty()) fn = "database.enc";
                std::cout << std::endl;
                agency.saveAll(fn);
                break;
            }

            case 10: {
                clearScreen();
                std::cout << "=== ЗАГРУЗКА БАЗЫ ИЗ ЗАШИФРОВАННОГО ФАЙЛА ===" << std::endl << std::endl;
                std::cout << "Имя файла для загрузки [database.enc]: ";
                std::string fn;
                std::getline(std::cin, fn);
                if (fn.empty()) fn = "database.enc";
                std::cout << std::endl;
                agency.loadAll(fn);
                break;
            }

            case 11:
                clearScreen();
                std::cout << "=== ЗАГРУЗКА ДЕМОНСТРАЦИОННЫХ ДАННЫХ ===" << std::endl << std::endl;
                loadDemoData(agency);
                break;

            case 0:
                clearScreen();
                std::cout << "Завершение работы программы." << std::endl;
                break;

            default:
                std::cout << "Неизвестный пункт меню." << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << std::endl;
        } catch (...) {
            std::cerr << "Неизвестная ошибка." << std::endl;
        }

        // Пауза перед возвратом в меню (кроме выхода)
        if (choice != 0) {
            pause();
        }
    }

    return 0;
}
