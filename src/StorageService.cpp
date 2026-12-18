#include "StorageService.h"
#include <fstream>
#include <sstream>
#include <iostream>

StorageService::StorageService(const string& path) : filePath(path) {}

vector<string> StorageService::split(const string& str, char delimiter) const {
    vector<string> tokens;
    string token;
    istringstream stream(str);
    while (getline(stream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

string StorageService::joinTags(const vector<string>& tags) const {
    string result = "";
    for (size_t i = 0; i < tags.size(); ++i) {
        result += tags[i];
        if (i + 1 < tags.size()) {
            result += ",";
        }
    }
    return result;
}

string StorageService::escapeText(const string& str) const {
    string res = "";
    for (char c : str) {
        if (c == '\n') res += "\\n";
        else if (c == '|') res += "/"; // Tránh ký tự | làm lệch cột
        else res += c;
    }
    return res;
}

string StorageService::unescapeText(const string& str) const {
    string res = "";
    for (size_t i = 0; i < str.size(); ++i) {
        if (str[i] == '\\' && i + 1 < str.size() && str[i + 1] == 'n') {
            res += '\n';
            i++;
        } else {
            res += str[i];
        }
    }
    return res;
}

bool StorageService::saveNotes(const vector<shared_ptr<abstractNote>>& notes) const {
    ofstream outFile(filePath);
    if (!outFile.is_open()) {
        cerr << "Loi: Khong the mo file " << filePath << " de luu!" << endl;
        return false;
    }

    for (const auto& note : notes) {
        string commonFields = to_string(note->getID()) + "|" +
                              escapeText(note->getTitle()) + "|" +
                              escapeText(note->getCategory()) + "|" +
                              joinTags(note->getTags()) + "|" +
                              escapeText(note->getCreatedAt()) + "|";

        // 1. EncryptedNote
        if (auto encNote = dynamic_pointer_cast<EncryptedNote>(note)) {
            outFile << "ENCRYPTED|" << commonFields
                    << escapeText(encNote->getRawContentForStorage()) << "|"
                    << escapeText(encNote->getPassword()) << "\n";
        }
        // 2. CodeNote
        else if (auto codeNote = dynamic_pointer_cast<CodeNote>(note)) {
            outFile << "CODE|" << commonFields
                    << escapeText(codeNote->getContent()) << "|"
                    << escapeText(codeNote->getLanguage()) << "\n";
        }
        // 3. ChecklistNote
        else if (auto checkNote = dynamic_pointer_cast<ChecklistNote>(note)) {
            outFile << "CHECKLIST|" << commonFields
                    << escapeText(checkNote->getContent()) << "|\n";
        }
        // 4. TextNote
        else if (auto textNote = dynamic_pointer_cast<TextNote>(note)) {
            outFile << "TEXT|" << commonFields
                    << escapeText(textNote->getContent()) << "|\n";
        }
    }

    outFile.close();
    return true;
}

vector<shared_ptr<abstractNote>> StorageService::loadNotes() const {
    vector<shared_ptr<abstractNote>> loadedNotes;
    ifstream inFile(filePath);
    if (!inFile.is_open()) {
        cerr << "Thong bao: Chua co file du lieu " << filePath << endl;
        return loadedNotes;
    }

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;

        // Xử lý trường hợp cột cuối cùng (EXTRA) bị rỗng ở cuối dòng
        if (line.back() == '|') {
            line += " "; 
        }

        vector<string> cols = split(line, '|');
        if (cols.size() < 7) continue;

        string type = cols[0];
        int id = stoi(cols[1]);
        string title = unescapeText(cols[2]);
        string category = unescapeText(cols[3]);
        vector<string> tags = cols[4].empty() ? vector<string>{} : split(cols[4], ',');
        string createdAt = unescapeText(cols[5]);
        string content = unescapeText(cols[6]);
        string extra = (cols.size() >= 8 && cols[7] != " ") ? unescapeText(cols[7]) : "";

        shared_ptr<abstractNote> note = nullptr;

        if (type == "ENCRYPTED") {
            note = make_shared<EncryptedNote>(id, title, category, content, extra);
        } 
        else if (type == "CODE") {
            note = make_shared<CodeNote>(id, title, category, content, extra);
        } 
        else if (type == "CHECKLIST") {
            auto checklist = make_shared<ChecklistNote>(id, title, category);
            // Tách lại từng dòng item để đưa vào addItem()
            if (!content.empty()) {
                vector<string> items = split(content, '\n');
                for (const string& item : items) {
                    checklist->addItem(item);
                }
            }
            note = checklist;
        } 
        else if (type == "TEXT") {
            note = make_shared<TextNote>(id, title, category, content);
        }

        if (note != nullptr) {
            note->setTags(tags);
            note->setCreatedAt(createdAt);
            loadedNotes.push_back(note);
        }
    }

    inFile.close();
    return loadedNotes;
}
