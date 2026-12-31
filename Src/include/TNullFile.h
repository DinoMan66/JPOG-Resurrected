// Toshi::TNullFile / TNullFileSystem - import declarations (the classes live in TKernelInterface.dll):
// a file system that accepts everything and stores nothing. The save code measures a save game with it.
#ifndef TNULLFILE_H
#define TNULLFILE_H
#include "TFile.h"

namespace Toshi {

class TFileSystem
{
public:
    // virtual functions in the kernel's vtable order
    virtual ~TFileSystem();
    virtual TFile* CreateFile(const TCString& path, unsigned int flags) = 0;
    virtual void DestroyFile(TFile* file) = 0;
    virtual bool RemoveFile(const TCString& path) = 0;
    virtual TCString MakeInternalPath(const TCString& path) const = 0;
    virtual bool GetFirstFile(const TCString& pattern, TCString& result, unsigned int flags) = 0;
    virtual bool GetNextFile(TCString& result, unsigned int flags) = 0;
    virtual void SetPrefix(const TCString& prefix) = 0;
    virtual bool MakeDirectory(const TCString& path) = 0;   // only the native file system has it (slot 0x20)

    __declspec(dllimport) const TCString& GetPrefix() const { return m_oPrefix; }

private:
    unsigned char m_unk04[0x10];
    /* 0x14 */ TCString m_oPrefix;
};

class TOSHI_API TNullFileSystem : public TFileSystem
{
public:
    static TNullFileSystem* __stdcall GetNullFileSystem() { return s_pFileSystem; }

private:
    static TNullFileSystem* s_pFileSystem;
};

class TNullFile : public TFile
{
public:
    int GetBytesWritten() { return m_iBytesWritten; }

private:
    /* 0x04 */ unsigned char m_unk04[0x8];
    /* 0x0C */ int m_iBytesWritten;
};

} // namespace Toshi

#endif
