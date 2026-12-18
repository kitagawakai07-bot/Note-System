#include "abstractNote.h"

#include <ctime>

abstractNote::abstractNote(int id, string title, string category) {
    this->id = id;
    this->title = title;
    this->category = category;

    const std::time_t now = std::time(nullptr);
    const std::tm* localDate = std::localtime(&now);
    char date[11];
    if (localDate != nullptr && std::strftime(date, sizeof(date), "%Y-%m-%d", localDate) != 0) {
        createdAt = date;
    }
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

void abstractNote::setCreatedAt(const string& date) {
    createdAt = date;
}
