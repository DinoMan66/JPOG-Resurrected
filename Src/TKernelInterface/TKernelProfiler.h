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
    enum TProfiler_Sorting                  // names of the values: guess (operator>)
    {
        SORT_NONE,
        SORT_ELAPSED,
        SORT_OWN_TIME,
        SORT_AVERAGE,
        SORT_CALLS
    };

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
    static void __stdcall PrintSummary();
    static bool __stdcall Out(char* text, char* format);
    static void __stdcall RecursiveReport(int id);

    // names: exports
    static int m_sOutput;           // bit 0: write to the file
    static int m_sOutputFilter;     // the columns to leave out
    static int m_sCurrentID;
    static TProfiler_Sorting m_sSortBy;
    static TFile* m_pFile;

protected:
    void Reset();
    void Report(int depth);

private:
    friend class TProfilerStarter;

    bool operator>(TProfiler& other);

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
    /* 0xB0 */ __int64 m_i64Longest;
    /* 0xB8 */ __int64 m_i64Shortest;          // names of the two: function (Report prints them as MIN and MAX)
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
    static __int64 m_sProgramTime;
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
    /* 0x08 */ COUNTER_STRUCT m_oStart;
    /* 0x20 */ __int64 m_i64Nested;                 // names: function (the destructor): what the nested scopes took
    /* 0x28 */ COUNTER_STRUCT m_oNested;

    friend class TProfiler;

    static TProfilerStarter* m_sLastActive;
};

} // namespace Toshi
#endif
