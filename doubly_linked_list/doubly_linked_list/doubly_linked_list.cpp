#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
};

Node* head = NULL;

void insertAtBeginning(int value) {
    Node* n = new Node;
    n->data = value;
    n->prev = NULL;
    n->next = head;

    if (head != NULL)
        head->prev = n;

    head = n;
}

void insertAtEnd(int value) {
    Node* n = new Node;
    n->data = value;
    n->next = NULL;

    if (head == NULL) {
        n->prev = NULL;
        head = n;
        return;
    }

    Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = n;
    n->prev = temp;
}

void insertAtPosition(int value, int pos) {
    if (pos == 1) {
        insertAtBeginning(value);
        return;
    }

    Node* temp = head;
    int count = 1;

    while (temp != NULL && count < pos - 1) {
        temp = temp->next;
        count++;
    }

    if (temp == NULL) {
        cout << "Position out of range\n";
        return;
    }

    Node* n = new Node;
    n->data = value;

    n->next = temp->next;
    n->prev = temp;

    if (temp->next != NULL)
        temp->next->prev = n;

    temp->next = n;
}

void deleteFirst() {
    if (head == NULL) {
        cout << "List empty\n";
        return;
    }

    Node* temp = head;
    head = head->next;

    if (head != NULL)
        head->prev = NULL;

    delete temp;
}

void deleteLast() {
    if (head == NULL) {
        cout << "List empty\n";
        return;
    }

    if (head->next == NULL) {
        delete head;
        head = NULL;
        return;
    }

    Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->prev->next = NULL;
    delete temp;
}

void deleteAtPosition(int pos) {
    if (head == NULL) {
        cout << "List empty\n";
        return;
    }

    if (pos == 1) {
        deleteFirst();
        return;
    }

    Node* temp = head;
    int count = 1;

    while (temp != NULL && count < pos) {
        temp = temp->next;
        count++;
    }

    if (temp == NULL) {
        cout << "Position out of range\n";
        return;
    }

    if (temp->prev != NULL)
        temp->prev->next = temp->next;

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    delete temp;
}

void deleteByValue(int value) {
    if (head == NULL) {
        cout << "List empty\n";
        return;
    }

    if (head->data == value) {
        deleteFirst();
        return;
    }

    Node* temp = head;
    while (temp != NULL && temp->data != value)
        temp = temp->next;

    if (temp == NULL) {
        cout << "Value not found\n";
        return;
    }

    if (temp->prev != NULL)
        temp->prev->next = temp->next;

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    delete temp;
}

void displayForward() {
    Node* temp = head;
    cout << "Forward: ";
    while (temp != NULL) {
        cout << temp->data << " <-> ";
        temp = temp->next;
    }
    cout << "NULL\n";
}

void displayBackward() {
    if (head == NULL) {
        cout << "Backward: NULL\n";
        return;
    }

    Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    cout << "Backward: ";
    while (temp != NULL) {
        cout << temp->data << " <-> ";
        temp = temp->prev;
    }
    cout << "NULL\n";
}

int main() {
    int choice, value, pos;

    while (true) {
        cout << "\n1. Insert at beginning\n2. Insert at end\n3. Insert at position\n4. Delete first\n5. Delete last\n6. Delete at position\n7. Delete by value\n8. Display forward\n9. Display backward\n10. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cin >> value;
            insertAtBeginning(value);
        }
        else if (choice == 2) {
            cin >> value;
            insertAtEnd(value);
        }
        else if (choice == 3) {
            cin >> value >> pos;
            insertAtPosition(value, pos);
        }
        else if (choice == 4) {
            deleteFirst();
        }
        else if (choice == 5) {
            deleteLast();
        }
        else if (choice == 6) {
            cin >> pos;
            deleteAtPosition(pos);
        }
        else if (choice == 7) {
            cin >> value;
            deleteByValue(value);
        }
        else if (choice == 8) {
            displayForward();
        }
        else if (choice == 9) {
            displayBackward();
        }
        else if (choice == 10) {
            break;
        }
        else {
            cout << "Invalid choice\n";
        }
    }

    return 0;
}
