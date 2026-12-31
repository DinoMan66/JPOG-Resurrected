// TISOFileSystem (ISO9660 helper structs), TKernelInterface and TScheduler - kernel-internal declarations.
// Only the members touched by the accessors in TKernelSystem.cpp are named; everything else is padding.
// TKernelInterface and TScheduler are TObject-derived: their first dword is the vtable pointer (m_pVTable here,
// because the object machinery is not reconstructed yet).
#ifndef TKERNELSYSTEM_H
#define TKERNELSYSTEM_H
#include "TKernelObject.h"
#include "TKernelFiles.h"
#include "TKernelThreads.h"
#include "TNodeTree.h"
#include "TRef.h"
#include "TRefCounted.h"
#include "TKernelDLL.h"
#include "TNodeList.h"

struct HINSTANCE__;

namespace Toshi {

class TScheduler;
class TTask;
class TKernelInterface;

class __declspec(dllexport) TISOFileSystem : public TFileSystem
{
public:
    class __declspec(dllexport) ISO9660PVD
    {
    public:
        ISO9660PVD();
        unsigned int GetPathTableBytePos() const;
        unsigned int GetBytePos(unsigned int sector) const;
        unsigned int GetPathTableSize() const;
        const char* GetBibliographicFileID() const;
        const char* GetAbstractFileID() const;
        const char* GetCopyrightFileID() const;
        const char* GetVolumeSetID() const;
        const char* GetVolumeID() const;
        void ReadInFromISO(TFile* file);

        static TISOFileSystem* m_pFileSys;

    private:
        friend class TISOFileSystem;

        // The fields of the descriptor on the disc. Both-endian numbers are kept with both of their halves.
        char m_acStandardID[6];             // +0x00
        char m_acVolumeID[0x20];            // +0x06
        char m_acVolumeSetID[0x80];         // +0x26
        char m_acSystemID[0x20];            // +0xA6
        unsigned short m_auVolumeSetSize[2];        // +0xC6
        unsigned short m_auVolumeSequence[2];       // +0xCA
        unsigned short m_uSectorSize;       // +0xCE
        unsigned short m_uSectorSizeBE;     // +0xD0
        unsigned int m_uPathTableSize;      // +0xD4
        unsigned int m_uPathTableSizeBE;    // +0xD8
        unsigned short m_uPathTablePos;     // +0xDC
        unsigned short m_uPathTablePosHigh; // +0xDE
        unsigned int m_uOptionalPathTablePos;       // +0xE0
    };

    // Nothing of its contents is known: the binary only exports its implicit assignment.
    class __declspec(dllexport) ISO9660TimeStamp
    {
    };

    class __declspec(dllexport) ISO9660File
    {
    public:
        unsigned int GetLength() const;
        unsigned int GetLocation() const;
        const char* GetName() const { return m_acName; }
        void ReadFromBuffer(unsigned char* data, unsigned char length);
        static void __stdcall Swap(ISO9660File& a, ISO9660File& b);

    private:
        friend class TISOFileSystem;

        unsigned int m_uLocation;           // +0x00
        unsigned int m_uPad4;               // +0x04
        unsigned int m_uLength;             // +0x08
        unsigned int m_uPadC;               // +0x0C
        char m_acName[0x24];                // +0x10
    };

    class __declspec(dllexport) ISO9660Directory
    {
    public:
        ISO9660Directory();
        ~ISO9660Directory();
        const char* GetName() const;
        ISO9660Directory* GetSubDir(const TCString& name);
        void SetSubDirs(ISO9660Directory* subDirs, unsigned char count);
        ISO9660File* GetFile(const TCString& name);
        unsigned int ReadInFromPathTable(unsigned char* data, unsigned char& parent);
        void ReadFileList();
        void PrintDirs(bool recurse, bool readFiles, unsigned int indent);

        static TISOFileSystem* m_pFileSys;

    private:
        friend class TISOFileSystem;

        unsigned int m_uLocation;           // +0x00 first sector of the directory's extent
        ISO9660Directory* m_pSubDirs;       // +0x04
        unsigned char m_ucSubDirCount;      // +0x08
        ISO9660File* m_pFiles;              // +0x0C (tmalloc'd by ReadFileList)
        int m_iFileCount;                   // +0x10 (-1 until the file list has been read)
        char m_acName[0x24];                // +0x14
    };

