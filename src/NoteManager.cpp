#include "NoteManager.h"
#include <iostream>

using namespace std;

// Create
void NoteManager::addNote(shared_ptr<abstractNote> note) {
    if (note == nullptr) {
        return;
    }

    if (getNoteByID(note->getID()) != nullptr) {
        return;
    }

    notes.push_back(note);
}

// Read: Find note by ID
shared_ptr<abstractNote> NoteManager::getNoteByID(int id) const {
    for (const auto& note : notes) {
        if (note->getID() == id) {
            return note;
        }
    }

    return nullptr;
}

// Read: Get all notes
const vector<shared_ptr<abstractNote>>& NoteManager::getAllNotes() const {
    return notes;
}

// Read: Display all notes
void NoteManager::displayAllNotes() const {
    if (notes.empty()) {
        cout << "No notes available.\n";
        return;
    }

    for (const auto& note : notes) {
        note->display();
        cout << "--------------------\n";
    }
}

// Update: Title
bool NoteManager::updateNoteTitle(int id, string newTitle) {
    auto note = getNoteByID(id);

    if (note == nullptr) {
        return false;
    }

    note->setTitle(newTitle);
    return true;
}

// Update: Category
bool NoteManager::updateNoteCategory(int id, string newCategory) {
    auto note = getNoteByID(id);

    if (note == nullptr) {
        return false;
    }

    note->setCategory(newCategory);
    return true;
}

// Update: Tags
bool NoteManager::updateNoteTags(int id, vector<string> newTags) {
    auto note = getNoteByID(id);

    if (note == nullptr) {
        return false;
    }

    note->setTags(newTags);
    return true;
}

// Delete
bool NoteManager::deleteNote(int id) {
    for (auto it = notes.begin(); it != notes.end(); ++it) {
        if ((*it)->getID() == id) {
            notes.erase(it);
            return true;
        }
    }

    return false;
}

// Get note count
int NoteManager::getNoteCount() const {
    return notes.size();
}