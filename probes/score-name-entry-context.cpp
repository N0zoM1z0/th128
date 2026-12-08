// The result and replay-save screens call the entry setup with the state in a register.
#include "../src/ScoreNameEntry.hpp"
extern "C" void __stdcall ScoreNameEntryProbe(th128::ScoreNameEntry *a, th128::ScoreNameEntry *b, int delta)
{
    a->charCursor.Move(delta);
    a->BeginEntry();
    b->BeginEntry();
}
