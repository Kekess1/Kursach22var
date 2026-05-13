#pragma once
#include <string>
#include <iostream>

// Класс даты (используется как дата рождения)
class Date {
private:
    int day;
    int mon;
    int year;
public:
    Date();
    Date(int d, int m, int y);
    Date(const std::string& sdate); // конструктор из строки "ДД.ММ.ГГГГ"

    int getDay() const { return day; }
    int getMon() const { return mon; }
    int getYear() const { return year; }

    void setDate(int d, int m, int y);

    static int isValid(int d, int m, int y);          // проверка корректности по полям
    static int isValid(const std::string& sdate);     // проверка корректности по строке

    int age(const Date& current) const;               // возраст по отношению к дате

    std::string toString() const;                     // вывод в формате ДД.ММ.ГГГГ
    friend std::ostream& operator<<(std::ostream& os, const Date& d);

    // Перегрузка операторов сравнения дат (для проверки диапазонов)
    bool operator<=(const Date& other) const;
    bool operator>=(const Date& other) const;
    bool operator<(const Date& other) const;
    bool operator>(const Date& other) const;
    bool operator==(const Date& other) const;
};

// Базовый класс — человек (общие персональные данные)
class Person {
protected:
    std::string _sname;   // Фамилия
    std::string _fname;   // Имя
    std::string _mname;   // Отчество
    Date _bdate;          // Дата рождения
    int _gender;          // Пол: 0 = Ж, 1 = М

public:
    Person();
    Person(const std::string& sname, const std::string& fname,
           const std::string& mname, const Date& bdate, int gender);
    virtual ~Person();

    std::string getFIO() const;
    Date getBdate() const { return _bdate; }
    int getGender() const { return _gender; }

    void setSname(const std::string& s) { _sname = s; }
    void setFname(const std::string& s) { _fname = s; }
    void setMname(const std::string& s) { _mname = s; }
    void setBdate(const Date& d) { _bdate = d; }
    void setGender(int g) { _gender = g; }

    // Полиморфный метод
    virtual void fullIntroduce() const;
};

// Класс соискателя — наследует Person
class Candidate : public Person {
private:
    long long _id;            // Учётный номер
    std::string _education;   // Образование (среднее/высшее/...)
    std::string _specialty;   // Специальность
    int _experience;          // Стаж работы в годах

public:
    Candidate();
    Candidate(long long id,
              const std::string& sname, const std::string& fname,
              const std::string& mname, const Date& bdate, int gender,
              const std::string& education, const std::string& specialty,
              int experience);
    ~Candidate() override;

    long long getId() const { return _id; }
    std::string getEducation() const { return _education; }
    std::string getSpecialty() const { return _specialty; }
    int getExperience() const { return _experience; }

    void setId(long long id) { _id = id; }
    void setEducation(const std::string& s) { _education = s; }
    void setSpecialty(const std::string& s) { _specialty = s; }
    void setExperience(int e) { _experience = e; }

    // Полиморфизм: переопределяем
    void fullIntroduce() const override;

    // Сериализация (для записи в файл и шифрования)
    std::string dataForExport() const;
    void loadFromString(const std::string& line);

    // Перегрузка операторов
    bool operator==(const Candidate& other) const; // сравнение по id
    friend std::ostream& operator<<(std::ostream& os, const Candidate& c);
};
