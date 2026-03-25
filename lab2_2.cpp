#include <iostream>
#include <string>
#include <sstream>
#include <limits>

using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int value) : data(value), next(nullptr) {}
};

class Queue {
private:
    Node* front;
    Node* rear;

public:
    Queue() : front(nullptr), rear(nullptr) {}

    ~Queue() {
        clearRecursive(front);
    }

    bool isEmpty() const {
        return front == nullptr;
    }

    void enqueue(int value) {
        Node* newNode = new Node(value);
        if (isEmpty()) {
            front = rear = newNode;
        }
        else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    int dequeue() {
        if (isEmpty()) {
            throw runtime_error("Очередь пуста");
        }
        Node* temp = front;
        int value = temp->data;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
        return value;
    }

    int getFront() const {
        if (isEmpty()) {
            throw runtime_error("Очередь пуста");
        }
        return front->data;
    }

    void print() const {
        if (isEmpty()) {
            cout << "Список пуст" << endl;
            return;
        }
        cout << "Содержимое очереди (начало -> конец): ";
        Node* current = front;
        while (current) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    void insertOneBeforeNegative() {
        if (isEmpty()) {
            cout << "Очередь пуста, вставка невозможна" << endl;
            return;
        }

        Node* current = front;
        Node* prev = nullptr;
        int inserted = 0;

        while (current) {
            if (current->data < 0) {
                Node* newNode = new Node(1);
                if (prev == nullptr) {
                    newNode->next = front;
                    front = newNode;
                    prev = newNode;
                }
                else {
                    newNode->next = current;
                    prev->next = newNode;
                    prev = newNode;
                }
                inserted++;
            }
            prev = current;
            current = current->next;
        }

        Node* temp = front;
        while (temp && temp->next) {
            temp = temp->next;
        }
        rear = temp;

        cout << "Вставлено " << inserted << " узлов со значением 1 перед отрицательными элементами" << endl;
    }

    void removeNegatives() {
        if (isEmpty()) {
            cout << "Очередь пуста, удаление невозможно" << endl;
            return;
        }

        int removed = 0;

        while (front && front->data < 0) {
            dequeue();
            removed++;
        }

        if (isEmpty()) return;

        Node* current = front->next;
        Node* prev = front;

        while (current) {
            if (current->data < 0) {
                prev->next = current->next;
                if (current == rear) {
                    rear = prev;
                }
                delete current;
                current = prev->next;
                removed++;
            }
            else {
                prev = current;
                current = current->next;
            }
        }

        cout << "Удалено " << removed << " отрицательных элементов" << endl;
    }

    int countOccurrences(int target) const {
        int count = 0;
        Node* current = front;
        while (current) {
            if (current->data == target) {
                count++;
            }
            current = current->next;
        }
        return count;
    }

    void clearRecursive(Node* node) {
        if (node == nullptr) return;
        clearRecursive(node->next);
        delete node;
    }

    void clearRecursive() {
        if (isEmpty()) {
            cout << "Очередь уже пуста" << endl;
            return;
        }
        clearRecursive(front);
        front = rear = nullptr;
        cout << "Очередь полностью удалена (рекурсивно)" << endl;
    }

    int getSize() const {
        int size = 0;
        Node* current = front;
        while (current) {
            size++;
            current = current->next;
        }
        return size;
    }
};

bool getValidInteger(const string& prompt, int& value, bool allowZero = true) {
    string input;
    cout << prompt;
    getline(cin, input);

    if (input.empty()) {
        cout << "Ошибка: ввод не может быть пустым" << endl;
        return false;
    }

    stringstream ss(input);
    ss >> value;

    if (ss.fail() || !ss.eof()) {
        cout << "Ошибка: введите целое число" << endl;
        return false;
    }

    if (!allowZero && value == 0) {
        cout << "Ошибка: ноль не допустим в данном контексте" << endl;
        return false;
    }

    return true;
}

void buildQueue(Queue& queue) {
    int value;
    string input;

    cout << "\n=== Построение очереди ===" << endl;
    cout << "Введите целые числа для добавления в очередь (0 - окончание ввода):" << endl;

    while (true) {
        cout << "Введите число: ";
        getline(cin, input);

        if (input.empty()) {
            cout << "Ошибка: ввод не может быть пустым" << endl;
            continue;
        }

        if (input == "0") {
            break;
        }

        stringstream ss(input);
        ss >> value;

        if (ss.fail() || !ss.eof()) {
            cout << "Ошибка: введите целое число или 0 для завершения" << endl;
            continue;
        }

        queue.enqueue(value);
    }

    cout << "\nПостроение очереди завершено" << endl;
    queue.print();
}

void handleCountOccurrences(const Queue& queue) {
    if (queue.isEmpty()) {
        cout << "Очередь пуста, подсчет невозможен" << endl;
        return;
    }

    int target;
    if (getValidInteger("Введите число для подсчета вхождений: ", target, true)) {
        int count = queue.countOccurrences(target);
        cout << "Число " << target << " встречается в очереди " << count << " раз(а)" << endl;
    }
}

void handleDequeue(Queue& queue) {
    if (queue.isEmpty()) {
        cout << "Очередь пуста, невозможно извлечь элемент" << endl;
        return;
    }

    try {
        int value = queue.dequeue();
        cout << "Извлечен элемент: " << value << endl;
        cout << "Очередь после извлечения: ";
        queue.print();
    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

void showMenu() {
    cout << "\n=== МЕНЮ ===" << endl;
    cout << "1. Вставить единицы перед отрицательными элементами" << endl;
    cout << "2. Удалить все отрицательные элементы" << endl;
    cout << "3. Подсчитать вхождения заданного числа" << endl;
    cout << "4. Рекурсивно удалить всю очередь" << endl;
    cout << "0. Выход из программы" << endl;
    cout << "Выберите действие: ";
}

int main() {

    setlocale(LC_ALL, "Russian");

    Queue queue;
    int choice;
    string input;

    cout << "=== Программа для работы с очередью ===" << endl;

    buildQueue(queue);

    if (queue.isEmpty()) {
        cout << "\nОчередь пуста. Добавьте элементы для работы с программой." << endl;
        int value;
        cout << "Введите первое число (0 для выхода): ";
        getline(cin, input);
        if (input != "0") {
            stringstream ss(input);
            if (ss >> value && ss.eof()) {
                queue.enqueue(value);
            }
        }
    }

    while (true) {

        showMenu();
        getline(cin, input);

        if (input.empty()) {
            cout << "Ошибка: введите номер действия" << endl;
            continue;
        }

        stringstream ss(input);
        ss >> choice;

        if (ss.fail() || !ss.eof()) {
            cout << "Ошибка: введите целое число от 0 до 8" << endl;
            continue;
        }

        if (choice == 0) {
            cout << "Завершение работы программы" << endl;
            break;
        }

        switch (choice) {

        case 1:
            queue.insertOneBeforeNegative();
            cout << "Результат: ";
            queue.print();
            break;

        case 2:
            queue.removeNegatives();
            cout << "Результат: ";
            queue.print();
            break;

        case 3:
            handleCountOccurrences(queue);
            break;

        case 4:
            queue.clearRecursive();
            cout << "Результат: ";
            queue.print();
            break;

        default:
            cout << "Ошибка: введите число от 0 до 4" << endl;
            break;
        }
    }

    return 0;
}