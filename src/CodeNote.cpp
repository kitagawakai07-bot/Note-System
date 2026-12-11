#include "CodeNote.h"
#include <iostream>
#include <sstream>

using namespace std;

// Constructor
CodeNote::CodeNote(int id, string title, string category, string code, string language)
    : abstractNote(id, title, category) {
    this->code = code;
    this->language = language;
}

// Display
void CodeNote::display() const {
    cout << "Title: " << title << endl;
    cout << "Category: " << category << endl;
    cout << "Language: " << language << endl;
    cout << "Code:\n" << code << endl;
}

// Get content
string CodeNote::getContent() const {
    return code;
}

// Word count
int CodeNote::getWordCount() const {
    stringstream ss(code);
    string word;
    int count = 0;

    while (ss >> word) {
        count++;
    }

    return count;
}

// Get language
string CodeNote::getLanguage() const {
    return language;
}

// Set language
void CodeNote::setLanguage(string language) {
    this->language = language;
}