// TProfiler - hierarchical performance-counter profiler (kernel-internal declaration, partial).
#ifndef TKERNELPROFILER_H
#define TKERNELPROFILER_H

namespace Toshi {

class TFile;

struct COUNTER_STRUCT
{
    __int64 m_i64Value[3];
};

class __declspec(dllexport) TProfiler
{
public:
    TProfiler(char* name, char* parentName, int id);
    ~TProfiler();

    void Start();
    void Stop();
    bool IsRunning();
    static void __stdcall RestartPC();
    static TProfiler* __stdcall GetProfiler(int id);
    static TProfiler* __stdcall GetProfilerWithParentID(int id);
    static void __stdcall GetHardwareCounterValues(COUNTER_STRUCT& counter);
    static void __stdcall PrintHeader();
    static bool __stdcall Out(char* text, char* format);
    static void __stdcall RecursiveReport(int id);

    // names: exports
    static int m_sOutput;           // bit 0: write to the file
    static int m_sOutputFilter;     // the columns to leave out
    static int m_sCurrentID;
    static TFile* m_pFile;

protected:
    void Reset();
    void Report(int depth);

private:
    friend class TProfilerStarter;

    double ElapsedInMS();
    void AddCounterStructs(COUNTER_STRUCT& first, COUNTER_STRUCT& second);
    void Add(__int64& elapsed, __int64& other);

    /* 0x00 */ char m_szName[0x50];
    /* 0x50 */ int m_iID;
    /* 0x54 */ char m_unk54;
    /* 0x58 */ __int64 m_i64Elapsed;
    /* 0x60 */ __int64 m_unk60;
    /* 0x68 */ COUNTER_STRUCT m_oStart;
    /* 0x80 */ char m_unk80[8];
    /* 0x88 */ __int64 m_i64DeltaB;
    /* 0x90 */ __int64 m_i64DeltaC;
    /* 0x98 */ char m_unk98[8];
    /* 0xA0 */ __int64 m_i64DeltaB2;
    /* 0xA8 */ __int64 m_i64DeltaC2;
    /* 0xB0 */ __int64 m_unkB0;
    /* 0xB8 */ int m_unkB8;
    /* 0xBC */ int m_unkBC;
    /* 0xC0 */ __int64 m_i64CallCount;
    /* 0xC8 */ int m_unkC8;
    /* 0xCC */ TProfiler* m_pNext;
    /* 0xD0 */ int m_unkD0;
    /* 0xD4 */ TProfiler* m_pParent;
    /* 0xD8 */ char m_unkD8;
    /* 0xDC */ char* m_szParentName;
    /* 0xE0 */ int m_unkE0;

    static bool m_sProfilerStopped;
    static TProfiler* m_sChainHead;
    static __int64 m_sFrequency;
};

// Times one scope: the starters of nested scopes form a chain through m_pParent while they run.
class __declspec(dllexport) TProfilerStarter
{
public:
    TProfilerStarter(TProfiler* profiler);
    ~TProfilerStarter();

private:
    TProfilerStarter* RecursiveCallFrom();

    /* 0x00 */ TProfiler* m_pProfiler;
    /* 0x04 */ TProfilerStarter* m_pParent;
    /* 0x08 */ __int64 m_i64Start;
    /* 0x10 */ __int64 m_unk10;
    /* 0x18 */ __int64 m_unk18;
    /* 0x20 */ __int64 m_unk20;
    /* 0x28 */ __int64 m_unk28;
    /* 0x30 */ __int64 m_unk30;
    /* 0x38 */ __int64 m_unk38;

    static TProfilerStarter* m_sLastActive;
};

} // namespace Toshi
#endif
