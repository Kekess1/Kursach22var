#include "CandidateList.h"
#include <iostream>
#include <sstream>

CandidateList::CandidateList() : head(nullptr), length(0) {}

CandidateList::~CandidateList() {
    clear();
}

void CandidateList::clear() {
    Node* cur = head;
    while (cur) {
        Node* nxt = cur->next;
        delete cur->data;
        delete cur;
        cur = nxt;
    }
    head = nullptr;
    length = 0;
}

void CandidateList::addItem(Candidate* c) {
    Node* node = new Node(c);
    if (!head) {
        head = node;
    } else {
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }
    length++;
}

bool CandidateList::removeItem(long long id) {
    Node* cur = head;
    Node* prev = nullptr;
    while (cur) {
        if (cur->data->getId() == id) {
            if (prev) prev->next = cur->next;
            else head = cur->next;
            delete cur->data;
            delete cur;
            length--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

Candidate* CandidateList::getById(long long id) const {
    Node* cur = head;
    while (cur) {
        if (cur->data->getId() == id) return cur->data;
        cur = cur->next;
    }
    return nullptr;
}

// Локальные хелперы валидации — продублированы здесь для самодостаточности модуля.
namespace {
    std::string trimStr(const std::string& s) {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return "";
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }
    bool onlyLetters(const std::string& s) {
        if (s.empty()) return false;
        for (size_t i = 0; i < s.size(); ++i) {
            unsigned char c = static_cast<unsigned char>(s[i]);
            if (c >= '0' && c <= '9') return false;
            if (c < 0x80) {
                bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')
                          || c == ' ' || c == '-' || c == '.';
                if (!ok) return false;
            }
        }
        return true;
    }
    // Максимально допустимая дата рождения по заданию
    const Date MAX_BIRTH_DATE_CHECK(3, 6, 2026);
}

bool CandidateList::changeItem(long long id, int field, const std::string& newValue) {
    Candidate* c = getById(id);
    if (!c) return false;
    try {
        // Поля 1, 2, 3, 6, 7 — текстовые: непустые, только буквы
        if (field == 1 || field == 2 || field == 3 || field == 6 || field == 7) {
            std::string val = trimStr(newValue);
            if (!onlyLetters(val)) return false;
            switch (field) {
            case 1: c->setSname(val); break;
            case 2: c->setFname(val); break;
            case 3: c->setMname(val); break;
            case 6: c->setEducation(val); break;
            case 7: c->setSpecialty(val); break;
            }
            return true;
        }
        switch (field) {
        case 4: {
            if (!Date::isValid(newValue)) return false;
            Date d(newValue);
            if (d > MAX_BIRTH_DATE_CHECK) return false; // не позже 03.06.2026
            c->setBdate(d);
            break;
        }
        case 5: {
            int g = std::stoi(newValue);
            if (g != 0 && g != 1) return false;
            c->setGender(g);
            break;
        }
        case 8: {
            int e = std::stoi(newValue);
            if (e < 0 || e > 100) return false;
            c->setExperience(e);
            break;
        }
        default: return false;
        }
    } catch (...) {
        return false;
    }
    return true;
}

void CandidateList::showAll() const {
    if (!head) {
        std::cout << "База соискателей пуста." << std::endl;
        return;
    }
    std::cout << "Всего записей: " << length << std::endl;
    std::cout << std::string(80, '-') << std::endl;
    Node* cur = head;
    int i = 1;
    while (cur) {
        std::cout << i << ". " << *(cur->data) << std::endl;
        cur = cur->next;
        i++;
    }
    std::cout << std::string(80, '-') << std::endl;
}

// (1) список претендентов на определённую вакансию (по специальности)
void CandidateList::querySpecialty(const std::string& spec) const {
    std::cout << "Претенденты на вакансию '" << spec << "':" << std::endl;
    Node* cur = head;
    int found = 0;
    while (cur) {
        if (cur->data->getSpecialty() == spec) {
            std::cout << "  - " << *(cur->data) << std::endl;
            found++;
        }
        cur = cur->next;
    }
    if (!found) std::cout << "  Не найдено." << std::endl;
    else std::cout << "Всего найдено: " << found << std::endl;
}

// (2) то же, что и (1), для семантики "зарегистрированные претенденты определённой специальности"
void CandidateList::queryBySpec(const std::string& spec) const {
    std::cout << "Зарегистрированные претенденты со специальностью '" << spec << "':" << std::endl;
    Node* cur = head;
    int found = 0;
    while (cur) {
        if (cur->data->getSpecialty() == spec) {
            std::cout << "  - " << *(cur->data) << std::endl;
            found++;
        }
        cur = cur->next;
    }
    if (!found) std::cout << "  Не найдено." << std::endl;
    else std::cout << "Всего найдено: " << found << std::endl;
}

// (3) количество претендентов определённой специальности со стажем >= minExp
int CandidateList::countSpecExperience(const std::string& spec, int minExp) const {
    int count = 0;
    Node* cur = head;
    while (cur) {
        if (cur->data->getSpecialty() == spec &&
            cur->data->getExperience() >= minExp) {
            count++;
        }
        cur = cur->next;
    }
    return count;
}

std::string CandidateList::exportAll() const {
    std::ostringstream oss;
    Node* cur = head;
    while (cur) {
        oss << cur->data->dataForExport() << "\n";
        cur = cur->next;
    }
    return oss.str();
}

void CandidateList::importAll(const std::string& data) {
    clear();
    std::istringstream iss(data);
    std::string line;
    while (std::getline(iss, line)) {
        if (line.empty()) continue;
        Candidate* c = new Candidate();
        c->loadFromString(line);
        addItem(c);
    }
}
