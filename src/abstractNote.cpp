#include "abstractNote.h"

abstractNote::abstractNote(int id, string title, string category) {
    this->id = id;
    this->title = title;
    this->category = category;
}

abstractNote::~abstractNote() {
}
// Getters
int abstractNote::getID() const {
    return id;
}

string abstractNote::getTitle() const {
    return title;
}

string abstractNote::getCategory() const {
    return category;
}

vector<string> abstractNote::getTags() const {
    return tags;
}

string abstractNote::getCreatedAt() const {
    return createdAt;
}

// Setters
void abstractNote::setTitle(string title) {
    this->title = title;
}

void abstractNote::setCategory(string category) {
    this->category = category;
}

void abstractNote::setTags(vector<string> tags) {
    this->tags = tags;
}