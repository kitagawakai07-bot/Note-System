#include "SearchEngine.h"

#include <iostream>

#include "TextUtils.h"

using TextUtils::contains;
using TextUtils::trim;

// ===================== Tu khoa =====================

SearchEngine::NoteList SearchEngine::searchByKeyword(const NoteList& notes,
                                                     const std::string& keyword,
                                                     bool caseSensitive) {
    NoteList result;
    std::string key = trim(keyword);
    if (key.empty()) return result;

    for (const auto& note : notes) {
        if (!note) continue;

        bool found = contains(note->getTitle(), key, caseSensitive) ||
                     contains(note->getContent(), key, caseSensitive) ||
                     contains(note->getCategory(), key, caseSensitive);

        if (!found) {
            for (const auto& tag : note->getTags()) {
                if (contains(tag, key, caseSensitive)) {
                    found = true;
                    break;
                }
            }
        }
        if (found) result.push_back(note);
    }
    return result;
}

SearchEngine::NoteList SearchEngine::searchByTitle(const NoteList& notes,
                                                   const std::string& keyword,
                                                   bool caseSensitive) {
    NoteList result;
    std::string key = trim(keyword);
    if (key.empty()) return result;

    for (const auto& note : notes) {
        if (note && contains(note->getTitle(), key, caseSensitive)) {
            result.push_back(note);
        }
    }
    return result;
}

SearchEngine::NoteList SearchEngine::searchByContent(const NoteList& notes,
                                                     const std::string& keyword,
                                                     bool caseSensitive) {
    NoteList result;
    std::string key = trim(keyword);
    if (key.empty()) return result;

    for (const auto& note : notes) {
        if (note && contains(note->getContent(), key, caseSensitive)) {
            result.push_back(note);
        }
    }
    return result;
}

// ===================== Tag =====================

bool SearchEngine::tagMatches(const std::string& noteTag, const std::string& tag,
                              bool caseSensitive) {
    std::string a = trim(noteTag);
    std::string b = trim(tag);
    return caseSensitive ? (a == b) : TextUtils::equalsIgnoreCase(a, b);
}

bool SearchEngine::noteHasTag(const NotePtr& note, const std::string& tag,
                              bool caseSensitive) {
    if (!note) return false;
    for (const auto& t : note->getTags()) {
        if (tagMatches(t, tag, caseSensitive)) return true;
    }
    return false;
}

SearchEngine::NoteList SearchEngine::searchByTag(const NoteList& notes, const std::string& tag,
                                                 bool caseSensitive) {
    NoteList result;
    if (trim(tag).empty()) return result;

    for (const auto& note : notes) {
        if (noteHasTag(note, tag, caseSensitive)) result.push_back(note);
    }
    return result;
}

SearchEngine::NoteList SearchEngine::searchByTags(const NoteList& notes,
                                                  const std::vector<std::string>& tags,
                                                  bool matchAll, bool caseSensitive) {
    NoteList result;

    // Bo cac tag rong trong danh sach can tim
    std::vector<std::string> wanted;
    for (const auto& t : tags) {
        if (!trim(t).empty()) wanted.push_back(t);
    }
    if (wanted.empty()) return result;

    for (const auto& note : notes) {
        if (!note) continue;

        int matched = 0;
        for (const auto& t : wanted) {
            if (noteHasTag(note, t, caseSensitive)) matched++;
        }

        bool ok = matchAll ? (matched == static_cast<int>(wanted.size())) : (matched > 0);
        if (ok) result.push_back(note);
    }
    return result;
}

// ===================== Hien thi =====================

void SearchEngine::displayResults(const NoteList& results, const std::string& query) {
    if (!query.empty()) {
        std::cout << "Ket qua tim kiem cho \"" << query << "\": ";
    }
    std::cout << results.size() << " ghi chu\n";

    if (results.empty()) {
        std::cout << "Khong tim thay ghi chu nao.\n";
        return;
    }
    for (const auto& note : results) {
        if (note) {
            note->display();
            std::cout << "--------------------------------\n";
        }
    }
}
