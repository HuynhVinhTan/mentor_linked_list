#include <iostream>
using namespace std;

class Linked_List {
    struct Node {
        int x;
        Node* next;
        Node(int value) : x(value), next(nullptr) {}
    };

    Node* dummy_head;  // dummy_head -> node đầu tiên thật (nếu có)

public:
    Linked_List() {
        dummy_head = new Node(-1);  // Dummy node không dùng dữ liệu
    }

    ~Linked_List() {
        Node* current = dummy_head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

    void insertFirst(int value) {
        Node* newNode = new Node(value);
        newNode->next = dummy_head->next;
        dummy_head->next = newNode;
    }

    void insertLast(int value) {
        Node* newNode = new Node(value);
        Node* tmp = dummy_head;

        while (tmp->next != nullptr) {
            tmp = tmp->next;
        }

        tmp->next = newNode;
    }

    void insertItem(int location, int value) {
        Node* tmp = dummy_head;
        int count = 0;

        while (tmp != nullptr && count < location) {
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
        if (dummy_head->next == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        Node* tmp = dummy_head->next;
        dummy_head->next = tmp->next;
        delete tmp;
    }

    void removeLast() {
        Node* prev = dummy_head;
        Node* curr = dummy_head->next;

        if (curr == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        while (curr->next != nullptr) {
            prev = curr;
            curr = curr->next;
        }

        prev->next = nullptr;
        delete curr;
    }

    void removeAt(int index) {
        Node* prev = dummy_head;
        int count = 0;

        while (prev->next != nullptr && count < index) {
            prev = prev->next;
            count++;
        }

        if (prev->next == nullptr) {
            cout << "Invalid index.\n";
            return;
        }

        Node* tmp = prev->next;
        prev->next = tmp->next;
        delete tmp;
    }

    void printList() const {
        Node* tmp = dummy_head->next;
        while (tmp != nullptr) {
            cout << tmp->x << " -> ";
            tmp = tmp->next;
        }
        cout << "NULL\n";
    }
};

int main() {
    Linked_List list;
    list.insertLast(10);
    list.insertFirst(5);
    list.insertItem(1, 7);   // chèn giữa 5 và 10

    cout << "Initial list:\n";
    list.printList();

    list.removeFirst();
    cout << "After removeFirst:\n";
    list.printList();

    list.removeLast();
    cout << "After removeLast:\n";
    list.printList();

    list.removeAt(0);
    cout << "After removeAt(0):\n";
    list.printList();

    list.removeFirst();  // danh sách rỗng
    list.removeLast();   // danh sách rỗng

    return 0;
}
