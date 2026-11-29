#include "TextNote.h"
#include <sstream>
#include <iostream>

// Constructor
TextNote::TextNote(int id, string title, string category, string content)
    : abstractNote(id, title, category) {
    this->content = content;
}

// Display
void TextNote::display() const {
    cout << "Title: " << title << endl;
    cout << "Category: " << category << endl;
    cout << "Content: " << content << endl;
}

// Get content
string TextNote::getContent() const {
    return content;
}

// Word count
int TextNote::getWordCount() const {
    stringstream ss(content);
    string word;
    int count = 0;

    while (ss >> word) {
        count++;
    }

    return count;
}