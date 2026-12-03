#include "EncryptedNote.h"
#include <iostream>
#include <sstream>

EncryptedNote::EncryptedNote(int id, string title, string category, string rawContent, string password)
    : abstractNote(id, title, category), password(password), isUnlocked(false) {
    // Mã hóa nội dung ngay khi khởi tạo
    this->encryptedContent = xorCipher(rawContent, password);
}

string EncryptedNote::xorCipher(const string& text, const string& key) const {
    if (key.empty()) return text;
    string result = text;
    for (size_t i = 0; i < text.size(); ++i) {
        result[i] = text[i] ^ key[i % key.size()];
    }
    return result;
}

bool EncryptedNote::unlock(const string& inputPassword) {
    if (inputPassword == password) {
        isUnlocked = true;
        return true;
    }
    return false;
}

void EncryptedNote::lock() {
    isUnlocked = false;
}

bool EncryptedNote::getLockStatus() const {
    return isUnlocked;
}

bool EncryptedNote::changePassword(const string& oldPassword, const string& newPassword) {
    if (oldPassword != password) {
        return false;
    }
    string plainText = xorCipher(encryptedContent, password);
    password = newPassword;
    encryptedContent = xorCipher(plainText, password);
    return true;
}

void EncryptedNote::display() const {
    cout << "Title: " << title << " [ENCRYPTED]" << endl;
    cout << "Category: " << category << endl;
    if (isUnlocked) {
        cout << "Content: " << getContent() << endl;
    } else {
        cout << "Content: ******** (Locked - Nhap mat khau de xem)" << endl;
    }
}

string EncryptedNote::getContent() const {
    if (!isUnlocked) {
        return "[LOCKED]";
    }
    return xorCipher(encryptedContent, password);
}

int EncryptedNote::getWordCount() const {
    // Giải mã tạm thời trong bộ nhớ để Member 4 thống kê số từ chính xác
    string plainText = xorCipher(encryptedContent, password);
    stringstream ss(plainText);
    string word;
    int count = 0;
    while (ss >> word) {
        count++;
    }
    return count;
}

string EncryptedNote::getRawContentForStorage() const {
    return xorCipher(encryptedContent, password);
}

string EncryptedNote::getPassword() const {
    return password;
}

void EncryptedNote::setCreatedAt(const string& date) {
    this->createdAt = date;
}