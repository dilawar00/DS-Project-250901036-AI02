#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int TOTAL = 75000;
int rollNo[TOTAL];

int main() {
    srand(time(0));

    for (int i = 0; i < TOTAL; i++) {
        rollNo[i] = 2500001 + i;
    }

    for (int i = 0; i < TOTAL; i++) {
        int r = rand() % TOTAL;
        int temp = rollNo[i];
        rollNo[i] = rollNo[r];
        rollNo[r] = temp;
    }

    ofstream file("students_75k.csv");
    if (!file) {
        cout << "Error: Could not create students_75k.csv" << endl;
        return 1;
    }

    file << "RollNo,Name,CGPA\n";
    for (int i = 0; i < TOTAL; i++) {
        float cgpa = 2.0f + (rand() % 201) / 100.0f;
        file << rollNo[i] << ",Student_" << (i + 1) << "," << cgpa << "\n";
    }

    file.close();
    cout << "Successfully generated 75,000 records in students_75k.csv" << endl;
    return 0;
}