#include <iostream>
using namespace std;

const int SIZE = 10;

class Queue {
public:
    int arr[SIZE];
    int front, rear;

    Queue() {
        front = -1;
        rear = -1;
    }

    bool isEmpty() {
        return front == -1;
    }

    bool isFull() {
        return rear == SIZE - 1;
    }

    void push(int x) {
        if (isFull()) {
            cout << "Queue is full\n";
            return;
        }
        if (front == -1) front = 0;
        arr[++rear] = x;
    }

    void pop() {
        if (isEmpty()) {
            cout << "Queue is empty\n";
            return;
        }
        front++;
        if (front > rear) {
            front = rear = -1;
        }
    }

    int frontElement() {
        if (isEmpty()) return -1;
        return arr[front];
    }

    int rearElement() {
        if (isEmpty()) return -1;
        return arr[rear];
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty\n";
            return;
        }
        for (int i = front; i <= rear; i++) {
            cout << arr[i] << " ";
        }
        cout << "\n";
    }
};

int main() {
    Queue q;
    int n, x;

    cout << "How many values to push? ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> x;
        q.push(x);
    }

    cout << "Queue: ";
    q.display();

    cout << "How many times to pop? ";
    cin >> n;

    for (int i = 0; i < n; i++) q.pop();

    cout << "Queue: ";
    q.display();

    cout << "Front element: " << q.frontElement() << "\n";
    cout << "Rear element: " << q.rearElement() << "\n";

    return 0;
}
