cpp
#ifndef ENCRYPTED_NOTE_H
#define ENCRYPTED_NOTE_H

#include "abstractNote.h"
#include <string>

using namespace std;

class EncryptedNote : public abstractNote {
private:
    string encryptedContent; // Nội dung sau khi mã hóa
    string password;         // Mật khẩu bảo vệ
    bool isUnlocked;         // Trạng thái đang khóa (false) hay đã mở (true)

    // Hàm mã hóa/giải mã đối xứng XOR
    string xorCipher(const string& text, const string& key) const;

public:
    EncryptedNote(int id, string title, string category, string rawContent, string password);

    // Chức năng bảo mật mật khẩu
    bool unlock(const string& inputPassword);
    void lock();
    bool getLockStatus() const;
    bool changePassword(const string& oldPassword, const string& newPassword);

    // Override 3 hàm thuần ảo từ abstractNote
    void display() const override;
    string getContent() const override;
    int getWordCount() const override;

    // Getter & Setter phục vụ StorageService lưu trữ
    string getRawContentForStorage() const;
    string getPassword() const;
    void setCreatedAt(const string& date);
};

#endif
