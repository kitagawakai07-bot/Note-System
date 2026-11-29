#ifndef CHECKLIST_NOTE_H
#define CHECKLIST_NOTE_H

#include "abstractNote.h"

class ChecklistNote : public abstractNote {
private:
    vector<string> items;
    vector<bool> completed;

public:
    ChecklistNote(int id, string title, string category);

    void addItem(string item);
    bool markItemCompleted(int index);
    bool removeItem(int index);

    void display() const override;

    string getContent() const override;

    int getWordCount() const override;

    int getTotalItems() const;
    int getCompletedItems() const;
};

#endif