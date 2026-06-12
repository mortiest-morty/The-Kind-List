#include "Student_Node_and_Game.h"
#include "Student.h"
#include "Game_Exception.h"


// Показать правила
void showRules() {
    using namespace std;

    clearScreen();

    setColor(COLOR_TITLE);
    cout << "\n =======================================\n";
    cout << "|            ПРАВИЛА ИГРЫ               |\n";
    cout << " =======================================\n\n";
    setColor(COLOR_DEFAULT);

    cout << "1. Ученики встают в круг и по очереди делают добрые дела.\n";
    cout << "2. В каждом раунде генерируется случайное число от -10 до 10.\n";
    cout << "3. Если число положительное - движение ПО часовой стрелке.\n";
    cout << "4. Если число отрицательное - движение ПРОТИВ часовой стрелки.\n";
    cout << "5. Ученик, на котором остановились, делает доброе дело (рейтинг +1).\n";
    cout << "6. Следующий раунд начинается со следующего ученика по часовой стрелке.\n";

    cout << "\nНажмите Enter, чтобы вернуться в меню...";
    cin.get();
}


// запуск
int main() {
    using namespace std;

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "rus");

    StudentGame* lastGame = nullptr;

    showMenu(lastGame);

    if (lastGame != nullptr) {
        delete lastGame;
    }

    return 0;
}