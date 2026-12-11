#include "ChecklistNote.h"
#include <iostream>
#include <sstream>

using namespace std;

// Constructor
ChecklistNote::ChecklistNote(int id, string title, string category)
    : abstractNote(id, title, category) {
}

// Add item
void ChecklistNote::addItem(string item) {
    items.push_back(item);
    completed.push_back(false);
}

// Mark item completed
bool ChecklistNote::markItemCompleted(int index) {
    if (index < 0 || index >= items.size()) {
        return false;
    }

    completed[index] = true;
    return true;
}

// Remove item
bool ChecklistNote::removeItem(int index) {
    if (index < 0 || index >= items.size()) {
        return false;
    }

    items.erase(items.begin() + index);
    completed.erase(completed.begin() + index);

    return true;
}

// Display
void ChecklistNote::display() const {
    cout << "Title: " << title << endl;
    cout << "Category: " << category << endl;
    cout << "Checklist:" << endl;

    for (int i = 0; i < items.size(); i++) {
        cout << (completed[i] ? "[x] " : "[ ] ")
             << items[i] << endl;
    }
}

// Get content
string ChecklistNote::getContent() const {
    string content;

    for (int i = 0; i < items.size(); i++) {
        content += items[i];

        if (i < items.size() - 1) {
            content += "\n";
        }
    }

    return content;
}

// Word count
int ChecklistNote::getWordCount() const {
    int count = 0;

    for (const string& item : items) {
        stringstream ss(item);
        string word;

        while (ss >> word) {
            count++;
        }
    }

    return count;
}

// Get total items
int ChecklistNote::getTotalItems() const {
    return items.size();
}

// Get completed items
int ChecklistNote::getCompletedItems() const {
    int count = 0;

    for (bool status : completed) {
        if (status) {
            count++;
        }
    }

    return count;
}