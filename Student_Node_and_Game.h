#ifndef STUDENT_NODE_AND_GAME_H
#define STUDENT_NODE_AND_GAME_H

#include <string>
#include <iostream>   
#include <fstream>    
#include <ctime>      
#include <cstdlib>    
#include <sstream>    
#include <thread>
#include <chrono>
#include <windows.h>

#ifndef NOMINMAX
#define NOMINMAX
#endif


// ==================== КОНСТАНТЫ ЦВЕТОВ ====================

#define COLOR_DEFAULT 7     // основной цвет шрифта
#define COLOR_ERROR 4       // цвет шрифта ошибок
#define COLOR_ARROW 6       // цвет шрифта для отображения текущего ученика в игре
#define COLOR_TITLE 11      // цвет шрифта для заголовков и отображения таблицы учеников


// ==================== ФУНКЦИИ ДЛЯ РАБОТЫ С КОНСОЛЬЮ ====================

// установка цвета шрифта
inline void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

// очистка экрана
inline void clearScreen() {
    system("cls");
}

// создание паузы на несколько милли-секунд во время смены раунда и в начале игры
inline void wait(int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

// показ раунда
inline void printComputer(int round) {
    setColor(COLOR_TITLE);
    std::cout << "              ,---------------------------,\n";
    std::cout << "              |  /---------------------\\  |\n";
    std::cout << "              | |                       | |\n";
    std::cout << "              | |                       | |\n";
    std::cout << "              | |                       | |\n";
    std::cout << "              | |      Раунд " << round;
    int spaces = 11 - std::to_string(round).length();
    for (int i = 0; i < spaces; i++) std::cout << " ";
    std::cout << "| |\n";
    std::cout << "              | |                       | |\n";
    std::cout << "              | |                       | |\n";
    std::cout << "              | |                       | |\n";
    std::cout << "              |  \\_____________________/  |\n";
    std::cout << "              |___________________________|\n";
    std::cout << "            ,---\\_____     []     _______/------,\n";
    std::cout << "          /         /______________\\           /|\n";
    std::cout << "        /___________________________________ /  | ___\n";
    std::cout << "        |                                   |   |    )\n";
    std::cout << "        |  _ _ _                 [-------]  |   |   (\n";
    std::cout << "        |  o o o                 [-------]  |  /    _)_\n";
    std::cout << "        |__________________________________ |/     /  /\n";
    std::cout << "    /-------------------------------------/|      ( )/\n";
    std::cout << "  /-/-/-/-/-/-/-/-/-/-/-/-/-/-/-/-/-/-/-/ /\n";
    std::cout << "/-/-/-/-/-/-/-/-/-/-/-/-/-/-/-/-/-/-/-/ /\n";
    std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    setColor(COLOR_DEFAULT);
}


#include "Student.h"

// ==================== Класс узла двусвязного циклического списка ====================

class StudentNode {
private:
    Student* data;      // указатель на данные ученика
    StudentNode* prev;  // указатель на предыдущий узел
    StudentNode* next;  // указатель на следующий узел

public:
    // Конструкторы и деструктор
    StudentNode();                          // конструктор по умолчанию
    StudentNode(Student* student);          // конструктор с указателем на Student
    StudentNode(const std::string& name);   // конструктор с именем (создаёт Student внутри)
    ~StudentNode();                         // деструктор (удаляет Student)

    // Геттеры
    Student* getData() { return data; }             // получить указатель на Student
    StudentNode* getNext() const { return next; }   // получить следующий узел
    StudentNode* getPrev() const { return prev; }   // получить предыдущий узел

    // Сеттеры
    void setData(Student* student);         // установить данные узла
    void setPrev(StudentNode* prevNode);    // установить предыдущий узел
    void setNext(StudentNode* nextNode);    // установить следующий узел

    // Вспомогательные методы
    std::string getName() const;            // получить имя ученика
    int getRating() const;                  // получить рейтинг ученика
    void incrementRating();                 // увеличение рейтинг ученика на 1
};




// ==================== Класс игры ====================

class StudentGame {
private:
    StudentNode* head;      // указатель на первый узел списка
    StudentNode* current;   // указатель на текущего ученика (с него начинается отсчёт)
    int count;              // количество учеников в списке
    int totalRounds;        // общее количество сыгранных раундов

    // Вспомогательная функция для получения отсортированных данных c сортировкой пузырьком
    void getSortedData(std::string*& names, int*& ratings) const;

public:
    StudentGame();                          // конструктор по умолчанию
    StudentGame(const StudentGame& other);  // конструктор копирования 
    StudentGame& operator=(const StudentGame& other); // оператор присваивания
    ~StudentGame();                         // деструктор (освобождает память)

    // Управление списком
    void clear();                                           // очистить список (удалить всех учеников)
    bool loadStudentsFromFile(const std::string& filename); // загрузить учеников из файла
    void generateRandomStudents(int numStudents);           // сгенерировать случайных учеников
    void addStudent(const std::string& name);               // добавить ученика в конец списка

    // Геттеры
    int getCount() const { return count; }                  // получить количество учеников
    bool isEmpty() const { return head == nullptr; }        // проверить, пуст ли список

    // Вывод информации
    void printStudentsInline(std::ostream& out) const;      // вывести список в строку
    void printResultsColumn(std::ostream& out) const;       // вывести список таблицей
    void printSortedByRating(std::ostream& out) const;      // вывести учеников по убыванию рейтинга
    void saveResultsToFile(const std::string& filename) const; // сохранить результаты в файл

    // Игровая логика
    void playGame(int rounds, int startRound, bool& exitToMenu, const std::string& saveFile = ""); // провести раунды игры
    int getRandomNumber() const;                            // получить случайное число от -10 до 10
    void moveClockwise(int steps);                          // движение по часовой стрелке
    void moveCounterClockwise(int steps);                   // движение против часовой стрелки

    // Дополнительные геттеры/сеттеры
    StudentNode* getCurrent() const { return current; }     // получить текущего ученика
    StudentNode* getHead() const { return head; }           // получить голову списка
    int getTotalRounds() const { return totalRounds; }      // получить количество раундов
    void setTotalRounds(int rounds) { totalRounds = rounds; } // установить количество раундов

    // Сохранение и загрузка игры
    bool saveGame(const std::string& filename) const;       // сохранить игру в файл (используется для автосохранения)
    bool loadGame(const std::string& filename);             // загрузить игру из файла (используется для возможности продолжения игры)
    static bool hasSavedGame(const std::string& filename);  // проверить наличие сохранения
    static void deleteSavedGame(const std::string& filename); // удалить файл сохранения
};



// ========= Глобальные функции =========

void mainGameFunction(StudentGame*& lastGame);      // главная игровая функция
void showMenu(StudentGame*& lastGame);              // показ меню с доступными действиями
void showRules();                                   // показ правил игры
void continueGame(StudentGame*& lastGame);          // продолжение игры
void showLastGameResults(StudentGame* lastGame);    // Показать результаты последней игры
bool isValidName(const std::string& name);          // проверка ввода имени ученика

#endif