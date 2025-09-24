#include <iostream>
using namespace std;

class Linked_List {
    struct Node {
        int x;
        Node* next;
        Node(){};
        Node(int value) : x(value), next(nullptr) {}
    };

    Node* head;

public:
    Linked_List():head(){}

    Linked_List(int value) {
        head = new Node(value);
    }

    ~Linked_List() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

    void insertFirst(int value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
    }

    void insertLast(int value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
            return;
        }

        Node* tmp = head;
        while (tmp->next != nullptr) {
            tmp = tmp->next;
        }
        tmp->next = newNode;
    }

    void insertAt(int location, int value) {
        if (location == 0) {
            insertFirst(value);
            return;
        }

        Node* tmp = head;
        int count = 0;

        while (tmp != nullptr && count < location - 1) {
            tmp = tmp->next;
            count++;
        }

        if (tmp == nullptr) {
            cout << "Invalid location.\n";
            return;
        }

        Node* newNode = new Node(value);
        newNode->next = tmp->next;
        tmp->next = newNode;
    }

    void removeFirst() {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }

    void removeLast() {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        if (head->next == nullptr) {
            delete head;
            head = nullptr;
            return;
        }

        Node* prev = nullptr;
        Node* curr = head;
        while (curr->next != nullptr) {
            prev = curr;
            curr = curr->next;
        }

        prev->next = nullptr;
        delete curr;
    }

    void removeAt(int index) {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        if (index == 0) {
            removeFirst();
            return;
        }

        Node* prev = head;
        int count = 0;

        while (prev != nullptr && count < index - 1) {
            prev = prev->next;
            count++;
        }

        if (prev == nullptr || prev->next == nullptr) {
            cout << "Invalid index.\n";
            return;
        }

        Node* tmp = prev->next;
        prev->next = tmp->next;
        delete tmp;
    }

    // In danh sách
    void printList() const {
        Node* tmp = head;
        while (tmp != nullptr) {
            cout << tmp->x << " -> ";
            tmp = tmp->next;
        }
        cout << "NULL\n";
    }
};


int main() {
    // test case 1:
    Linked_List list(10);
    list.insertFirst(5);
    list.insertLast(15);
    list.insertAt(1, 7); // chèn vào giữa

    cout << "Initial: ";
    list.printList();

    list.removeFirst();   // xóa 5
    cout << "After removeFirst: ";
    list.printList();

    list.removeLast();    // xóa 15
    cout << "After removeLast: ";
    list.printList();

    list.removeAt(1);     // xóa 10
    cout << "After removeAt(1): ";
    list.printList();

    list.removeAt(5);     // invalid
    list.removeFirst();   // xóa hết
    list.removeFirst();   // danh sách rỗng

// ---------------------------------------------------- //
    // test case 2: 
    Linked_List test;
    test.insertLast(12);

    test.printList();
}
