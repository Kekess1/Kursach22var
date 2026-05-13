#include "Candidate.h"
#include <sstream>
#include <iomanip>

// ===================== Date =====================
Date::Date() : day(1), mon(1), year(2000) {}

Date::Date(int d, int m, int y) {
    if (isValid(d, m, y)) {
        day = d; mon = m; year = y;
    } else {
        day = 1; mon = 1; year = 2000;
    }
}

Date::Date(const std::string& sdate) {
    if (isValid(sdate)) {
        int d, m, y;
        char dot1, dot2;
        std::istringstream iss(sdate);
        iss >> d >> dot1 >> m >> dot2 >> y;
        day = d; mon = m; year = y;
    } else {
        day = 1; mon = 1; year = 2000;
    }
}

void Date::setDate(int d, int m, int y) {
    if (isValid(d, m, y)) { day = d; mon = m; year = y; }
}

int Date::isValid(int d, int m, int y) {
    if (y < 1900 || y > 2100) return 0;
    if (m < 1 || m > 12) return 0;
    int daysInMonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    if (leap) daysInMonth[1] = 29;
    if (d < 1 || d > daysInMonth[m-1]) return 0;
    return 1;
}

int Date::isValid(const std::string& sdate) {
    int d, m, y;
    char dot1, dot2;
    std::istringstream iss(sdate);
    if (!(iss >> d >> dot1 >> m >> dot2 >> y)) return 0;
    if (dot1 != '.' || dot2 != '.') return 0;
    return isValid(d, m, y);
}

int Date::age(const Date& current) const {
    int a = current.year - year;
    if (current.mon < mon || (current.mon == mon && current.day < day)) a--;
    return a;
}

std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << day << "."
        << std::setw(2) << std::setfill('0') << mon << "."
        << year;
    return oss.str();
}

std::ostream& operator<<(std::ostream& os, const Date& d) {
    os << d.toString();
    return os;
}

// Операторы сравнения дат (для проверки попадания в диапазон)
bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (mon  != other.mon)  return mon  < other.mon;
    return day < other.day;
}

bool Date::operator==(const Date& other) const {
    return year == other.year && mon == other.mon && day == other.day;
}

bool Date::operator<=(const Date& other) const { return *this <  other || *this == other; }
bool Date::operator>(const Date& other) const  { return !(*this <= other); }
bool Date::operator>=(const Date& other) const { return !(*this <  other); }

// ===================== Person =====================
Person::Person() : _sname(""), _fname(""), _mname(""), _bdate(), _gender(1) {}

Person::Person(const std::string& sname, const std::string& fname,
               const std::string& mname, const Date& bdate, int gender)
    : _sname(sname), _fname(fname), _mname(mname), _bdate(bdate), _gender(gender) {}

Person::~Person() {}

std::string Person::getFIO() const {
    return _sname + " " + _fname + " " + _mname;
}

void Person::fullIntroduce() const {
    std::cout << "ФИО: " << getFIO()
              << ", дата рождения: " << _bdate
              << ", пол: " << (_gender == 1 ? "М" : "Ж");
}

// ===================== Candidate =====================
Candidate::Candidate()
    : Person(), _id(0), _education(""), _specialty(""), _experience(0) {}

Candidate::Candidate(long long id,
                     const std::string& sname, const std::string& fname,
                     const std::string& mname, const Date& bdate, int gender,
                     const std::string& education, const std::string& specialty,
                     int experience)
    : Person(sname, fname, mname, bdate, gender),
      _id(id), _education(education), _specialty(specialty), _experience(experience) {}

Candidate::~Candidate() {}

void Candidate::fullIntroduce() const {
    std::cout << "[ID " << _id << "] ";
    Person::fullIntroduce();
    std::cout << ", образование: " << _education
              << ", специальность: " << _specialty
              << ", стаж: " << _experience << " лет";
}

// Сериализация: поля разделены символом '|'
std::string Candidate::dataForExport() const {
    std::ostringstream oss;
    oss << _id << "|"
        << _sname << "|"
        << _fname << "|"
        << _mname << "|"
        << _bdate.toString() << "|"
        << _gender << "|"
        << _education << "|"
        << _specialty << "|"
        << _experience;
    return oss.str();
}

void Candidate::loadFromString(const std::string& line) {
    std::istringstream iss(line);
    std::string token;
    int field = 0;
    while (std::getline(iss, token, '|')) {
        switch (field) {
        case 0: _id = std::stoll(token); break;
        case 1: _sname = token; break;
        case 2: _fname = token; break;
        case 3: _mname = token; break;
        case 4: _bdate = Date(token); break;
        case 5: _gender = std::stoi(token); break;
        case 6: _education = token; break;
        case 7: _specialty = token; break;
        case 8: _experience = std::stoi(token); break;
        }
        field++;
    }
}

bool Candidate::operator==(const Candidate& other) const {
    return _id == other._id;
}

std::ostream& operator<<(std::ostream& os, const Candidate& c) {
    os << "[ID " << c._id << "] " << c.getFIO()
       << " (" << c._bdate << ", " << (c._gender == 1 ? "М" : "Ж") << ")"
       << "; образование: " << c._education
       << "; специальность: " << c._specialty
       << "; стаж: " << c._experience << " лет";
    return os;
}
