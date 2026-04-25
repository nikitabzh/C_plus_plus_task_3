#include <iostream>
#include <string>

using namespace std;

template <typename T>
class CircularList {
private:
    struct Node {
        T data;
        Node* next;

        Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* tail;
    size_t count;

public:
    CircularList() : tail(nullptr), count(0) {}

    ~CircularList() {
        clear();
    }

    bool isEmpty() const {
        return count == 0;
    }

    size_t getSize() const {
        return count;
    }

    void push_back(const T& val) {
        Node* newNode = new Node(val);

        if (isEmpty()) {
            tail = newNode;
            tail->next = tail;
        }
        else {
            newNode->next = tail->next;
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    void push_front(const T& val) {
        Node* newNode = new Node(val);

        if (isEmpty()) {
            tail = newNode;
            tail->next = tail;
        }
        else {
            newNode->next = tail->next;
            tail->next = newNode;
        }
        count++;
    }

    void pop_front() {
        if (isEmpty()) return;

        Node* head = tail->next;

        if (head == tail) {
            delete head;
            tail = nullptr;
        }
        else {
            tail->next = head->next;
            delete head;
        }
        count--;
    }

    void clear() {
        while (!isEmpty()) {
            pop_front();
        }
    }

    void print() const {
        if (isEmpty()) {
            cout << "[Список пуст]" << endl;
            return;
        }

        Node* current = tail->next;

        do {
            cout << current->data << " -> ";
            current = current->next;
        } while (current != tail->next);

        cout << "(возврат к началу)" << endl;
    }
};

int main() {
    setlocale(LC_ALL, "rus");

    cout << "=== ТЕСТ 1: Циклический список типа INT ===" << endl;
    CircularList<int> intRing;

    intRing.push_back(1);
    intRing.push_back(2);
    intRing.push_back(3);
    cout << "После добавления в конец (1, 2, 3):" << endl;
    intRing.print();

    intRing.push_front(0);
    cout << "После добавления 0 в начало:" << endl;
    intRing.print();

    intRing.pop_front();
    cout << "После удаления первого элемента (pop_front):" << endl;
    intRing.print();
    cout << "Размер списка: " << intRing.getSize() << "\n\n";

    cout << "=== ТЕСТ 2: Циклический список типа STRING ===" << endl;
    CircularList<string> stringRing;

    stringRing.push_back("Первый");
    stringRing.push_back("Второй");
    stringRing.push_back("Третий");
    cout << "Список строк:" << endl;
    stringRing.print();

    stringRing.push_front("Ноль");
    cout << "После добавления 'Ноль' в начало:" << endl;
    stringRing.print();

    stringRing.clear();
    cout << "После очистки (clear):" << endl;
    stringRing.print();

    return 0;
}