// Toshi::TKernelInterface / THPTimer - stubs (the real classes live in TKernelInterface.dll).
// Only what TApplication.dll uses. Decorated import names:
//   ??0TKernelInterface@Toshi@@QAE@HQAPAD_N@Z   TKernelInterface(int argc, char** const argv, bool verbose)
//   ?Update@TKernelInterface@Toshi@@QAE_NXZ     bool Update()
//   ?GetSystemTimer@TKernelInterface@Toshi@@QAEPAVTHPTimer@2@XZ   THPTimer* GetSystemTimer()
//   ?GetDelta@THPTimer@Toshi@@QAEMXZ            float GetDelta()
// Layout facts (from TApplication's smart-pointer code):
//   +0x00 vtable, +0x04 reference count, total size 0x58 (tmalloc(0x58,...))
//   vtable slot 1 is called with no arguments when the count reaches zero.
#ifndef TKERNELINTERFACE_H
#define TKERNELINTERFACE_H
#include "TMemory.h"

namespace Toshi {

class TScheduler;
class TCString;
class TKernelInterfaceDLL;

class TOSHI_API THPTimer
{
public:
    THPTimer();
    ~THPTimer();
    float GetDelta();
    float GetCurrent();
    void Update();
    void Reset();

private:
    /* 0x00 */ int m_unk00[10];
};

class TRefCounted
{
public:
    virtual void Slot0();           // vtable slot 0 (purpose unknown)
    virtual void Delete();          // vtable slot 1 - called when m_iRefCount hits 0
    int m_iRefCount;                 // +0x04
};

class TKernelInterface : public TRefCounted
{
public:
    TOSHI_API TKernelInterface(int argc, char** const argv, bool verbose);
    TOSHI_API bool Update();
    TOSHI_API bool Pause(bool pause);
    bool IsPaused() { return m_bPaused; }
    TOSHI_API THPTimer* GetSystemTimer();
    TOSHI_API TScheduler* GetScheduler() const;
    TOSHI_API TKernelInterfaceDLL* LoadInterface(const TCString& name);

private:
    unsigned char m_unk08[0x4C];    // unknown members
    /* 0x54 */ bool m_bPaused;      // name: string-named accessors Pause / IsPaused
};

} // namespace Toshi
#endif
