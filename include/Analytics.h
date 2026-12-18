#ifndef NOTE_ANALYTICS_H
#define NOTE_ANALYTICS_H

#include <cstddef>
#include <iosfwd>
#include <map>
#include <string>
#include <vector>

class NoteManager;

namespace note_analytics {

using Counts = std::map<std::string, std::size_t>;

struct NoteWordCount {
    int noteId;
    std::size_t words;
};

struct Report {
    std::size_t totalWords = 0;
    std::vector<NoteWordCount> wordsPerNote;
    Counts byType;
    std::vector<std::size_t> unnamedTypeCounts;
    Counts byCategory;
    Counts byCreationDay;

    std::size_t noteCount() const {
        return wordsPerNote.size();
    }
};

Report collect(const NoteManager& manager);
void print(const Report& report, std::ostream& output);

} // namespace note_analytics

#endif
