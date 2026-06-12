#include "Student.h"

// ==================== Реализация класса Student ====================

// ================= КОНСТРУКТОРЫ И ДЕСТРУКТОР =================

// конструктор (по умолчанию)
Student::Student() : name(""), rating(0) {}

// конструктор с именем (рейтинг 0)
Student::Student(const std::string& name) : name(name), rating(0) {}

// конструктор копирования
Student::Student(const Student& other) : name(other.name), rating(other.rating) {}

// деструктор
Student::~Student() {}


// ================= ГЕТТЕРЫ =================
std::string Student::getName() const {  // получить имя
    return name;
}

int Student::getRating() const { // получить рейтинг
    return rating;
}


// ================= СЕТТЕРЫ =================
void Student::setName(const std::string& name) { // установить имя
    this->name = name;
}

void Student::setRating(int value) {             // установить рейтинг
    rating = value;
}

void Student::incrementRating() {                // увеличить рейтинг на 1 (доброе дело)
    rating++;
}


// ================= ПЕРЕГРУЗКА ОПЕРАТОРОВ =================
Student& Student::operator=(const Student& other) {    // присваивание
    if (this != &other) {
        name = other.name;
        rating = other.rating;
    }
    return *this;
}

bool Student::operator==(const Student& other) const { // сравнение (=)
    return (name == other.name && rating == other.rating);
}

bool Student::operator!=(const Student& other) const { // сравнение (!=)
    return !(*this == other);
}


// == Дружественная функция для вывода в поток ==
std::ostream& operator<<(std::ostream& out, const Student& student) { 
    out << student.name << " (рейтинг: " << student.rating << ")";
    return out;
}