#include "Student_Node_and_Game.h"
#include "Student.h"
#include "Game_Exception.h"

// ====================== РЕАЛИЗАЦИЯ КЛАССА STUDENTGAME ======================

// ================= КОНСТРУКТОРЫ И ДЕСТРУКТОР =================

// конструктор по умолчанию
StudentGame::StudentGame() : head(nullptr), current(nullptr), count(0), totalRounds(0) {}

// конструктор копирования 
StudentGame::StudentGame(const StudentGame& other) : head(nullptr), current(nullptr), count(0), totalRounds(other.totalRounds) {
    if (!other.isEmpty()) {
        StudentNode* otherCurrentNode = other.head;
        do {
            addStudent(otherCurrentNode->getName());
            otherCurrentNode = otherCurrentNode->getNext();
        } while (otherCurrentNode != other.head);

        StudentNode* thisCurrent = head;
        otherCurrentNode = other.head;
        do {
            thisCurrent->getData()->setRating(otherCurrentNode->getRating());
            thisCurrent = thisCurrent->getNext();
            otherCurrentNode = otherCurrentNode->getNext();
        } while (otherCurrentNode != other.head);

        if (other.current != nullptr) {
            int steps = 0;
            StudentNode* temp = other.head;
            while (temp != other.current) {
                steps++;
                temp = temp->getNext();
            }
            thisCurrent = head;
            for (int i = 0; i < steps; i++) {
                thisCurrent = thisCurrent->getNext();
            }
            current = thisCurrent;
        }
    }
}

// оператор присваивания
StudentGame& StudentGame::operator=(const StudentGame& other) {
    if (this == &other) return *this;
    clear();
    totalRounds = other.totalRounds;
    if (!other.isEmpty()) {
        StudentNode* otherCurrentNode = other.head;
        do {
            addStudent(otherCurrentNode->getName());
            otherCurrentNode = otherCurrentNode->getNext();
        } while (otherCurrentNode != other.head);

        StudentNode* thisCurrent = head;
        otherCurrentNode = other.head;
        do {
            thisCurrent->getData()->setRating(otherCurrentNode->getRating());
            thisCurrent = thisCurrent->getNext();
            otherCurrentNode = otherCurrentNode->getNext();
        } while (otherCurrentNode != other.head);

        if (other.current != nullptr) {
            int steps = 0;
            StudentNode* temp = other.head;
            while (temp != other.current) {
                steps++;
                temp = temp->getNext();
            }
            thisCurrent = head;
            for (int i = 0; i < steps; i++) {
                thisCurrent = thisCurrent->getNext();
            }
            current = thisCurrent;
        }
    }
    return *this;
}

// деструктор (освобождает память)
StudentGame::~StudentGame() {
    clear();
}

// ================= УПРАВЛЕНИЕ СПИСКОМ =================

// очистить список (удалить всех учеников)
void StudentGame::clear() {
    if (isEmpty()) return;

    StudentNode* last = head->getPrev();
    last->setNext(nullptr);

    StudentNode* currentPtr = head;
    while (currentPtr != nullptr) {
        StudentNode* next = currentPtr->getNext();
        delete currentPtr;
        currentPtr = next;
    }

    head = nullptr;
    current = nullptr;
    count = 0;
    totalRounds = 0;
}

// загрузить учеников из файла
bool StudentGame::loadStudentsFromFile(const std::string& filename) {
    using namespace std;

    ifstream file(filename);
    if (!file.is_open()) {
        setColor(COLOR_ERROR);
        cout << "Ошибка: не удалось открыть файл " << filename << endl;
        setColor(COLOR_DEFAULT);
        return false;
    }

    string line;
    bool hasAnyStudent = false;

    while (getline(file, line)) {
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start == string::npos) continue;
        size_t end = line.find_last_not_of(" \t\r\n");
        line = line.substr(start, end - start + 1);
        if (!line.empty()) {
            if (!isValidName(line)) {
                setColor(COLOR_ERROR);
                cout << "Ошибка в файле: имя \"" << line << "\" содержит недопустимые символы." << endl;
                setColor(COLOR_DEFAULT);
                file.close();
                return false;
            }
            addStudent(line);
            hasAnyStudent = true;
        }
    }

    file.close();

    if (!hasAnyStudent) {
        setColor(COLOR_ERROR);
        cout << "Ошибка: файл пуст или не содержит имён учеников." << endl;
        setColor(COLOR_DEFAULT);
        return false;
    }

    return true;
}

