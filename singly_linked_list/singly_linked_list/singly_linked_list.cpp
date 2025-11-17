#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* head = NULL;

void insertAtBeginning(int value) {
    Node* n = new Node;
    n->data = value;
    n->next = head;
    head = n;
}

void insertAtEnd(int value) {
    Node* n = new Node;
    n->data = value;
    n->next = NULL;

    if (head == NULL) {
        head = n;
        return;
    }

    Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = n;
}

void insertAtPosition(int value, int pos) {
    if (pos == 1) {
        insertAtBeginning(value);
        return;
    }

    Node* n = new Node;
    n->data = value;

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

    n->next = temp->next;
    temp->next = n;
}

void deleteFirst() {
    if (head == NULL) {
        cout << "List empty\n";
        return;
    }
    Node* temp = head;
    head = head->next;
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
    while (temp->next->next != NULL)
        temp = temp->next;

    delete temp->next;
    temp->next = NULL;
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

    while (temp != NULL && count < pos - 1) {
        temp = temp->next;
        count++;
    }

    if (temp == NULL || temp->next == NULL) {
        cout << "Position out of range\n";
        return;
    }

    Node* del = temp->next;
    temp->next = temp->next->next;
    delete del;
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
    while (temp->next != NULL && temp->next->data != value)
        temp = temp->next;

    if (temp->next == NULL) {
        cout << "Value not found\n";
        return;
    }

    Node* del = temp->next;
    temp->next = temp->next->next;
    delete del;
}

void display() {
    cout << "List: ";
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL\n";
}

int main() {
    int choice, value, pos;

    while (true) {
        cout << "\n1. Insert at beginning\n2. Insert at end\n3. Insert at position\n4. Delete first\n5. Delete last\n6. Delete at position\n7. Delete by value\n8. Display\n9. Exit\n";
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
            display();
        }
        else if (choice == 9) {
            break;
        }
        else {
            cout << "Invalid choice\n";
        }
    }

    return 0;
}
