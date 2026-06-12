#include "Student_Node_and_Game.h"
#include "Student.h"
#include "Game_Exception.h"

// Проверка ввода имени ученика
bool isValidName(const std::string& name) {
    if (name.empty()) return false;
    for (char c : name) {
        // Разрешаем только буквы (для Windows CP1251 русские буквы тоже isalpha)
        if (!isalpha(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

// ==================== Главная функция игры ====================
void mainGameFunction(StudentGame*& lastGame) {
    using namespace std;

    cout << endl;

    StudentGame game;

    try {
        bool hasStudents = false;

        while (!hasStudents) {
            int inputMethod = 0;
            setColor(COLOR_TITLE);
            cout << "====== ^-^  Выбор способа ввода  ^-^ ======\n" << endl;
            setColor(COLOR_DEFAULT);
            cout << " 1 - Ввод с консоли" << endl;
            cout << " 2 - Рандомная генерация учеников" << endl;
            cout << " 3 - Загрузить из файла" << endl;

            string inputStr;
            while (true) {
                cout << "\nВведите цифру: ";
                getline(cin, inputStr);

                if (inputStr.length() == 1 && isdigit(inputStr[0])) {
                    inputMethod = stoi(inputStr);
                    if (inputMethod >= 1 && inputMethod <= 3) {
                        break;
                    }
                }
                setColor(COLOR_ERROR);
                cout << "Ошибка! Введите 1, 2 или 3.\n";
                setColor(COLOR_DEFAULT);
            }

            switch (inputMethod) {
            case 1: {
                int numStudents;
                while (true) {
                    cout << "\nВведите количество учеников: ";
                    getline(cin, inputStr);

                    bool isNumber = true;
                    for (char c : inputStr) {
                        if (!isdigit(c)) {
                            isNumber = false;
                            break;
                        }
                    }

                    if (isNumber && !inputStr.empty()) {
                        numStudents = stoi(inputStr);
                        if (numStudents > 0) {
                            break;
                        }
                    }
                    setColor(COLOR_ERROR);
                    cout << "Ошибка! Введите положительное число.\n";
                    setColor(COLOR_DEFAULT);
                }

                for (int i = 0; i < numStudents; i++) {
                    string name;
                    cout << "Введите имя ученика " << i + 1 << ": ";
                    getline(cin, name);

                    while (name.empty() || !isValidName(name)) {
                        setColor(COLOR_ERROR);
                        if (name.empty()) {
                            cout << "Имя не может быть пустым! ";
                        }
                        else {
                            cout << "Имя может содержать только буквы (пробелы и дефисы запрещены)! ";
                        }
                        cout << "Введите имя: ";
                        setColor(COLOR_DEFAULT);
                        getline(cin, name);
                    }
                    game.addStudent(name);

                    setColor(COLOR_TITLE);
                    cout << "Текущий список: ";
                    setColor(COLOR_DEFAULT);
                    game.printStudentsInline(cout);
                    cout << endl;
                }
                hasStudents = true;
                break;
            }
            case 2: {
                int numStudents;
                while (true) {
                    cout << "\nВведите количество учеников (1-100): ";
                    getline(cin, inputStr);

                    bool isNumber = true;
                    for (char c : inputStr) {
                        if (!isdigit(c)) {
                            isNumber = false;
                            break;
                        }
                    }

                    if (isNumber && !inputStr.empty()) {
                        numStudents = stoi(inputStr);
                        if (numStudents >= 1 && numStudents <= 100) {
                            break;
                        }
                    }
                    setColor(COLOR_ERROR);
                    cout << "Ошибка! Введите число от 1 до 100.\n";
                    setColor(COLOR_DEFAULT);
                }
                game.generateRandomStudents(numStudents);
                hasStudents = true;
                break;
            }
            case 3: {
                string filename;
                cout << "\nВведите имя файла со списком учеников: ";
                getline(cin, filename);

                if (game.loadStudentsFromFile(filename)) {
                    if (game.getCount() > 0) {
                        hasStudents = true;
                    }
                    else {
                        setColor(COLOR_ERROR);
                        cout << "Файл пуст или не содержит имён учеников. Попробуйте снова.\n" << endl;
                        setColor(COLOR_DEFAULT);
                        // hasStudents остаётся false, цикл повторится
                    }
                }
                else {
                    setColor(COLOR_ERROR);
                    cout << "Не удалось открыть файл или файл не существует. Попробуйте снова.\n" << endl;
                    setColor(COLOR_DEFAULT);
                    // hasStudents остаётся false, цикл повторится
                }
                break;
            }
            }
        }

        // Сюда попадаем только когда hasStudents == true
        setColor(COLOR_TITLE);
        cout << "\nЗагружено учеников: " << game.getCount() << endl;
        setColor(COLOR_DEFAULT);
        cout << "Список учеников: ";
        game.printStudentsInline(cout);
        cout << endl;
    }
    catch (const GameException& e) {
        setColor(COLOR_ERROR);
        cout << e.what() << endl;
        setColor(COLOR_DEFAULT);
        return;
    }

    // ==== основной игровой цикл ====
    bool continueGame = true;
    int totalRoundsPlayed = 0;
    int currentRound = 1;

    const string saveFile = "game_save.txt";

    while (continueGame) {
        int rounds;
        string inputStr;
        while (true) {
            cout << "\nВведите количество раундов для этой сессии: ";
            getline(cin, inputStr);

            bool isNumber = true;
            for (char c : inputStr) {
                if (!isdigit(c)) {
                    isNumber = false;
                    break;
                }
            }

            if (isNumber && !inputStr.empty()) {
                rounds = stoi(inputStr);
                if (rounds > 0) {
                    break;
                }
            }
            setColor(COLOR_ERROR);
            cout << "Ошибка! Введите положительное число.\n";
            setColor(COLOR_DEFAULT);
        }

        bool exitToMenu = false;
        game.playGame(rounds, currentRound, exitToMenu, saveFile);

        if (exitToMenu) {
            return;
        }

        totalRoundsPlayed += rounds;
        currentRound += rounds;

        int continueChoice;
        while (true) {
            setColor(COLOR_TITLE);
            cout << "\n====== *-* Продолжить игру? *-* ======" << endl;
            setColor(COLOR_DEFAULT);
            cout << "1 - Да, добавить ещё раунды" << endl;
            cout << "2 - Нет, завершить игру" << endl;
            cout << "\nВведите цифру: ";
            getline(cin, inputStr);

            if (inputStr.length() == 1 && isdigit(inputStr[0])) {
                continueChoice = stoi(inputStr);
                if (continueChoice >= 1 && continueChoice <= 2) {
                    break;
                }
            }
            setColor(COLOR_ERROR);
            cout << "Ошибка! Введите 1 или 2.\n";
            setColor(COLOR_DEFAULT);
        }

        if (continueChoice == 2) {
            continueGame = false;
        }
    }

    // Вывод итогов
    setColor(COLOR_TITLE);
    cout << "\n=========================================" << endl;
    setColor(COLOR_DEFAULT);
    cout << "Всего сыграно раундов: " << totalRoundsPlayed << endl;
    setColor(COLOR_TITLE);
    cout << "=========================================" << endl;
    setColor(COLOR_DEFAULT);

    if (lastGame != nullptr) {
        delete lastGame;
    }
    lastGame = new StudentGame(game);

    cout << "\n";
    game.printSortedByRating(cout);

    int afterGameChoice;
    string inputStr;
    while (true) {
        setColor(COLOR_TITLE);
        cout << "\n====== *-* Меню *-* ======" << endl;
        setColor(COLOR_DEFAULT);
        cout << "1 - Начать игру заново" << endl;
        cout << "2 - Вернуться в главное меню" << endl;
        cout << "\nВведите цифру: ";
        getline(cin, inputStr);

        if (inputStr.length() == 1 && isdigit(inputStr[0])) {
            afterGameChoice = stoi(inputStr);
            if (afterGameChoice >= 1 && afterGameChoice <= 2) {
                break;
            }
        }
        setColor(COLOR_ERROR);
        cout << "Ошибка! Введите 1 или 2.\n";
        setColor(COLOR_DEFAULT);
    }

    if (afterGameChoice == 1) {
        clearScreen();
        mainGameFunction(lastGame);
    }
}

// Показать меню
void showMenu(StudentGame*& lastGame) {
    using namespace std;

    const char* SAVE_FILE = "game_save.txt";

    int choice;

    while (true) {
        clearScreen();

        setColor(COLOR_TITLE);
        cout << "\n";
        cout << " /\\_/\\                                            /\\_/\\\n";
        cout << "(^ . ^) ============  ГЛАВНОЕ МЕНЮ  ============ (^ . ^)\n\n";
        setColor(COLOR_DEFAULT);
        cout << " 1 - Начать игру\n";
        cout << " 2 - Правила игры\n";
        cout << " 3 - Результаты последней игры\n";
        cout << " 4 - Продолжить игру\n";
        cout << " 0 - Выход" << endl;

        string input;
        bool validInput = false;

        while (!validInput) {
            cout << "\nВведите цифру: ";
            getline(cin, input);

            if (input.length() == 1 && isdigit(input[0])) {
                choice = stoi(input);
                if (choice >= 0 && choice <= 4) {
                    validInput = true;
                }
                else {
                    setColor(COLOR_ERROR);
                    cout << "Ошибка! Введите 0, 1, 2, 3 или 4.\n";
                    setColor(COLOR_DEFAULT);
                }
            }
            else {
                setColor(COLOR_ERROR);
                cout << "Ошибка! Введите 0, 1, 2, 3 или 4.\n";
                setColor(COLOR_DEFAULT);
            }
        }

        switch (choice) {
        case 1:
            StudentGame::deleteSavedGame(SAVE_FILE);
            clearScreen();
            setColor(COLOR_TITLE);
            cout << "       _ _,---._\n";
            cout << "    ,-','       `-.___\n";
            cout << "   /-;'               `._\n";
            cout << "  /\\/          ._   _,'o \\\n";
            cout << " ( /\\       _,--'\\,'\"`. )\n";
            cout << "  |\\      ,'o     \\'    //\\\n";
            cout << "  |      \\        /   ,--'\"\"`-.\n";
            cout << "  :       \\_    _/ ,-'         `-._\n";
            cout << "   \\        `--'  /                )\n";
            cout << "    `.  \\`._    ,'     ________,','\n";
            cout << "      .--`     ,'  ,--` __\\___,;'\n";
            cout << "       \\`.,-- ,' ,`_)--'  /`.,'\n";
            cout << "        \\( ;  | | )      (`-/\n";
            cout << "          `--'| |)       |-/\n";
            cout << "            | | |        | |\n";
            cout << "            | | |,.,-.   | |_\n";
            cout << "            | `./ /   )---`  )\n";
            cout << "           _|  /    ,',   ,-'\n";
            cout << "    -hrr-   ,'|_(    /-<._,' |--,\n";
            cout << "           |    `--'---.     \\/ \\\n";
            cout << "           |          / \\    /\\  \\\n";
            cout << "         ,-^---._     |  \\  /  \\  \\\n";
            cout << "      ,-'        \\----'   \\/    \\--`.\n";
            cout << "     /            \\              \\   \\\n";
            setColor(COLOR_ARROW);
            cout << "\n\n        ИГРА НАЧАЛАСЬ!\n";
            cout << "                           И СЕССИЯ ТОЖЕ Х-Х\n\n";
            setColor(COLOR_DEFAULT);
            wait(3000);
            clearScreen();
            mainGameFunction(lastGame);
            break;
        case 2:
            showRules();
            break;
        case 3:
            showLastGameResults(lastGame);
            break;
        case 4:
            continueGame(lastGame);
            break;
        case 0:
            clearScreen();
            setColor(COLOR_TITLE);
            cout << "\n  ^-^ Спасибо за игру! До новых встреч! ^-^\n\n";
            setColor(COLOR_DEFAULT);
            return;
        }
    }
}


// Показать результаты последней игры
void showLastGameResults(StudentGame* lastGame) {
    using namespace std;

    clearScreen();

    if (lastGame == nullptr || lastGame->isEmpty()) {
        setColor(COLOR_ERROR);
        cout << "\nНет сохранённых результатов последней игры!\n";
        setColor(COLOR_DEFAULT);
        cout << "\nНажмите Enter, чтобы вернуться в меню...";
        cin.get();
        return;
    }

    setColor(COLOR_TITLE);
    cout << "\n =======================================\n";
    cout << "|      РЕЗУЛЬТАТЫ ПОСЛЕДНЕЙ ИГРЫ        |\n";
    cout << " =======================================\n\n";
    setColor(COLOR_DEFAULT);

    lastGame->printSortedByRating(cout);

    setColor(COLOR_ARROW);
    cout << "\nВсего учеников: " << lastGame->getCount() << endl;
    cout << "Всего раундов: " << lastGame->getTotalRounds() << endl;
    setColor(COLOR_DEFAULT);

    cout << "\nНажмите Enter, чтобы вернуться в меню...";
    cin.get();
}


// Продолжить сохранённую игру
void continueGame(StudentGame*& lastGame) {
    using namespace std;

    const char* SAVE_FILE = "game_save.txt";

    clearScreen();

    if (!StudentGame::hasSavedGame(SAVE_FILE)) {
        setColor(COLOR_ERROR);
        cout << "\nНет сохранённой игры!\n";
        setColor(COLOR_DEFAULT);
        cout << "\nНажмите Enter, чтобы вернуться в меню...";
        cin.get();
        return;
    }

    setColor(COLOR_TITLE);
    cout << "\n =======================================\n";
    cout << "|        ЗАГРУЗКА СОХРАНЁННОЙ ИГРЫ      |\n";
    cout << " =======================================\n\n";
    setColor(COLOR_DEFAULT);

    StudentGame game;

    if (!game.loadGame(SAVE_FILE)) {
        setColor(COLOR_ERROR);
        cout << "Ошибка при загрузке сохранённой игры!\n";
        setColor(COLOR_DEFAULT);
        cout << "\nНажмите Enter, чтобы вернуться в меню...";
        cin.get();
        return;
    }

    setColor(COLOR_ARROW);
    cout << "Игра загружена!\n";
    cout << "Сыграно раундов: " << game.getTotalRounds() << endl;
    cout << "Следующий раунд: " << game.getTotalRounds() + 1 << endl;
    setColor(COLOR_DEFAULT);

    cout << "\nТекущий список учеников: ";
    game.printStudentsInline(cout);
    cout << endl;

    cout << "\nНажмите Enter, чтобы продолжить игру...";
    cin.get();

    bool continuePlaying = true;
    int currentRound = game.getTotalRounds() + 1;

    while (continuePlaying) {
        int rounds;
        string inputStr;
        while (true) {
            cout << "\nВведите количество раундов для этой сессии: ";
            getline(cin, inputStr);

            bool isNumber = true;
            for (char c : inputStr) {
                if (!isdigit(c)) {
                    isNumber = false;
                    break;
                }
            }

            if (isNumber && !inputStr.empty()) {
                rounds = stoi(inputStr);
                if (rounds > 0) break;
            }
            setColor(COLOR_ERROR);
            cout << "Ошибка! Введите положительное число.\n";
            setColor(COLOR_DEFAULT);
        }

        bool exitToMenu = false;
        game.playGame(rounds, currentRound, exitToMenu, SAVE_FILE);

        if (exitToMenu) return;

        currentRound += rounds;

        int continueChoice;
        while (true) {
            setColor(COLOR_TITLE);
            cout << "\n====== *-* Продолжить игру? *-* ======" << endl;
            setColor(COLOR_DEFAULT);
            cout << "1 - Да, добавить ещё раунды" << endl;
            cout << "2 - Нет, завершить игру" << endl;
            cout << "\nВведите цифру: ";
            getline(cin, inputStr);

            if (inputStr.length() == 1 && isdigit(inputStr[0])) {
                continueChoice = stoi(inputStr);
                if (continueChoice >= 1 && continueChoice <= 2) break;
            }
            setColor(COLOR_ERROR);
            cout << "Ошибка! Введите 1 или 2.\n";
            setColor(COLOR_DEFAULT);
        }

        if (continueChoice == 2) continuePlaying = false;
    }

    // Вывод итогов
    setColor(COLOR_TITLE);
    cout << "\n=========================================" << endl;
    setColor(COLOR_DEFAULT);
    cout << "Всего сыграно раундов: " << game.getTotalRounds() << endl;
    setColor(COLOR_TITLE);
    cout << "=========================================" << endl;
    setColor(COLOR_DEFAULT);

    if (lastGame != nullptr) delete lastGame;
    lastGame = new StudentGame(game);

    cout << "\n";
    game.printSortedByRating(cout);

    StudentGame::deleteSavedGame(SAVE_FILE);

    int afterGameChoice;
    string inputStr;
    while (true) {
        setColor(COLOR_TITLE);
        cout << "\n====== *-* Меню *-* ======" << endl;
        setColor(COLOR_DEFAULT);
        cout << "1 - Начать игру заново" << endl;
        cout << "2 - Вернуться в главное меню" << endl;
        cout << "\nВведите цифру: ";
        getline(cin, inputStr);

        if (inputStr.length() == 1 && isdigit(inputStr[0])) {
            afterGameChoice = stoi(inputStr);
            if (afterGameChoice >= 1 && afterGameChoice <= 2) break;
        }
        setColor(COLOR_ERROR);
        cout << "Ошибка! Введите 1 или 2.\n";
        setColor(COLOR_DEFAULT);
    }

    if (afterGameChoice == 1) {
        clearScreen();
        mainGameFunction(lastGame);
    }
}