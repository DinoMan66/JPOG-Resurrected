// Z:\Toshi\Source\TKernel\TBitArray.cpp - bit set stored as 32-bit words.
#define TOSHI_API __declspec(dllexport)
#include "TKernelMisc.h"
#include "TMemory.h"

namespace Toshi {

TBitArray::TBitArray(int size, int initialValue)
{
    Create(size, initialValue);
}

TBitArray::TBitArray()
{
    m_pBuffer = 0;
    m_iSize = 0;
    m_uFill = 0;
}

TBitArray::~TBitArray()
{
    Destroy();
}

void TBitArray::Reset()
{
    int wordCount = (m_iSize + 31) >> 5;
    for (int i = 0; i < wordCount; i++) {
        m_pBuffer[i] = m_uFill;
    }
}

// The index of the first bit that is set, or -1 when none is
int TBitArray::FindFirstSetBit()
{
    int wordCount = (m_iSize + 31) >> 5;
    for (int i = 0; i < wordCount; i++) {
        unsigned int word = m_pBuffer[i];
        if (word != 0) {
            for (int bit = 0; bit < 32; bit++) {
                if (word & (1 << bit)) {
                    return i * 32 + bit;
                }
            }
        }
    }
    return -1;
}

// The index of the first bit that is clear, or -1 when none is
int TBitArray::FindFirstClearBit()
{
    int wordCount = (m_iSize + 31) >> 5;
    for (int i = 0; i < wordCount; i++) {
        unsigned int word = m_pBuffer[i];
        if (word != 0xFFFFFFFF) {
            for (int bit = 0; bit < 32; bit++) {
                if (!(word & (1 << bit))) {
                    return i * 32 + bit;
                }
            }
        }
    }
    return -1;
}

void TBitArray::SetBit(int index, int value)
{
    unsigned int* buffer = m_pBuffer;
    int word = index >> 5;
    if (value == 0) {
        buffer[word] &= ~(1 << (index & 31));
    } else {
        buffer[word] |= 1 << (index & 31);
    }
}

void TBitArray::Destroy()
{
    tfree(m_pBuffer);
    m_pBuffer = 0;
}

void TBitArray::ToggleBit(int index)
{
    m_pBuffer[index >> 5] ^= 1 << index;
}

void TBitArray::ClearBit(int index)
{
    m_pBuffer[index >> 5] &= ~(1 << index);
}

void TBitArray::SetBit(int index)
{
    m_pBuffer[index >> 5] |= 1 << index;
}

int TBitArray::GetBit(int index)
{
    return (m_pBuffer[index >> 5] >> index) & 1;
}

} // namespace Toshi