// сгенерировать случайных учеников
void StudentGame::generateRandomStudents(int numStudents) {
    using namespace std;

    clear();

    const char* randomNames[] = {
        "Ваня", "Евлампий", "Юлик", "Ярик", "Миша", "Добрыня", "Даня", "Петя",
        "Владик", "Макар", "Андрей", "Антон", "Алек", "Игорь", "Алмаз",
        "Иннокентий", "Веник", "Артурик", "Вася", "Боря", "Яков", "Никита",
        "Виталик", "Лёва", "Игнат", "Маша", "Аглая", "Алиса", "Лиза", "Даша",
        "Марфа", "Кира", "Арина", "Карина", "Лия", "Люба", "Галя", "Надя",
        "Аня", "Света", "Олеся", "Вера", "Лариса", "Ася", "Злата", "Альбина",
        "Нина", "Анжела", "Катя", "Рая", "Рома", "Коля", "Саша", "Женя", "Лена",
        "Оля", "Таня", "Ира","Наташа", "Кристина", "Виктор", "Сергей", "Дмитрий",
        "Алексей", "Максим", "Артём", "Илья", "Кирилл", "Тимофей", "Егор", "Матвей",
        "Семён", "Глеб","Богдан", "Руслан", "Олег", "Вадим", "Данил", "Захар", "Платон",
        "Степан", "Фёдор", "Юрий", "Стас", "Эдуард", "Родион", "Тарас", "Филипп",
        "Ярослав", "Арина", "Вероника", "Диана", "Ева", "Жанна", "Зоя", "Камилла",
        "Лада", "Милана", "Полина", "Рита"
    };

    int namesCount = sizeof(randomNames) / sizeof(randomNames[0]);

    srand((unsigned int)time(nullptr));

    for (int i = 0; i < numStudents; i++) {
        int randomIndex = rand() % namesCount;
        try {
            addStudent(randomNames[randomIndex]);
        }
        catch (const GameException& e) {
            setColor(COLOR_ERROR);
            cout << e.what() << endl;
            setColor(COLOR_DEFAULT);
            return;
        }
    }

    setColor(COLOR_TITLE);
    cout << "\nСгенерировано " << count << " учеников случайным образом" << endl;
    setColor(COLOR_DEFAULT);
}

// добавить ученика в конец списка
void StudentGame::addStudent(const std::string& name) {
    using namespace std;

    StudentNode* newNode = nullptr;

    try {
        newNode = new StudentNode(name);
    }
    catch (std::bad_alloc& e) {
        setColor(COLOR_ERROR);
        cout << "Ошибка: недостаточно памяти для добавления ученика" << endl;
        setColor(COLOR_DEFAULT);
        wait(3000);
        throw GameException("Ошибка выделения памяти");
    }

    // Если список пуст — создаём первый узел, замыкаем на себя
    if (isEmpty()) {
        newNode->setNext(newNode);
        newNode->setPrev(newNode);
        head = newNode;
        current = newNode;
        count = 1;
        return;
    }

    // Иначе вставляем в конец, сохраняя цикличность
    StudentNode* last = head->getPrev();  // последний элемент перед head

    newNode->setNext(head);
    newNode->setPrev(last);

    last->setNext(newNode);
    head->setPrev(newNode);

    count++;
}

// ================= ВЫВОД ИНФОРМАЦИИ =================

// вывести список в строку
void StudentGame::printStudentsInline(std::ostream& out) const {
    using namespace std;

    if (isEmpty()) {
        out << "Список учеников пуст";
        return;
    }

    StudentNode* currentPtr = head;
    do {
        if (&out == &cout && currentPtr == current) {
            setColor(COLOR_ARROW);
            out << currentPtr->getName() << " (" << currentPtr->getRating() << ")";
            setColor(COLOR_DEFAULT);
        }
        else {
            out << currentPtr->getName() << " (" << currentPtr->getRating() << ")";
        }
        currentPtr = currentPtr->getNext();
        if (currentPtr != head) {
            out << " - ";
        }
    } while (currentPtr != head);
}

