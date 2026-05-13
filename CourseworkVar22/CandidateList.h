#pragma once
#include "Candidate.h"
#include <string>

// Узел односвязного списка
struct Node {
    Candidate* data;
    Node* next;
    Node(Candidate* d) : data(d), next(nullptr) {}
};

// Класс динамического линейного списка соискателей
class CandidateList {
private:
    Node* head;
    int length;

public:
    CandidateList();
    ~CandidateList();

    int size() const { return length; }
    bool empty() const { return head == nullptr; }

    // Операции по ведению базы
    void addItem(Candidate* c);                       // добавление в конец
    bool removeItem(long long id);                    // удаление по учётному номеру
    Candidate* getById(long long id) const;           // поиск по учётному номеру
    bool changeItem(long long id, int field,
                    const std::string& newValue);     // изменение поля

    // Вывод всех записей в консоль
    void showAll() const;

    // Задачи информационного поиска (по варианту 22)
    void querySpecialty(const std::string& spec) const;  // (1) претенденты по специальности (на вакансию)
    void queryBySpec(const std::string& spec) const;     // (2) зарегистрированные претенденты определённой специальности
    int  countSpecExperience(const std::string& spec,
                             int minExp) const;          // (3) число претендентов с заданным стажем

    // Работа с файлами (содержимое всех записей в одной строке)
    std::string exportAll() const;
    void importAll(const std::string& data);
    void clear();

    // Итерация для внешних задач
    Node* getHead() const { return head; }
};
