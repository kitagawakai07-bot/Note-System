#include "Analytics.h"

#include "ChecklistNote.h"
#include "CodeNote.h"
#include "EncryptedNote.h"
#include "NoteManager.h"
#include "TextNote.h"

#include <ostream>
#include <typeindex>

namespace {

// Accept a calendar date, with an optional ISO or space-separated time suffix.
std::string creationDay(const std::string& createdAt) {
    const std::string date = createdAt.substr(0, 10);
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return {};
    }
    if (createdAt.size() > 10 && createdAt[10] != 'T' && createdAt[10] != ' ') {
        return {};
    }

    const auto number = [&date](std::size_t offset, std::size_t length) -> int {
        int value = 0;
        for (std::size_t index = offset; index < offset + length; ++index) {
            const char digit = date[index];
            if (digit < '0' || digit > '9') {
                return -1;
            }
            value = value * 10 + (digit - '0');
        }
        return value;
    };
    const int year = number(0, 4);
    const int month = number(5, 2);
    const int day = number(8, 2);
    if (year < 1 || month < 1 || month > 12 || day < 1) {
        return {};
    }

    const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leapYear = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    const int maxDay = daysInMonth[month - 1] + (month == 2 && leapYear ? 1 : 0);
    return day <= maxDay ? date : std::string{};
}

} // namespace

namespace note_analytics {

Report collect(const NoteManager& manager) {
    static const std::map<std::type_index, std::string> typeLabels{
        {typeid(TextNote), "TextNote"},
        {typeid(ChecklistNote), "ChecklistNote"},
        {typeid(CodeNote), "CodeNote"},
        {typeid(EncryptedNote), "EncryptedNote"},
    };

    Report report;
    std::map<std::type_index, std::size_t> unnamedTypeIndexes;

    for (const auto& pointer : manager.getAllNotes()) {
        if (!pointer) {
            continue;
        }

        const abstractNote& note = *pointer;
        const int count = note.getWordCount();
        const auto words = static_cast<std::size_t>(count > 0 ? count : 0);
        report.totalWords += words;
        report.wordsPerNote.push_back({note.getID(), words});
        ++report.byCategory[note.getCategory()];
        ++report.byCreationDay[creationDay(note.getCreatedAt())];

        const std::type_index noteType(typeid(note));
        const auto label = typeLabels.find(noteType);
        if (label != typeLabels.end()) {
            ++report.byType[label->second];
        } else {
            const auto result =
                unnamedTypeIndexes.emplace(noteType, report.unnamedTypeCounts.size());
            if (result.second) {
                report.unnamedTypeCounts.push_back(0);
            }
            ++report.unnamedTypeCounts[result.first->second];
        }
    }

    return report;
}

void print(const Report& report, std::ostream& output) {
    output << "=== NOTE STATISTICS ===\n"
           << "Total notes: " << report.noteCount() << '\n'
           << "Total words: " << report.totalWords << '\n';

    if (report.noteCount() == 0) {
        output << "No notes to report.\n";
        return;
    }

    output << "\nWords per note\n";
    for (const auto& entry : report.wordsPerNote) {
        output << "  Note #" << entry.noteId << ": " << entry.words << '\n';
    }

    output << "\nNotes by type\n";
    for (const auto& entry : report.byType) {
        output << "  " << entry.first << ": " << entry.second << '\n';
    }
    for (std::size_t index = 0; index < report.unnamedTypeCounts.size(); ++index) {
        output << "  Unnamed type " << index + 1 << ": " << report.unnamedTypeCounts[index] << '\n';
    }

    output << "\nNotes by category\n";
    for (const auto& entry : report.byCategory) {
        const auto& category = entry.first;
        output << "  " << (category.empty() ? "(Uncategorized)" : category)
               << ": " << entry.second << '\n';
    }

    output << "\nNotes by creation day\n";
    for (const auto& entry : report.byCreationDay) {
        if (!entry.first.empty()) {
            output << "  " << entry.first << ": " << entry.second << '\n';
        }
    }
    const auto unknownDate = report.byCreationDay.find("");
    if (unknownDate != report.byCreationDay.end()) {
        output << "  (Unknown date): " << unknownDate->second << '\n';
    }
}

} // namespace note_analytics
