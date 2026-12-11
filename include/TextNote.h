#ifndef TEXT_NOTE_H
#define TEXT_NOTE_H

#include "abstractNote.h"

class TextNote : public abstractNote {
private:
    string content;

public:
    TextNote(int id, string title, string category, string content);

    void display() const override;

    string getContent() const override;

    int getWordCount() const override;
};

#endif