
#include <iostream>
#include <string>
#include <sstream>
using namespace std;

const int N = 100;

class Queue {

private:
    int arr[N];

    int front;
    int rear;
    int count;

public:
    Queue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    // دریافت اعداد از کاربر
    int getnum() {
        string line;
        int x;
        int n = 0;

        cout << "Enter numbers (max 100): ";

        getline(cin, line);

        stringstream ss(line);

        while (ss >> x) {

            if (!enqueue(x)) {
                cout << "Queue is full!\n";
                break;
            }

            n++;
        }

        return n;
    }

    
    bool enqueue(int x) {

        if (isFull())
            return false;

        rear = (rear + 1) % N;

        arr[rear] = x;
        count++;

        return true;
    }

    
    bool dequeue(int &x) {

        if (isEmpty())
            return false;

        x = arr[front];

        front = (front + 1) % N;

        count--;

        return true;
    }

    
    int getFront() {

        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return -1;
        }

        return arr[front];
    }

    
    int getRear() {

        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return -1;
        }

        return arr[rear];
    }

    
    void display() {

        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return;
        }

        cout << "Queue: ";

        for (int i = 0; i < count; i++) {

            int index = (front + i) % N;

            cout << arr[index] << " ";
        }

        cout << endl;
    }

    
    bool isEmpty() {
        return count == 0;
    }

    
    bool isFull() {
        return count == N;
    }

    
    int size() {
        return count;
    }
};


int main() {

    Queue q;

    q.getnum();

    q.display();

    cout << "First element: " << q.getFront() << endl;
    cout << "Last element: " << q.getRear() << endl;
    cout << "Queue size: " << q.size() << endl;

    int x;

    if (q.dequeue(x)) {
        cout << "Deleted element: " << x << endl;
    }

    q.display();

    q.enqueue(500);

    q.display();

    return 0;
}