// вывести список таблицей
void StudentGame::printResultsColumn(std::ostream& out) const {
    using namespace std;

    if (isEmpty()) {
        out << "Нет учеников" << endl;
        return;
    }

    setColor(COLOR_TITLE);
    out << "\n+----------------------+----------+\n";
    out << "|        Имя           | Рейтинг  |\n";
    out << "+----------------------+----------+\n";
    setColor(COLOR_DEFAULT);

    StudentNode* currentPtr = head;
    do {
        out << "| " << currentPtr->getName();
        int nameLen = currentPtr->getName().length();
        for (int i = nameLen; i < 20; i++) out << " ";
        out << " |    " << currentPtr->getRating();
        if (currentPtr->getRating() < 10) out << "     |\n";
        else if (currentPtr->getRating() < 100) out << "    |\n";
        else out << "   |\n";
        currentPtr = currentPtr->getNext();
    } while (currentPtr != head);

    setColor(COLOR_TITLE);
    out << "+----------------------+----------+\n";
    setColor(COLOR_DEFAULT);
}

// Вспомогательная функция: заполняет массивы names и ratings отсортированными по убыванию рейтинга данными (сортировка пузырьком)
void StudentGame::getSortedData(std::string*& names, int*& ratings) const {
    if (isEmpty()) return;

    names = new std::string[count];
    ratings = new int[count];

    StudentNode* currentPtr = head;
    for (int i = 0; i < count; i++) {
        names[i] = currentPtr->getName();
        ratings[i] = currentPtr->getRating();
        currentPtr = currentPtr->getNext();
    }

    // Сортировка пузырьком по убыванию рейтинга 
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (ratings[j] < ratings[j + 1]) {
                std::swap(ratings[j], ratings[j + 1]);
                std::swap(names[j], names[j + 1]);
            }
        }
    }
}

// вывести учеников по убыванию рейтинга
void StudentGame::printSortedByRating(std::ostream& out) const {
    using namespace std;

    if (isEmpty()) {
        out << "Нет учеников" << endl;
        return;
    }

    string* names = nullptr;
    int* ratings = nullptr;
    getSortedData(names, ratings);

    setColor(COLOR_TITLE);
    out << "\n+----------------------+----------+\n";
    out << "|        Имя           | Рейтинг  |\n";
    out << "+----------------------+----------+\n";
    setColor(COLOR_DEFAULT);

    for (int i = 0; i < count; i++) {
        out << "| " << names[i];
        int nameLen = names[i].length();
        for (int j = nameLen; j < 20; j++) out << " ";
        out << " |    " << ratings[i];
        if (ratings[i] < 10) out << "     |\n";
        else if (ratings[i] < 100) out << "    |\n";
        else out << "   |\n";
    }

    setColor(COLOR_TITLE);
    out << "+----------------------+----------+\n";
    setColor(COLOR_DEFAULT);

    delete[] names;
    delete[] ratings;
}

