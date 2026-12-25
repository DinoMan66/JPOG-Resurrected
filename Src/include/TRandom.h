// Toshi::TRandom - import declaration for modules other than TKernelInterface.dll (the class itself
// is in Src\TKernelInterface\TKernelMisc.h). Signatures from TKernelInterface.dll's export table;
// the layout matches TKernelMisc.h: 0x94 bytes (ISAAC state), copied member-wise by the compiler.
// Not for SimJP.exe files that include ARootTask.h, which has its own one-member stub of this class.
#ifndef TRANDOM_H
#define TRANDOM_H
#include "TMemory.h"

namespace Toshi {

class TRandom
{
public:
    TOSHI_API TRandom();
    TOSHI_API ~TRandom();
    TOSHI_API int GetInt();
    TOSHI_API int GetInt(int range);
    TOSHI_API int GetInt(int minimum, int maximum);
    TOSHI_API float GetFloat();
    TOSHI_API float GetFloat2();
    TOSHI_API float GetFloatMinMax(float minimum, float maximum);
    TOSHI_API float GetFloatMinRange(float minimum, float range);
    TOSHI_API unsigned int GetSeed();
    TOSHI_API void SetSeed(unsigned int seed);

private:
    /* 0x00 */ unsigned int m_uSeed;
    /* 0x04 */ int m_iCount;
    /* 0x08 */ unsigned int m_aResult[16];
    /* 0x48 */ unsigned int m_aMemory[16];
    /* 0x88 */ unsigned int m_uAccumulator;
    /* 0x8C */ unsigned int m_uLastResult;
    /* 0x90 */ unsigned int m_uCounter;
};

} // namespace Toshi
#endif
