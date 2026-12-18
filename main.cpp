#include <iostream>
#include <memory>

#include "Analytics.h"
#include "TextNote.h"
#include "ChecklistNote.h"
#include "CodeNote.h"
#include "NoteManager.h"

using namespace std;

int main() {
    NoteManager manager;

    // Create TextNote
    auto text = make_shared<TextNote>(1, "My Text Note", "Study", "Learning C++ OOP");
    manager.addNote(text);

    // Create ChecklistNote
    auto checklist = make_shared<ChecklistNote>(2, "My Checklist", "Work");
    checklist->addItem("Finish project");
    checklist->addItem("Study C++");
    checklist->markItemCompleted(0);
    manager.addNote(checklist);

    // Create CodeNote
    auto code = make_shared<CodeNote>(3, "My Code Note", "Programming", "int main() {}", "C++");
    manager.addNote(code);
   
    // Test Read by ID
    auto foundNote = manager.getNoteByID(1);

    if (foundNote != nullptr) {
    cout << "Found note: " << foundNote->getTitle() << endl;
}   else {
    cout << "Note not found!" << endl;
}
    
    // Test Update Title
    manager.updateNoteTitle(1, "Updated Text Note");
   
    // Test Update Category
    manager.updateNoteCategory(1, "Personal");

    // Test Update Tags
    manager.updateNoteTags(1, {"C++", "OOP", "Study"});
   
    // Test Delete
    manager.deleteNote(3);
    
    // Display all notes 
    manager.displayAllNotes();


    // Display note count
    cout << "Total notes: " << manager.getNoteCount() << endl;

    cout << '\n';
    note_analytics::print(note_analytics::collect(manager), cout);

    return 0;
}
