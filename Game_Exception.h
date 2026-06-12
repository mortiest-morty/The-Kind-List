#ifndef GAME_EXCEPTION_H
#define GAME_EXCEPTION_H

#include <exception>
#include <string>

// Пользовательское исключение для игры
class GameException : public std::exception {
private:
    std::string message;      // Текст ошибки

public:
    // Конструктор: сохраняет сообщение
    GameException(const std::string& msg);

    // Деструктор (виртуальный, для корректного наследования)
    virtual ~GameException() noexcept = default;

    // Возвращает сообщение об ошибке (переопределение виртуальной функции)
    const char* what() const noexcept override;
};

#endif 