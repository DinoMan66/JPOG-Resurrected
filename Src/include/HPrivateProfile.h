#ifndef HPRIVATEPROFILE_H
#define HPRIVATEPROFILE_H

// name: HUnloadFile, HGetPrivateProfileString
// A small reader for .ini files: the whole file is kept in memory and searched with strstr.

extern char* g_84b380;       // the loaded file, 0-terminated
extern char g_84b300[0x80];  // the name of the loaded file

void __stdcall HUnloadFile();
bool __stdcall f483ea0(const char* fileName);
int __stdcall HGetPrivateProfileString(const char* section, const char* key, const char* defaultValue,
                                       char* value, unsigned int size, const char* fileName);

#endif
