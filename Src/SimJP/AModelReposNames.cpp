// AModelRepos: the short name of a model file.
#include "AModelRepos.h"

bool AModelRepos::GetBaseName(const Toshi::TCString& fileName, Toshi::TCString& baseName)
{
    int next = 0;
    if (fileName.Length() > 8)
    {
        int backslash;
        do
        {
            backslash = next;
            next = fileName.Find('\\', next + 1);
        } while (next >= 0);
        int start;
        do
        {
            start = backslash;
            backslash = fileName.Find('/', backslash + 1);
        } while (backslash >= 0);
        if (start < 0 || start >= fileName.Length() - 1)
        {
            start = 0;
        }
        start++;
        int end = fileName.Find('_', start);
        if (end < 0)
        {
            end = fileName.Length() - 1;
        }
        int length = end - start;
        if (length > 0)
        {
            if (length > 8)
            {
                length = 8;
            }
        }
        else
        {
            length = 8;
            start = 0;
        }
        baseName.Copy(fileName.GetString(0) + start, length);
    }
    else
    {
        baseName = static_cast<const char*>(fileName);
    }
    return true;
}
