#include <stdio.h>
#include <string.h>
#include "HPrivateProfile.h"

int __stdcall HGetPrivateProfileString(const char* section, const char* key, const char* defaultValue,
                                       char* value, unsigned int size, const char* fileName)
{
    if (!f483ea0(fileName))
    {
        return 0;
    }
    char* file = g_84b380;
    strcpy(value, defaultValue);
    char header[516];
    sprintf(header, "[%s]", section);
    char* sectionStart = strstr(file, header);
    if (sectionStart)
    {
        char* nextSection = strstr(sectionStart + 2, "[");
        char* keyStart = strstr(sectionStart, key);
        if (keyStart)
        {
            if (nextSection && keyStart > nextSection)
            {
                return 0;
            }
            char before = keyStart[-1];
            if (before == ' ' || before == '\n' || before == '\r')
            {
                char* equals = strstr(keyStart, "=");
                if (equals)
                {
                    char* text = equals + 1;
                    int length = strchr(text, '\r') - text;
                    if (length < 0 || length >= static_cast<int>(size - 1))
                    {
                        length = strchr(text, 0) - text;
                    }
                    strncpy(value, text, length);
                    value[length] = 0;
                    return length;
                }
            }
        }
    }
    return 0;
}
