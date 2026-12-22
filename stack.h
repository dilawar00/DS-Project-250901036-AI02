#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    string department;
    float cgpa;
};

class ArrayStack {
private:
    Student* arr;
    int capacity;
    int top;

public:
    ArrayStack(int size) {
        capacity = size;
        arr = new Student[capacity];
        top = -1;
    }

    ~ArrayStack() {
        delete[] arr;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == capacity - 1;
    }

    void push(Student s) {
        if (isFull()) {
            return;
        }
        top++;
        arr[top] = s;
    }

    Student pop() {
        Student emptyStudent = {-1, "", "", 0.0};
        if (isEmpty()) {
            return emptyStudent;
        }
        Student s = arr[top];
        top--;
        return s;
    }

    int searchByRollNo(int targetRoll, int& comparisons) {
        comparisons = 0;
        for (int i = top; i >= 0; i--) {
            comparisons++;
            if (arr[i].rollNo == targetRoll) {
                return i;
            }
        }
        return -1;
    }

    Student getAt(int index) {
        return arr[index];
    }

    int size() {
        return top + 1;
    }
};