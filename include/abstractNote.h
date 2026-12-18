#ifndef ABSTRACT_NOTE_H
#define ABSTRACT_NOTE_H

#include <string>
#include <vector>

using namespace std;

class abstractNote {
protected:
    int id;
    string title;
    string category;
    vector<string> tags;
    string createdAt;

public:
    abstractNote(int id, string title, string category);

    virtual void display() const = 0;

    virtual string getContent() const = 0;

    virtual int getWordCount() const = 0;

    virtual ~abstractNote();
        // Getters
    int getID() const;
    string getTitle() const;
    string getCategory() const;
    vector<string> getTags() const;
    string getCreatedAt() const;

    // Setters
    void setTitle(string title);
    void setCategory(string category);
    void setTags(vector<string> tags);
    void setCreatedAt(const string& date);
};

#endif
