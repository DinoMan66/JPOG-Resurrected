// BreakWhitespacedString: cuts the next word off a text.
#include "BreakWhitespacedString.h"

// Ends the first word of the text with a zero and sets next to the text behind it. Returns whether there was a word.
bool __stdcall BreakWhitespacedString(char* const text, char*& next)
{
    if (!text || !*text)
    {
        return false;
    }
    bool found = false;
    int i = 0;
    while (text[i])
    {
        if (text[i] == ' ' || text[i] == '\r' || text[i] == '\n')
        {
            if (found)
            {
                text[i] = 0;
                next = &text[i + 1];
                return true;
            }
        }
        else
        {
            found = true;
        }
        i++;
    }
    next = &text[i];
    return found;
}