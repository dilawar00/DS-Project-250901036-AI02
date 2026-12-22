#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    string department;
    float cgpa;
};
struct BSTNode {
    Student data;
    BSTNode* left;
    BSTNode* right;
};

class BST {
private:
    BSTNode* root;

    BSTNode* insertHelper(BSTNode* node, Student s) {
        if (node == nullptr) {
            BSTNode* newNode = new BSTNode();
            newNode->data = s;
            newNode->left = nullptr;
            newNode->right = nullptr;
            return newNode;
        }
        if (s.rollNo < node->data.rollNo) {
            node->left = insertHelper(node->left, s);
        } else if (s.rollNo > node->data.rollNo) {
            node->right = insertHelper(node->right, s);
        }
        return node;
    }

    void freeMemory(BSTNode* node) {
        if (node == nullptr) {
            return;
        }
        freeMemory(node->left);
        freeMemory(node->right);
        delete node;
    }

public:
    BST() {
        root = nullptr;
    }

    ~BST() {
        freeMemory(root);
    }

    void insert(Student s) {
        root = insertHelper(root, s);
    }

    Student* searchByRollNo(int targetRoll, int& comparisons) {
        comparisons = 0;
        BSTNode* current = root;
        while (current != nullptr) {
            comparisons++;
            if (targetRoll == current->data.rollNo) {
                return &current->data;
            } else if (targetRoll < current->data.rollNo) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        return nullptr;
    }
};