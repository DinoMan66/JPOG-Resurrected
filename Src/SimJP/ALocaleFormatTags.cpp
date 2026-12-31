// ALocale::FormatTags: the values in a text of the game (it calls FormatValue out of line).
#include <ctype.h>
#include "AApplication.h"
#include "AGUICommands.h"
#include "ALocale.h"
#include "AInputHandler.h"
#include "AInputMap.h"
#include "ARootTask.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TPString.h"
#include "TLString.h"
#include "TMath.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// Replaces the tags of a text. The digit in a tag is the number of the value, from 1:
//   %1              the value
//   %{1:format}     the value in a format that FormatValue knows
//   %{1:one:many}   the first text when the value is 1, else the second one
//   %{command:name} the key of a command, in brackets
//   %%              a percent sign
Toshi::TLString __stdcall ALocale::FormatTags(const Toshi::TLString& text, int count, PPropertyValue* values)
{
    enum
    {
        MAX_PARTS = 4
    };

    const Toshi::TWString& format = *text;
    Toshi::TWString result;
    Toshi::TWString valueText;
    Toshi::TWString parts[MAX_PARTS];
    Toshi::TCString names[MAX_PARTS];           // the parts again, as 8-bit strings
    int start = 0;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    int pos;
    while ((pos = format.Find('%', start)) != -1)
    {
        if (pos > start)
        {
            result.Concat(format.GetString(0) + start, pos - start);
        }
        start = pos + 1;
        unsigned int tag = format[start];
        if (tag == '{')
        {
            // Part n lies between the separators n and n + 1
            int end = format.Find('}', start);
            int separators[MAX_PARTS + 1];
            int numParts = 0;
            separators[0] = start;
            do
            {
                int next = format.Find(':', separators[numParts] + 1);
                if (next == -1)
                {
                    separators[numParts + 1] = end;
                }
                else
                {
                    separators[numParts + 1] = Toshi::TMath::Min(next, end);
                }
                parts[numParts].Copy(format.GetString(0) + separators[numParts] + 1, separators[numParts + 1] - separators[numParts] - 1);
                names[numParts].Copy(format.GetString(0) + separators[numParts] + 1, separators[numParts + 1] - separators[numParts] - 1);
                numParts++;
            } while (separators[numParts] != end);

            if (names[0].Compare("command", -1) == 0)
            {
                AGUICommands::eSimJPCommandEnum command = AGUICommands::FindCommand(pool->Get(names[1]));
                result.Concat(L"(", -1);
                result.Concat(*g_oTheApp.GetRootTask()->GetInputSystem()->f667e20()->GetMappedName(command), -1);
                result.Concat(L")", -1);
            }
            else if (names[0].Length() == 1 && isdigit(names[0][0]))
            {
                unsigned int digit = names[0][0];
                if (numParts == 2)
                {
                    FormatValue(values[digit - '1'], names[1], valueText);
                    result.Concat(valueText, -1);
                }
                else if (numParts == 3)
                {
                    if (values[digit - '1'].GetInteger() == 1)
                    {
                        result.Concat(parts[1], -1);
                    }
                    else
                    {
                        result.Concat(parts[2], -1);
                    }
                }
            }
            start = end + 1;
        }
        else if (isdigit(tag))
        {
            FormatValue(values[tag - '1'], Toshi::TCString(), valueText);
            result.Concat(valueText, -1);
            start = pos + 2;
        }
        else if (tag == '%')
        {
            result.Concat(L"%", -1);
            start = pos + 2;
        }
        else
        {
            result.Concat(L"%", -1);
        }
    }
    if (start < format.Length())
    {
        result.Concat(format.GetString(0) + start, format.Length() - start);
    }
    return Toshi::TSystem::GetLocale()->GetTemporary(result);
}
