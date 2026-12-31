// Z:\Toshi\Source\TKernel\TMinterm.cpp - TSumOfMinterms (sum of products over a bit mask of inputs).
// Not written: the TCString overload of MakeFunctionString and ParseFunctionString.
#define TOSHI_API __declspec(dllexport)
#include "TNewDelete.h"
#include "TKernelMisc.h"
#include "TKernelLogic.h"

namespace Toshi {

TSumOfMinterms::TSumOfMinterms()
    : m_aTerms(4, 1)
{
}

TSumOfMinterms::TSumOfMinterms(int capacity)
    : m_aTerms(4, capacity)
{
}

TSumOfMinterms::TSumOfMinterms(const TMinterm& term)
    : m_aTerms(4, 1)
{
    m_aTerms.AddEmpty() = term;
}

TSumOfMinterms::TSumOfMinterms(const TSumOfMinterms& other)
    : m_aTerms(other.m_aTerms)
{
}

TSumOfMinterms::~TSumOfMinterms()
{
}

TSumOfMinterms& TSumOfMinterms::operator=(const TSumOfMinterms& other)
{
    m_aTerms = other.m_aTerms;
    return *this;
}

TSumOfMinterms& TSumOfMinterms::operator+(const TMinterm& term)
{
    m_aTerms.AddEmpty() = term;
    return *this;
}

bool TSumOfMinterms::GetTruth(unsigned int input)
{
    if (m_aTerms.Count() == 0) {
        return true;
    }
    for (int i = 0; i < m_aTerms.Count(); i++) {
        if (m_aTerms[i].GetTruth(input) == true) {
            return true;
        }
    }
    return false;
}

TPCString TSumOfMinterms::MakeFunctionString(const char** const symbols, const TArray<TPCString>& variableNames) const
{
    TCString text;
    MakeFunctionString(text, symbols, variableNames);
    return TSystem::GetCStringPool()->Get(text);
}

// Not implemented in the game: it always fails
bool TSumOfMinterms::ParseFunctionString(const TCString& text, const char** const symbols, const TArray<TPCString>& variableNames)
{
    return false;
}

// Writes the function as text; several terms are put in brackets with the "or" symbol between them
void TSumOfMinterms::MakeFunctionString(TCString& result, const char** const symbols, const TArray<TPCString>& variableNames) const
{
    if (m_aTerms.Count() == 0)
    {
        result += symbols[0];
        return;
    }
    if (m_aTerms.Count() != 1)
    {
        result += symbols[5];
        m_aTerms[0].MakeFunctionString(result, symbols, variableNames);
        result += symbols[6];
        for (int i = 1; i < m_aTerms.Count(); i++)
        {
            result += symbols[3];
            result += symbols[5];
            m_aTerms[i].MakeFunctionString(result, symbols, variableNames);
            result += symbols[6];
        }
        return;
    }
    m_aTerms[0].MakeFunctionString(result, symbols, variableNames);
}

} // namespace Toshi