    TISOFileSystem(const char* name, const TCString& path);
    virtual ~TISOFileSystem();
    virtual TFile* CreateFile(const TCString& path, unsigned int flags);
    virtual void DestroyFile(TFile* file);
    virtual TCString MakeInternalPath(const TCString& path) const;
    bool GetSubISOFile(TISOFile* file, const TCString& path);
    TFile* GetISOFile();
    unsigned int GetBytePos(unsigned int sector) const;
    const ISO9660PVD& GetPVD();

private:
    friend class TISOFile;

    ISO9660PVD m_oPVD;                      // +0x1C
    TFile* m_pISOFile;                      // +0x100
    ISO9660Directory* m_pDirectories;       // +0x104 (one entry per path table record)
    int m_iDirectoryCount;                  // +0x108
};

inline TISOFileSystem* TISOFile::GetFileSystem() const
{
    return (TISOFileSystem*)m_pFileSystem;
}

// A loaded interface DLL, kept in the kernel interface's list
class __declspec(dllexport) TKernelInterfaceDLL : public TDLL, public TNodeList<TKernelInterfaceDLL>::TNode
{
public:
    TKernelInterfaceDLL() {}
};

class __declspec(dllexport) TKernelInterface : public TObject, public TRefCounted
{
public:
    TKernelInterface(int argc, char** const argv, bool dumpInfo);
    virtual ~TKernelInterface();
    virtual TClass& GetClass() const;

    bool Update();
    bool Pause(bool pause);
    bool IsPaused() { return m_bPaused; }
    TScheduler* GetScheduler() const;
    HINSTANCE__* GetInstance();
    void SetInstance(HINSTANCE__* instance);
    float GetAverageFPS();
    float GetFPS();
    THPTimer* GetSystemTimer();
    TKernelInterfaceDLL* FindInterface(const TCString& name);
    TKernelInterfaceDLL* LoadInterface(const TCString& name);
    void UnloadInterface(TKernelInterfaceDLL& dll);
    void UnloadInterface(const TCString& name);
    void DumpInfo();

    static TClass m_sClass;

private:
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);

    THPTimer m_oSystemTimer;                // +0x08
    TRef<TScheduler> m_pScheduler;          // +0x30
    TNodeList<TKernelInterfaceDLL> m_oInterfaces;   // +0x34
    float m_fFPSTimer;                      // +0x44 (seconds since the average was last updated)
    float m_fAverageFPS;                    // +0x48
    bool m_bDumpInfo;                       // +0x4C name: function (the constructor)
    HINSTANCE__* m_hInstance;               // +0x50
    bool m_bPaused;                         // +0x54
};

class __declspec(dllexport) TScheduler : public TObject, public TRefCounted
{
public:
    TScheduler(TKernelInterface* kernelInterface);
    virtual ~TScheduler();
    virtual TClass& GetClass() const;

    void Update();
    TTask* CreateTask(const TClass& taskClass, TTask* parent);
    void DestroyTask(TTask& task);
    void DestroyAllTasks();
    void DestroyDyingTasks(TTask* task);
    void SetDebugSlowTime(bool slow);
    void UpdateKernelPaused();
    void Debug_PrintTaskTree() const;
    int GetFrameCount();
    float GetTotalTime();
    float GetCurrentTimeDelta();
    TKernelInterface* GetKernelInterface();
    TNodeTree<TTask>* GetTree();

    static TClass m_sClass;

private:
    void Debug_PrintTaskTree_Rescurse(const TTask* task, int depth) const;
    template <class T> friend class TRef;

    // the topmost tasks have the tree's root node as their parent; name: guess
    bool IsTask(TTask* node) { return node != 0 && node != m_oTree.GetRoot(); }

    void UpdateActiveTasks(TTask* task);
    void UpdateActiveTasksKernelPaused(TTask* task);
    void DestroyTaskRecurse(TTask* task);
    void DeleteTaskRecurse(TTask* task);
    void DeleteTaskAtomic(TTask* task);
    void DeleteTask(TTask* task);

    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

    TKernelInterface* m_pKernelInterface;   // +0x08
    TNodeTree<TTask> m_oTree;               // +0x0C
    float m_fTimeDelta;                     // +0x24
    float m_fTotalTime;                     // +0x28
    float m_fDebugSlowTime;                 // +0x2C (1.0, or 0.01 while the slow-time debug mode is on)
    int m_iFrameCount;                      // +0x30
};

} // namespace Toshi
#endif
