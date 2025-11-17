#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
};

Node* head = nullptr;

int getLength() {
    if (!head) return 0;
    int len = 0;
    Node* temp = head;
    do {
        len++;
        temp = temp->next;
    } while (temp != head);
    return len;
}

void insertAtBeginning(int value) {
    Node* n = new Node{ value, nullptr, nullptr };
    if (!head) {
        n->next = n->prev = n;
        head = n;
        return;
    }
    Node* tail = head->prev;
    n->next = head;
    n->prev = tail;
    tail->next = n;
    head->prev = n;
    head = n;
}

void insertAtEnd(int value) {
    if (!head) {
        insertAtBeginning(value);
        return;
    }
    Node* n = new Node{ value, nullptr, nullptr };
    Node* tail = head->prev;
    tail->next = n;
    n->prev = tail;
    n->next = head;
    head->prev = n;
}

void insertAtPosition(int value, int pos) {
    int len = getLength();
    if (pos < 1 || pos > len + 1) {
        cout << "Position out of range\n";
        return;
    }
    if (pos == 1) {
        insertAtBeginning(value);
        return;
    }
    if (pos == len + 1) {
        insertAtEnd(value);
        return;
    }
    Node* temp = head;
    for (int i = 1; i < pos - 1; ++i)
        temp = temp->next;
    Node* n = new Node{ value, nullptr, nullptr };
    n->next = temp->next;
    n->prev = temp;
    temp->next->prev = n;
    temp->next = n;
}

void deleteFirst() {
    if (!head) {
        cout << "List empty\n";
        return;
    }
    if (head->next == head) {
        delete head;
        head = nullptr;
        return;
    }
    Node* tail = head->prev;
    Node* temp = head;
    head = head->next;
    tail->next = head;
    head->prev = tail;
    delete temp;
}

void deleteLast() {
    if (!head) {
        cout << "List empty\n";
        return;
    }
    if (head->next == head) {
        delete head;
        head = nullptr;
        return;
    }
    Node* tail = head->prev;
    Node* prev = tail->prev;
    prev->next = head;
    head->prev = prev;
    delete tail;
}

void deleteAtPosition(int pos) {
    int len = getLength();
    if (!head) {
        cout << "List empty\n";
        return;
    }
    if (pos < 1 || pos > len) {
        cout << "Position out of range\n";
        return;
    }
    if (pos == 1) {
        deleteFirst();
        return;
    }
    Node* temp = head;
    for (int i = 1; i < pos; ++i)
        temp = temp->next;
    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    delete temp;
}

void deleteByValue(int value) {
    if (!head) {
        cout << "List empty\n";
        return;
    }
    Node* temp = head;
    bool found = false;
    do {
        if (temp->data == value) {
            found = true;
            break;
        }
        temp = temp->next;
    } while (temp != head);

    if (!found) {
        cout << "Value not found\n";
        return;
    }

    if (temp == head) {
        deleteFirst();
        return;
    }

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    delete temp;
}

void displayForward() {
    if (!head) {
        cout << "Forward: NULL\n";
        return;
    }
    cout << "Forward: ";
    Node* temp = head;
    do {
        cout << temp->data << " <-> ";
        temp = temp->next;
    } while (temp != head);
    cout << "(back to head)\n";
}

void displayBackward() {
    if (!head) {
        cout << "Backward: NULL\n";
        return;
    }
    cout << "Backward: ";
    Node* tail = head->prev;
    Node* temp = tail;
    do {
        cout << temp->data << " <-> ";
        temp = temp->prev;
    } while (temp != tail);
    cout << "(back to tail)\n";
}

int main() {
    int choice, value, pos;

    while (true) {
        cout << "\n1. Insert at beginning\n2. Insert at end\n3. Insert at position\n4. Delete first\n5. Delete last\n6. Delete at position\n7. Delete by value\n8. Display forward\n9. Display backward\n10. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
        case 1:
            cout << "Value: ";
            cin >> value;
            insertAtBeginning(value);
            break;
        case 2:
            cout << "Value: ";
            cin >> value;
            insertAtEnd(value);
            break;
        case 3:
            cout << "Value and position: ";
            cin >> value >> pos;
            insertAtPosition(value, pos);
            break;
        case 4:
            deleteFirst();
            break;
        case 5:
            deleteLast();
            break;
        case 6:
            cout << "Position: ";
            cin >> pos;
            deleteAtPosition(pos);
            break;
        case 7:
            cout << "Value: ";
            cin >> value;
            deleteByValue(value);
            break;
        case 8:
            displayForward();
            break;
        case 9:
            displayBackward();
            break;
        case 10:
            return 0;
        default:
            cout << "Invalid choice\n";
        }
    }
    return 0;
}