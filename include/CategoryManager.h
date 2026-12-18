#ifndef CATEGORY_MANAGER_H
#define CATEGORY_MANAGER_H

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "abstractNote.h"

// CategoryManager: quan ly Category va Tag cua cac Note.
// Lam viec tren danh sach lay tu getAllNotes() cua Member 1.
// Moi phep so sanh category/tag deu KHONG phan biet hoa thuong.
class CategoryManager {
public:
    using NotePtr  = std::shared_ptr<abstractNote>;
    using NoteList = std::vector<NotePtr>;

    // ===== Category =====

    // Danh sach category khong trung lap, sap xep A-Z.
    static std::vector<std::string> getAllCategories(const NoteList& notes);

    // Cac Note thuoc mot category.
    static NoteList getNotesByCategory(const NoteList& notes, const std::string& category);

    // So Note trong tung category.
    static std::map<std::string, int> countNotesByCategory(const NoteList& notes);

    // Kiem tra category co ton tai khong.
    static bool hasCategory(const NoteList& notes, const std::string& category);

    // Doi ten category cho moi Note dang dung ten cu. Tra ve so Note da doi.
    static int renameCategory(const NoteList& notes, const std::string& oldName,
                              const std::string& newName);

    // ===== Tag =====

    // Danh sach tag khong trung lap, sap xep A-Z.
    static std::vector<std::string> getAllTags(const NoteList& notes);

    // So Note gan tung tag.
    static std::map<std::string, int> countNotesByTag(const NoteList& notes);

    // Them tag vao mot Note (bo qua neu tag rong hoac da co). Tra ve true neu co them.
    static bool addTag(const NotePtr& note, const std::string& tag);

    // Xoa tag khoi mot Note. Tra ve true neu co xoa.
    static bool removeTag(const NotePtr& note, const std::string& tag);

    // Doi ten tag tren moi Note. Tra ve so Note da doi.
    static int renameTag(const NoteList& notes, const std::string& oldTag,
                         const std::string& newTag);

    // Xoa mot tag khoi moi Note. Tra ve so Note da xoa.
    static int removeTagFromAll(const NoteList& notes, const std::string& tag);

    // Kiem tra Note co gan tag do khong.
    static bool noteHasTag(const NotePtr& note, const std::string& tag);
};

#endif // CATEGORY_MANAGER_H
