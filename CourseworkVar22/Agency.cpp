#include "Agency.h"
#include "Crypto.h"
#include <iostream>
#include <limits>

Agency::Agency(const std::string& title, const std::string& key)
    : _title(title), _key(key) {
    _list = new CandidateList();
}

Agency::~Agency() {
    delete _list;
}

void Agency::addCandidate(Candidate* c) {
    _list->addItem(c);
}

bool Agency::removeCandidate(long long id) {
    return _list->removeItem(id);
}

bool Agency::hasCandidate(long long id) const {
    return _list->getById(id) != nullptr;
}

Candidate* Agency::findCandidate(long long id) const {
    return _list->getById(id);
}

void Agency::showCandidates() const {
    std::cout << "=== БАЗА ДАННЫХ \"" << _title << "\" ===" << std::endl;
    _list->showAll();
}

bool Agency::showCandidateChangeDialog(long long id) {
    Candidate* c = _list->getById(id);
    if (!c) {
        std::cout << "Соискатель с ID " << id << " не найден." << std::endl;
        return false;
    }
    std::cout << "Текущие данные соискателя:" << std::endl;
    std::cout << "  " << *c << std::endl;
    std::cout << "Какое поле изменить?" << std::endl;
    std::cout << "  1 - Фамилия      (только буквы)" << std::endl;
    std::cout << "  2 - Имя          (только буквы)" << std::endl;
    std::cout << "  3 - Отчество     (только буквы)" << std::endl;
    std::cout << "  4 - Дата рождения (ДД.ММ.ГГГГ, не позже 03.06.2026)" << std::endl;
    std::cout << "  5 - Пол          (0 = Ж, 1 = М)" << std::endl;
    std::cout << "  6 - Образование  (только буквы)" << std::endl;
    std::cout << "  7 - Специальность (только буквы)" << std::endl;
    std::cout << "  8 - Стаж работы  (целое число от 0 до 100)" << std::endl;
    std::cout << "Введите номер поля: ";
    int field;
    if (!(std::cin >> field)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Некорректный ввод." << std::endl;
        return false;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Введите новое значение: ";
    std::string val;
    std::getline(std::cin, val);

    bool ok = _list->changeItem(id, field, val);
    if (ok) std::cout << "Изменение выполнено успешно." << std::endl;
    else    std::cout << "Не удалось выполнить изменение (некорректные данные)." << std::endl;
    return ok;
}

void Agency::var22query1(const std::string& spec) const {
    _list->querySpecialty(spec);
}

void Agency::var22query2(const std::string& spec) const {
    _list->queryBySpec(spec);
}

int Agency::var22query3(const std::string& spec, int minExp) const {
    int n = _list->countSpecExperience(spec, minExp);
    std::cout << "Количество претендентов специальности '" << spec
              << "' со стажем >= " << minExp << " лет: " << n << std::endl;
    return n;
}

bool Agency::saveAll(const std::string& filename) const {
    std::string data = _list->exportAll();
    if (!Crypto::saveEncryptedFile(filename, data, _key)) {
        std::cerr << "Ошибка сохранения файла '" << filename << "'." << std::endl;
        return false;
    }
    std::cout << "База данных сохранена в зашифрованный файл '" << filename
              << "' (" << _list->size() << " записей)." << std::endl;
    return true;
}

bool Agency::loadAll(const std::string& filename) {
    std::string data;
    if (!Crypto::loadEncryptedFile(filename, data, _key)) {
        std::cerr << "Файл '" << filename << "' не найден или недоступен." << std::endl;
        return false;
    }
    _list->importAll(data);
    std::cout << "База данных загружена из файла '" << filename
              << "' (" << _list->size() << " записей)." << std::endl;
    return true;
}