// сохранить результаты в файл
void StudentGame::saveResultsToFile(const std::string& filename) const {
    using namespace std;

    ofstream file(filename);
    if (!file.is_open()) {
        setColor(COLOR_ERROR);
        cout << "Ошибка: не удалось создать файл " << filename << endl;
        setColor(COLOR_DEFAULT);
        return;
    }

    file << "========== Итоговые результаты ==========" << endl;
    file << "\nФинальный список учеников:" << endl;

    file << "+----------------------+----------+\n";
    file << "|        Имя           | Рейтинг  |\n";
    file << "+----------------------+----------+\n";

    StudentNode* currentPtr = head;
    do {
        file << "| " << currentPtr->getName();
        int nameLen = currentPtr->getName().length();
        for (int i = nameLen; i < 20; i++) file << " ";
        file << " |    " << currentPtr->getRating();
        if (currentPtr->getRating() < 10) file << "     |\n";
        else if (currentPtr->getRating() < 100) file << "    |\n";
        else file << "   |\n";
        currentPtr = currentPtr->getNext();
    } while (currentPtr != head);

    file << "+----------------------+----------+\n";
    file << "\nУченики в порядке невозрастания рейтинга:" << endl;

    string* names = nullptr;
    int* ratings = nullptr;
    getSortedData(names, ratings);

    file << "+----------------------+----------+\n";
    file << "|        Имя           | Рейтинг  |\n";
    file << "+----------------------+----------+\n";
    for (int i = 0; i < count; i++) {
        file << "| " << names[i];
        int nameLen = names[i].length();
        for (int j = nameLen; j < 20; j++) file << " ";
        file << " |    " << ratings[i];
        if (ratings[i] < 10) file << "     |\n";
        else if (ratings[i] < 100) file << "    |\n";
        else file << "   |\n";
    }
    file << "+----------------------+----------+\n";

    delete[] names;
    delete[] ratings;
    file.close();

    setColor(COLOR_TITLE);
    cout << "Итоговые результаты сохранены в " << filename << endl;
    setColor(COLOR_DEFAULT);
}


// ================= ИГРОВАЯ ЛОГИКА =================

// движение по часовой стрелке
void StudentGame::moveClockwise(int steps) {
    if (isEmpty() || steps == 0) return;

    for (int i = 0; i < steps; i++) {
        current = current->getNext();
    }
}

// движение против часовой стрелки
void StudentGame::moveCounterClockwise(int steps) {
    if (isEmpty() || steps == 0) return;

    for (int i = 0; i < steps; i++) {
        current = current->getPrev();
    }
}

// получить случайное число от -10 до 10
int StudentGame::getRandomNumber() const {
    return rand() % 21 - 10;
}

// провести раунды игры
void StudentGame::playGame(int rounds, int startRound, bool& exitToMenu, const std::string& saveFile) {
    using namespace std;

    exitToMenu = false;

    if (isEmpty()) {
        setColor(COLOR_ERROR);
        cout << "Нет учеников для игры!" << endl;
        setColor(COLOR_DEFAULT);
        return;
    }

    srand((unsigned int)time(nullptr));

    // Основной игровой цикл: проходим по всем запрошенным раундам
    for (int i = 0; i < rounds; i++) {
        int round = startRound + i;

        clearScreen();
        printComputer(round);
        wait(2000);
        clearScreen();

        setColor(COLOR_TITLE);
        cout << "\n========== Протокол игры ==========" << endl;
        setColor(COLOR_DEFAULT);
        cout << "Список учеников: ";
        printStudentsInline(cout);
        cout << endl;

        int randomNum = getRandomNumber();

        setColor(COLOR_TITLE);
        cout << "\n-------------------------------------\n";
        cout << "~(^_^)~ " << " Раунд " << round << "  ~(^_^)~\n";
        cout << "-------------------------------------\n" << endl;
        setColor(COLOR_DEFAULT);
        cout << "  Выпавшее число: " << randomNum << endl;

        int steps = abs(randomNum);

        if (randomNum > 0) {
            cout << "  Направление: по часовой стрелке (+" << steps << " шагов)" << endl;
            moveClockwise(steps);
        }
        else if (randomNum < 0) {
            cout << "  Направление: против часовой стрелки (" << steps << " шагов)" << endl;
            moveCounterClockwise(steps);
        }
        else {
            cout << "  Направление: остаёмся на месте" << endl;
        }

        cout << "  Текущий ученик (на котором остановился счёт): ";
        setColor(COLOR_ARROW);
        cout << current->getName() << endl;
        setColor(COLOR_DEFAULT);

        current->incrementRating();

        cout << "  ^-^ Доброе дело сделал: " << current->getName() << endl;
        cout << "  Рейтинг после доброго дела: " << current->getRating() << endl;

        totalRounds++;

        // автосохранение
        if (!saveFile.empty()) {
            saveGame(saveFile);
        }

        // Если это не последний раунд — показываем меню между раундами
        if (i < rounds - 1) {
            int menuChoice = 2;
            while (menuChoice == 2) {
                // Цикл выбора действия: следующий раунд, статистика или выход в главное меню
                while (true) {
                    setColor(COLOR_TITLE);
                    cout << "\n====== *-* Меню *-* ======" << endl;
                    setColor(COLOR_DEFAULT);
                    cout << "1 - Следующий раунд" << endl;
                    cout << "2 - Показать статистику" << endl;
                    cout << "0 - Выход в главное меню" << endl;
                    cout << "\nВведите цифру: ";

                    string inputStr;
                    getline(cin, inputStr);

                    if (inputStr.length() == 1 && isdigit(inputStr[0])) {
                        menuChoice = stoi(inputStr);
                        if (menuChoice == 0 || menuChoice == 1 || menuChoice == 2) {
                            break;
                        }
                    }
                    setColor(COLOR_ERROR);
                    cout << "Ошибка! Введите 0, 1 или 2.\n";
                    setColor(COLOR_DEFAULT);
                }

                // Пользователь выбрал просмотр статистики — выводим отсортированный список
                if (menuChoice == 2) {
                    setColor(COLOR_TITLE);
                    cout << "\n========== Текущая статистика ==========\n" << endl;
                    setColor(COLOR_DEFAULT);

                    cout << "Текущий список учеников: ";
                    printStudentsInline(cout);
                    cout << endl << endl;

                    printSortedByRating(cout);

                    setColor(COLOR_ARROW);
                    cout << "\nСыграно раундов: " << totalRounds << endl;
                    setColor(COLOR_DEFAULT);
                    cout << "\n";
                    continue;  // возвращаемся к меню после показа статистики
                }

                // Выход в главное меню — сначала сохраняем игру (если указан файл)
                if (menuChoice == 0) {
                    if (!saveFile.empty()) {
                        saveGame(saveFile);
                    }
                    exitToMenu = true;
                    return;
                }
                break;  // menuChoice == 1 → следующий раунд
            }
        }
    }
}


