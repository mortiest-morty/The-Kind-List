#include "Student_Node_and_Game.h"
#include "Student.h"

// ==================== РЕАЛИЗАЦИЯ КЛАССА StudentNode ====================



// ================= КОНСТРУКТОРЫ И ДЕСТРУКТОР =================
// конструктор по умолчанию
StudentNode::StudentNode() : data(nullptr), prev(nullptr), next(nullptr) {}

//конструктор с указателем на Student
StudentNode::StudentNode(Student* student) : data(student), prev(nullptr), next(nullptr) {}

// конструктор с именем (создаёт Student внутри)
StudentNode::StudentNode(const std::string& name) : data(new Student(name)), prev(nullptr), next(nullptr) {}

// деструктор (удаляет Student)
StudentNode::~StudentNode() {
    delete data;
}


// ================= СЕТТЕРЫ =================
void StudentNode::setData(Student* student) {       // установить данные узла
    data = student;
}

void StudentNode::setPrev(StudentNode* prevNode) {  // установить предыдущий узел
    prev = prevNode;
}

void StudentNode::setNext(StudentNode* nextNode) {  // установить следующий узел
    next = nextNode;
}


// ================= ВСПОМОГАТЕЛЬНЫЕ МЕТОДЫ =================
std::string StudentNode::getName() const {     // получить имя ученика
    return data ? data->getName() : "";
}

int StudentNode::getRating() const {           // получить рейтинг ученика
    return data ? data->getRating() : 0;
}

void StudentNode::incrementRating() {          // увеличение рейтинг ученика на 1
    if (data) data->incrementRating();
}