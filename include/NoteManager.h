#ifndef NOTE_MANAGER_H
#define NOTE_MANAGER_H

#include "abstractNote.h"
#include <memory>
#include <vector>

class NoteManager {
private:
    vector<shared_ptr<abstractNote>> notes;

public:
    // Create
    void addNote(shared_ptr<abstractNote> note);

    // Read
    shared_ptr<abstractNote> getNoteByID(int id) const;
    const vector<shared_ptr<abstractNote>>& getAllNotes() const;
    void displayAllNotes() const;

    // Update
    bool updateNoteTitle(int id, string newTitle);
    bool updateNoteCategory(int id, string newCategory);
    bool updateNoteTags(int id, vector<string> newTags);

    // Delete
    bool deleteNote(int id);

    int getNoteCount() const;
};

#endif