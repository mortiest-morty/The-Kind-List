#include "Game_Exception.h"

// Конструктор: сохраняет сообщение
GameException::GameException(const std::string& msg) : message(msg) {}

// Возвращает сообщение об ошибке
const char* GameException::what() const noexcept {
    return message.c_str();
}