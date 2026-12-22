#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    string department;
    float cgpa;
};

class HashTable {
private:
    Student* table;
    bool* occupied;
    int capacity;

    int hashFunction(int rollNo) {
        return rollNo % capacity;
    }

public:
    HashTable(int size) {
        capacity = size;
        table = new Student[capacity];
        occupied = new bool[capacity];
        for (int i = 0; i < capacity; i++) {
            occupied[i] = false;
        }
    }

    ~HashTable() {
        delete[] table;
        delete[] occupied;
    }

    void insert(Student s) {
        int index = hashFunction(s.rollNo);
        while (occupied[index]) {
            index = (index + 1) % capacity;
        }
        table[index] = s;
        occupied[index] = true;
    }

    Student* searchByRollNo(int targetRoll, int& comparisons) {
        comparisons = 0;
        int index = hashFunction(targetRoll);
        int startIndex = index;

        while (occupied[index]) {
            comparisons++;
            if (table[index].rollNo == targetRoll) {
                return &table[index];
            }
            index = (index + 1) % capacity;
            if (index == startIndex) {
                break;
            }
        }
        return nullptr;
    }
};