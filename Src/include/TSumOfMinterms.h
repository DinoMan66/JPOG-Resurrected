// Toshi::TSumOfMinterms - import declarations (the classes live in TKernelInterface.dll; see TKernelLogic.h there).
// A boolean function of a bit mask, as a sum (OR) of product terms. An empty sum is true.
#ifndef TSUMOFMINTERMS_H
#define TSUMOFMINTERMS_H
#include "TMemory.h"
#include "TArray.h"
#include "TPString.h"

namespace Toshi {

// True for an input when the masked input equals the stored value
class TMinterm
{
public:
    TMinterm()
    {
        m_uMask = 0;
        m_uValue = 0;
    }
    bool GetTruth(unsigned int input) { return (m_uMask & input) == m_uValue; }
    bool operator!=(const TMinterm& other) const { return m_uMask != other.m_uMask || m_uValue != other.m_uValue; }

    TOSHI_API static const char* ms_aEnglishOpNames[];

private:
    /* 0x00 */ unsigned int m_uMask;
    /* 0x04 */ unsigned int m_uValue;
};

class TSumOfMinterms
{
public:
    TSumOfMinterms() : m_aTerms(4, 1) {}
    TSumOfMinterms(const TSumOfMinterms& other) : m_aTerms(other.m_aTerms) {}
    bool GetTruth(unsigned int input)
    {
        int count = m_aTerms.Count();
        if (count == 0) {
            return true;
        }
        for (int i = 0; i < count; i++) {
            if (m_aTerms[i].GetTruth(input) == true) {
                return true;
            }
        }
        return false;
    }
    // name: guess (TGUIInterface::DeleteTopLevelInstance)
    bool operator==(const TSumOfMinterms& other) const
    {
        if (m_aTerms.Count() != other.m_aTerms.Count()) {
            return false;
        }
        for (int i = 0; i < m_aTerms.Count(); i++) {
            if (m_aTerms[i] != other.m_aTerms[i]) {
                return false;
            }
        }
        return true;
    }
    bool IsEmpty() const { return m_aTerms.Count() == 0; }     // name: guess (TGUIDialogBlock::Save)
    TOSHI_API TPCString MakeFunctionString(const char** const operatorNames, const TArray<TPCString>& inputNames) const;

private:
    /* 0x00 */ TArray<TMinterm> m_aTerms;
};

} // namespace Toshi
#endif
