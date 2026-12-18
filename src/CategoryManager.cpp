#include "CategoryManager.h"

#include <algorithm>

#include "TextUtils.h"

using TextUtils::equalsIgnoreCase;
using TextUtils::toLower;
using TextUtils::trim;

// ===================== Category =====================

std::vector<std::string> CategoryManager::getAllCategories(const NoteList& notes) {
    // key: ten viet thuong (de khong trung), value: ten goc gap lan dau
    std::map<std::string, std::string> unique;
    for (const auto& note : notes) {
        if (!note) continue;
        std::string cat = trim(note->getCategory());
        if (cat.empty()) continue;
        unique.emplace(toLower(cat), cat);
    }
    std::vector<std::string> result;
    for (const auto& item : unique) {
        result.push_back(item.second);
    }
    return result;
}

CategoryManager::NoteList CategoryManager::getNotesByCategory(const NoteList& notes,
                                                              const std::string& category) {
    NoteList result;
    std::string target = trim(category);
    for (const auto& note : notes) {
        if (note && equalsIgnoreCase(trim(note->getCategory()), target)) {
            result.push_back(note);
        }
    }
    return result;
}

std::map<std::string, int> CategoryManager::countNotesByCategory(const NoteList& notes) {
    std::map<std::string, std::string> displayName;  // ten thuong -> ten goc
    std::map<std::string, int> countByKey;           // ten thuong -> so luong
    for (const auto& note : notes) {
        if (!note) continue;
        std::string cat = trim(note->getCategory());
        if (cat.empty()) cat = "(Chua phan loai)";
        std::string key = toLower(cat);
        displayName.emplace(key, cat);
        countByKey[key]++;
    }
    std::map<std::string, int> result;
    for (const auto& item : countByKey) {
        result[displayName[item.first]] = item.second;
    }
    return result;
}

bool CategoryManager::hasCategory(const NoteList& notes, const std::string& category) {
    return !getNotesByCategory(notes, category).empty();
}

int CategoryManager::renameCategory(const NoteList& notes, const std::string& oldName,
                                    const std::string& newName) {
    std::string newTrimmed = trim(newName);
    if (newTrimmed.empty()) return 0;

    int changed = 0;
    for (const auto& note : getNotesByCategory(notes, oldName)) {
        note->setCategory(newTrimmed);
        changed++;
    }
    return changed;
}

// ===================== Tag =====================

std::vector<std::string> CategoryManager::getAllTags(const NoteList& notes) {
    std::map<std::string, std::string> unique;
    for (const auto& note : notes) {
        if (!note) continue;
        for (const auto& tag : note->getTags()) {
            std::string t = trim(tag);
            if (!t.empty()) unique.emplace(toLower(t), t);
        }
    }
    std::vector<std::string> result;
    for (const auto& item : unique) {
        result.push_back(item.second);
    }
    return result;
}

std::map<std::string, int> CategoryManager::countNotesByTag(const NoteList& notes) {
    std::map<std::string, std::string> displayName;
    std::map<std::string, int> countByKey;
    for (const auto& note : notes) {
        if (!note) continue;
        // Moi Note chi dem 1 lan cho moi tag, ke ca khi tag bi lap trong Note
        std::vector<std::string> seen;
        for (const auto& tag : note->getTags()) {
            std::string t = trim(tag);
            if (t.empty()) continue;
            std::string key = toLower(t);
            if (std::find(seen.begin(), seen.end(), key) != seen.end()) continue;
            seen.push_back(key);
            displayName.emplace(key, t);
            countByKey[key]++;
        }
    }
    std::map<std::string, int> result;
    for (const auto& item : countByKey) {
        result[displayName[item.first]] = item.second;
    }
    return result;
}

bool CategoryManager::noteHasTag(const NotePtr& note, const std::string& tag) {
    if (!note) return false;
    std::string target = trim(tag);
    for (const auto& t : note->getTags()) {
        if (equalsIgnoreCase(trim(t), target)) return true;
    }
    return false;
}

bool CategoryManager::addTag(const NotePtr& note, const std::string& tag) {
    std::string t = trim(tag);
    if (!note || t.empty() || noteHasTag(note, t)) return false;

    std::vector<std::string> tags = note->getTags();
    tags.push_back(t);
    note->setTags(tags);
    return true;
}

bool CategoryManager::removeTag(const NotePtr& note, const std::string& tag) {
    if (!note) return false;
    std::string target = trim(tag);

    std::vector<std::string> tags = note->getTags();
    auto newEnd = std::remove_if(tags.begin(), tags.end(), [&](const std::string& t) {
        return equalsIgnoreCase(trim(t), target);
    });
    if (newEnd == tags.end()) return false;

    tags.erase(newEnd, tags.end());
    note->setTags(tags);
    return true;
}

int CategoryManager::renameTag(const NoteList& notes, const std::string& oldTag,
                               const std::string& newTag) {
    std::string newTrimmed = trim(newTag);
    if (newTrimmed.empty()) return 0;

    int changed = 0;
    for (const auto& note : notes) {
        if (!noteHasTag(note, oldTag)) continue;
        removeTag(note, oldTag);
        addTag(note, newTrimmed);  // addTag tu bo qua neu Note da co tag moi
        changed++;
    }
    return changed;
}

int CategoryManager::removeTagFromAll(const NoteList& notes, const std::string& tag) {
    int changed = 0;
    for (const auto& note : notes) {
        if (removeTag(note, tag)) changed++;
    }
    return changed;
}
