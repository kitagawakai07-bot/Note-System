#ifndef STORAGE_SERVICE_H
#define STORAGE_SERVICE_H

#include "abstractNote.h"
#include "TextNote.h"
#include "ChecklistNote.h"
#include "CodeNote.h"
#include "EncryptedNote.h"
#include <vector>
#include <memory>
#include <string>

using namespace std;

class StorageService {
private:
    string filePath;

    vector<string> split(const string& str, char delimiter) const;
    string joinTags(const vector<string>& tags) const;
    string escapeText(const string& str) const;
    string unescapeText(const string& str) const;

public:
    StorageService(const string& path = "notes_data.txt");

    // Lưu toàn bộ danh sách Note từ NoteManager xuống file
    bool saveNotes(const vector<shared_ptr<abstractNote>>& notes) const;

    // Tải dữ liệu từ file lên và khôi phục đúng từng loại Note
    vector<shared_ptr<abstractNote>> loadNotes() const;
};

#endif