#ifndef CODE_NOTE_H
#define CODE_NOTE_H

#include "abstractNote.h"

class CodeNote : public abstractNote {
private:
    string code;
    string language;

public:
    CodeNote(int id, string title, string category, string code, string language);

    void display() const override;

    string getContent() const override;

    int getWordCount() const override;

    string getLanguage() const;
    void setLanguage(string language);
};

#endif