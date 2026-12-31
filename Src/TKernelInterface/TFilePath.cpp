// Toshi::TFile - path helpers.
#define TOSHI_API __declspec(dllexport)
#include <string.h>
#include "TKernelFiles.h"

namespace Toshi {

// Puts a file name behind a directory.  The drive or file system name of either is kept once, a file name that starts with a
// slash replaces the directory
TCString __stdcall TFile::ConcatPath(const TCString& directory, const TCString& file)
{
    TCString result;
    int directoryStart = 0;
    int fileStart = 0;
    int colon = file.FindReverse(':', -1);
    if (colon >= 0) {
        fileStart = colon + 1;
        result.Concat(file, fileStart);
        directoryStart = directory.FindReverse(':', -1) + 1;
    } else {
        colon = directory.FindReverse(':', -1);
        if (colon >= 0) {
            directoryStart = colon + 1;
            result.Concat(directory, directoryStart);
        }
    }
    int directoryLength = directory.Length();
    int fileLength = file.Length();
    if (fileStart < fileLength) {
        const char* name = file.GetString(fileStart);
        if (*name == '/' || *name == '\\') {
            result.Concat(name, -1);
            return SimplifyPath(result);
        }
    }
    result.Concat(directory.GetString(directoryStart), -1);
    if (directoryStart < directoryLength && fileStart < fileLength) {
        const char* last = directory.GetString(directoryLength - 1);
        if (*last != '/' && *last != '\\') {
            result += "/";
        }
    }
    result.Concat(file.GetString(fileStart), -1);
    return SimplifyPath(result);
}

// Splits a path behind its last separator
void __stdcall TFile::SplitPath(const TCString& path, TCString& directory, TCString& file)
{
    for (int i = path.Length() - 1; i >= 0; i--) {
        const char* separator = path.GetString(i);
        if (*separator == ':' || *separator == '/' || *separator == '\\') {
            directory.Copy(path, i + 1);
            file.Copy(separator + 1, -1);
            return;
        }
    }
    directory = "";
    file = (const char*)path;
}

// Turns backslashes into slashes and takes "./" and "dir/../" out of a path. Steps up that go beyond its start are kept
TCString __stdcall TFile::SimplifyPath(const TCString& path)
{
    TCString source(path);
    TCString result;
    int length = source.Length();
    for (int i = 0; i < length; i++) {
        if (source[i] == '\\') {
            source[i] = '/';
        }
    }

    int start = 0;
    int colon = source.FindReverse(':', -1);
    if (colon >= 0) {
        start = colon + 1;
        result.Concat(source, start);
    }
    if (source[start] == '/') {
        start++;
        result += "/";
    }
    int prefixLength = result.Length();
    int rootLength = prefixLength;
    source += "/";
    int slash = source.Find('/', start);
    while (slash >= 0) {
        if (strncmp(source.GetString(start), "../", 3) == 0) {
            int resultLength = result.Length();
            if (rootLength == resultLength) {
                result += "../";
                rootLength += 3;
            } else if (resultLength >= 2) {
                int previous = result.FindReverse('/', resultLength - 2);
                if (previous >= rootLength) {
                    result.Truncate(previous + 1);
                } else {
                    result.Truncate(rootLength);
                }
            } else {
                result.Truncate(rootLength);
            }
        } else if (strncmp(source.GetString(start), "./", 2) != 0) {
            result.Concat(source.GetString(start), slash - start + 1);
        }
        start = slash + 1;
        slash = source.Find('/', start);
    }
    int resultLength = result.Length();
    if (resultLength > prefixLength) {
        result.Truncate(resultLength - 1);
    }
    return result;
}

} // namespace Toshi
