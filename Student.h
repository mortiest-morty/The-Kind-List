#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>


// класс дл€ хранени€ информации об одном ученике
class Student {
private:
    std::string name;   // им€ ученика
    int rating;         // рейтинг ученика (количество добрых дел)

public:
    //  онструкторы и деструктор
    Student();                          // конструктор по умолчанию (пустое им€, рейтинг 0)
    Student(const std::string& name);   // конструктор с именем (рейтинг 0)
    Student(const Student& other);      // конструктор копировани€
    ~Student();                         // деструктор

    // √еттеры
    std::string getName() const;        // получить им€
    int getRating() const;              // получить рейтинг

    // —еттеры
    void setName(const std::string& name);  // установить им€
    void setRating(int value);              // установить рейтинг
    void incrementRating();                 // увеличить рейтинг на 1 (доброе дело)

    // ѕерегрузка операторов
    Student& operator=(const Student& other);   // присваивание
    bool operator==(const Student& other) const; // сравнение (=)
    bool operator!=(const Student& other) const; // сравнение (!=)

    // ƒружественна€ функци€ дл€ вывода в поток
    friend std::ostream& operator<<(std::ostream& out, const Student& student);
};

#endif