// ==================== СОХРАНЕНИЕ И ЗАГРУЗКА ====================

// сохранить игру в файл (используется для автосохранения)
bool StudentGame::saveGame(const std::string& filename) const {
    using namespace std;

    if (filename.empty()) return false;

    ofstream file(filename);
    if (!file.is_open()) return false;

    file << totalRounds << endl;
    file << count << endl;

    if (!isEmpty()) {
        StudentNode* temp = head;
        for (int i = 0; i < count; i++) {
            file << temp->getName() << "|" << temp->getRating() << endl;
            temp = temp->getNext();
        }

        int currentIdx = 0;
        temp = head;
        while (temp != current && temp != nullptr) {
            currentIdx++;
            temp = temp->getNext();
            if (temp == head) break;
        }
        file << currentIdx << endl;
    }

    file.close();
    return true;
}

// загрузить игру из файла (используется для возможности продолжения игры)
bool StudentGame::loadGame(const std::string& filename) {
    using namespace std;

    if (filename.empty()) return false;

    ifstream file(filename);
    if (!file.is_open()) return false;

    clear();

    file >> totalRounds;
    int studentCount;
    file >> studentCount;
    file.ignore();

    for (int i = 0; i < studentCount; i++) {
        string line;
        getline(file, line);
        size_t pipePos = line.find('|');
        if (pipePos != string::npos) {
            string name = line.substr(0, pipePos);
            int rating = stoi(line.substr(pipePos + 1));
            addStudent(name);

            StudentNode* temp = head;
            for (int j = 0; j < i; j++) {
                temp = temp->getNext();
            }
            temp->getData()->setRating(rating);
        }
    }

    int currentIdx;
    file >> currentIdx;
    current = head;
    for (int i = 0; i < currentIdx; i++) {
        if (current != nullptr) {
            current = current->getNext();
        }
    }

    file.close();
    return true;
}

// проверить наличие сохранения
bool StudentGame::hasSavedGame(const std::string& filename) {
    if (filename.empty()) return false;
    std::ifstream file(filename);
    return file.good();
}

// удалить файл сохранения
void StudentGame::deleteSavedGame(const std::string& filename) {
    if (!filename.empty()) {
        std::remove(filename.c_str());
    }
}
