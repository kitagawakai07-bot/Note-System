#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include <memory>
#include <string>
#include <vector>

#include "abstractNote.h"

// SearchEngine: tim kiem Note theo tu khoa va theo tag.
// Mac dinh KHONG phan biet hoa thuong (caseSensitive = false).
class SearchEngine {
public:
    using NotePtr  = std::shared_ptr<abstractNote>;
    using NoteList = std::vector<NotePtr>;

    // Tim theo tu khoa trong title, content, category va tags.
    static NoteList searchByKeyword(const NoteList& notes, const std::string& keyword,
                                    bool caseSensitive = false);

    // Tim theo tu khoa chi trong title.
    static NoteList searchByTitle(const NoteList& notes, const std::string& keyword,
                                  bool caseSensitive = false);

    // Tim theo tu khoa chi trong noi dung (getContent()).
    static NoteList searchByContent(const NoteList& notes, const std::string& keyword,
                                    bool caseSensitive = false);

    // Tim cac Note co gan dung tag nay (so khop ca chu, khong phai mot phan).
    static NoteList searchByTag(const NoteList& notes, const std::string& tag,
                                bool caseSensitive = false);

    // Tim theo nhieu tag.
    // matchAll = true : Note phai co DU tat ca cac tag
    // matchAll = false: Note chi can co IT NHAT mot tag
    static NoteList searchByTags(const NoteList& notes, const std::vector<std::string>& tags,
                                 bool matchAll = true, bool caseSensitive = false);

    // In ket qua tim kiem ra man hinh.
    static void displayResults(const NoteList& results, const std::string& query = "");

private:
    static bool tagMatches(const std::string& noteTag, const std::string& tag,
                           bool caseSensitive);
    static bool noteHasTag(const NotePtr& note, const std::string& tag, bool caseSensitive);
};

#endif // SEARCH_ENGINE_H
