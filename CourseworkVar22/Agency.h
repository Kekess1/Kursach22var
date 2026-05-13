#pragma once
#include "CandidateList.h"
#include <string>

// Класс кадрового агентства — главный управляющий класс
// (реализует ведение информационной базы + сохранение/загрузку с шифрованием).
class Agency {
private:
    std::string _title;     // Название агентства
    CandidateList* _list;   // Указатель на список соискателей
    std::string _key;       // Ключ шифрования по умолчанию

public:
    Agency(const std::string& title = "Кадровое агентство", 
           const std::string& key = "VAR22_KEY");
    ~Agency();

    // Методы ведения информационной базы
    void addCandidate(Candidate* c);
    bool removeCandidate(long long id);
    bool hasCandidate(long long id) const;
    Candidate* findCandidate(long long id) const;
    void showCandidates() const;

    // Диалог изменения данных соискателя по учётному номеру
    bool showCandidateChangeDialog(long long id);

    // Задачи информационного поиска по варианту 22
    void var22query1(const std::string& spec) const;          // (1) на вакансию
    void var22query2(const std::string& spec) const;          // (2) по специальности
    int  var22query3(const std::string& spec, int minExp) const; // (3) количество со стажем

    // Работа с файлом (с шифрованием)
    bool saveAll(const std::string& filename) const;
    bool loadAll(const std::string& filename);

    void setKey(const std::string& k) { _key = k; }
    const std::string& getKey() const { return _key; }

    int size() const { return _list->size(); }
};
