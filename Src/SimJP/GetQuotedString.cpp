// GetQuotedString and ConvertWhitespacedStringToVector3: text parsers.
#include "GetQuotedString.h"
#include "BreakWhitespacedString.h"
#include "TVector.h"
#include <stdlib.h>

// Copies the text between the first two quotation marks
bool __stdcall GetQuotedString(const char* const text, char* result)
{
    int start = -1;
    for (int i = 0; text[i] != 0; i++)
    {
        if (text[i] == '"')
        {
            if (start == -1)
            {
                start = i;
            }
            else
            {
                int j = start + 1;
                int length = 0;
                for (; j < i; j++)
                {
                    result[length++] = text[j];
                }
                result[length] = 0;
                return true;
            }
        }
    }
    return false;
}

// Three numbers with white space between them
bool __stdcall ConvertWhitespacedStringToVector3(char* text, Toshi::TVector3& vector)
{
    float values[3];
    for (int i = 0; i < 3; i++)
    {
        char* next;
        if (!BreakWhitespacedString(text, next))
        {
            return false;
        }
        values[i] = (float)atof(text);
        text = next;
    }
    vector.Set(values);
    return true;
}
