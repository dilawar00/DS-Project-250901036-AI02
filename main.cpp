#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>

#define Student Student_Stack
#include "../src/stack.h"
#undef Student

#define Student Student_BST
#include "../src/Bst.h"
#undef Student

#define Student Student_Hash
#include "../src/hashtable.h"
#undef Student

using namespace std;
using namespace std::chrono;

int main() {
    const int MAX_SIZE = 75000;
    const int HASH_SIZE = 100003;

    // 1. Teeno data structures ke objects bana rahe hain
    ArrayStack stack(MAX_SIZE);
    BST bst;
    HashTable hashTable(HASH_SIZE);

    // 2. CSV file open kar rahe hain
    ifstream file("../data_scripts/students_75k.csv");
    if (!file.is_open()) {
        file.open("data_scripts/students_75k.csv");
    }
    if (!file.is_open()) {
        cout << "Error: students_75k.csv file nahi mili!" << endl;
        return 1;
    }

    string line;
    getline(file, line); // Header line skip kar rahe hain

    int count = 0;
    while (getline(file, line) && count < MAX_SIZE) {
        stringstream ss(line);
        string rollStr, name, cgpaStr;

        getline(ss, rollStr, ',');
        getline(ss, name, ',');
        getline(ss, cgpaStr, ',');

        if (rollStr.empty() || cgpaStr.empty()) continue;

        int r = stoi(rollStr);
        float c = stof(cgpaStr);
        string dept = "N/A";

        // STACK mein data insert ho raha hai
        Student_Stack s1 = {r, name, dept, c};
        stack.push(s1);

        // BST mein data insert ho raha hai
        Student_BST s2 = {r, name, dept, c};
        bst.insert(s2);

        // HASH TABLE mein data insert ho raha hai
        Student_Hash s3 = {r, name, dept, c};
        hashTable.insert(s3);

        count++;
    }
    file.close();

    cout << "Successfully loaded " << count << " student records!" << endl;

    int targetRoll;
    const int RUNS = 50000;

    while (true) {
        cout << "\nEnter Roll Number to search (0 to exit): ";
        cin >> targetRoll;
        if (targetRoll == 0) break;

        // --- 1. STACK SEARCH CALL ---
        int stackComp = 0;
        int resStack = -1;
        auto sStart = high_resolution_clock::now();
        for (int i = 0; i < RUNS; i++) {
            stackComp = 0;
            resStack = stack.searchByRollNo(targetRoll, stackComp);
        }
        auto sEnd = high_resolution_clock::now();
        auto stackTime = duration_cast<microseconds>(sEnd - sStart).count();

        cout << "\n[1] STACK:" << endl;
        cout << "Comparisons: " << stackComp << " | Time (50000 runs): " << stackTime << " us" << endl;

        // --- 2. BST SEARCH CALL ---
        int bstComp = 0;
        Student_BST* resBST = nullptr;
        auto bStart = high_resolution_clock::now();
        for (int i = 0; i < RUNS; i++) {
            bstComp = 0;
            resBST = bst.searchByRollNo(targetRoll, bstComp);
        }
        auto bEnd = high_resolution_clock::now();
        auto bstTime = duration_cast<microseconds>(bEnd - bStart).count();

        cout << "\n[2] BST:" << endl;
        cout << "Comparisons: " << bstComp << " | Time (50000 runs): " << bstTime << " us" << endl;

        // --- 3. HASH TABLE SEARCH CALL ---
        int hashComp = 0;
        Student_Hash* resHash = nullptr;
        auto hStart = high_resolution_clock::now();
        for (int i = 0; i < RUNS; i++) {
            hashComp = 0;
            resHash = hashTable.searchByRollNo(targetRoll, hashComp);
        }
        auto hEnd = high_resolution_clock::now();
        auto hashTime = duration_cast<microseconds>(hEnd - hStart).count();

        cout << "\n[3] HASH TABLE:" << endl;
        cout << "Comparisons: " << hashComp << " | Time (50000 runs): " << hashTime << " us" << endl;

        // Student ki details print kar rahe hain
        if (resHash != nullptr) {
            cout << "\nStudent Found -> Name: " << resHash->name
                 << " | CGPA: " << resHash->cgpa << endl;
        } else {
            cout << "\nStudent Not Found!" << endl;
        }
    }

    return 0;
}