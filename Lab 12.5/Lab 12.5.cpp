// Lab 12.5.cpp : This file contains the 'main' function. Program execution begins and ends there.
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <Windows.h>

using namespace std;

struct Node {
    string word;
    Node* next;
};

void push(Node*& top, string value) {
    Node* newNode = new Node;
    newNode->word = value;
    newNode->next = top;
    top = newNode;
}

// Функція з рівною табличкою
void printStack(Node* top) {
    if (top == nullptr) {
        cout << "Stack is empty." << endl;
        return;
    }
    Node* current = top;
    cout << "\n--- Stack Content (LIFO) ---" << endl;
    cout << "----------------------------" << endl; // Верхня межа
    while (current != nullptr) {
        // setw(12) робить відступ для слова, а left вирівнює його по лівому краю
        // Другий | тепер завжди буде на одній і тій же позиції
        cout << "| " << setw(24) << left << current->word << " |" << endl;
        current = current->next;
    }
    cout << "----------------------------" << endl; // Нижня межа
}

void clearStack(Node*& top) {
    while (top != nullptr) {
        Node* temp = top;
        top = top->next;
        delete temp;
    }
}

void createStackFromFile(Node*& top, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return;
    }
    string word;
    while (file >> word) {
        push(top, word);
    }
    file.close();
}

void countWordFrequencies(Node* top) {
    if (top == nullptr) return;

    struct CheckedNode { string word; CheckedNode* next; };
    CheckedNode* checkedList = nullptr;

    Node* current = top;
    cout << "\nFrequency Results:" << endl;

    while (current != nullptr) {
        bool alreadyChecked = false;
        CheckedNode* tempChecked = checkedList;
        while (tempChecked != nullptr) {
            if (tempChecked->word == current->word) {
                alreadyChecked = true;
                break;
            }
            tempChecked = tempChecked->next;
        }

        if (!alreadyChecked) {
            int count = 0;
            Node* searchNode = top;
            while (searchNode != nullptr) {
                if (searchNode->word == current->word) count++;
                searchNode = searchNode->next;
            }
            cout << "Word '" << setw(10) << left << current->word << "' appears " << count << " time(s)." << endl;

            checkedList = new CheckedNode{ current->word, checkedList };
        }
        current = current->next;
    }

    while (checkedList != nullptr) {
        CheckedNode* temp = checkedList;
        checkedList = checkedList->next;
        delete temp;
    }
}

int main() {
    string filename = "input.txt";

    ifstream testFile(filename);
    string check;
    if (!(testFile >> check)) {
        testFile.close();
        ofstream outFile(filename);
        outFile << "apple pear banana apple plum pear apple";
        outFile.close();
    }
    else {
        testFile.close();
    }

    Node* stackTop = nullptr;

    createStackFromFile(stackTop, filename);
    printStack(stackTop);
    countWordFrequencies(stackTop);

    cout << "\nPress Enter to open the file in Notepad..." << endl;
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
    cin.get();

    string command = "notepad.exe " + filename;
    system(command.c_str());

    clearStack(stackTop);
    return 0;
}