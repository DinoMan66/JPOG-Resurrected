// TFileLexerUTF16 and TFileLexerUTF8: the look-ahead buffers and the names given to Define.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TKernelMisc.h"
#include "TKernelLexer.h"

namespace Toshi {

TFileLexerUTF16::~TFileLexerUTF16()
{
    if (m_pBuffer) {
        delete[] m_pBuffer;
    }
    if (m_pTokens) {
        delete[] m_pTokens;
    }
}

// The buffer is filled right away
void TFileLexerUTF16::SetCharacterLookaheadSize(int size)
{
    m_iBufferSize = TMath::RoundUpPow2(size);
    m_iBufferMask = m_iBufferSize - 1;
    m_iHead = 0;
    m_iTail = 0;
    m_pBuffer = new int[m_iBufferSize];
    for (int i = 0; i < m_iBufferSize; i++) {
        m_pBuffer[i] = m_pFile->GetWChar();
    }
}

// Names that the #ifdef directives of the text test
void TFileLexerUTF16::Define(const TWChar* name)
{
    TPWString text = TSystem::GetWStringPool()->Get(name);
    bool found;
    TArray<TPWString>::Iterator position = m_oDefines.FindSorted(text, found);
    if (!found) {
        m_oDefines.InsertAt(position.m_index, 1);
        m_oDefines[position] = text;
    }
}

void TFileLexerUTF16::Undef(const TWChar* name)
{
    TPWString text = TSystem::GetWStringPool()->Get(name);
    TArray<TPWString>::Iterator position = m_oDefines.Find(text);
    if (position.IsValid()) {
        m_oDefines.Remove(position.m_index);
    }
}

bool TFileLexerUTF16::IfDef(const TWChar* name)
{
    for (TArray<TPWString>::Iterator it(m_oDefines); it.IsValid(); ++it) {
        if (TSystem::StringCompare(name, (*it)->GetString(0), -1) == 0) {
            return true;
        }
    }
    return false;
}

// The token 'ahead' places further on, which stays in the token buffer
TFileLexerUTF16::Token TFileLexerUTF16::PeekNextToken(int ahead)
{
    if (ahead >= m_iTokenCount) {
        while (m_iTokenCount <= ahead) {
            m_pTokens[m_iTokenTail] = get_next_token();
            m_iTokenTail = (m_iTokenTail + 1) & m_iTokenBufferMask;
            m_iTokenCount++;
        }
    }
    m_oLastToken = m_pTokens[(m_iTokenHead + ahead) & m_iTokenBufferMask];
    return m_oLastToken;
}

TFileLexerUTF16::Token TFileLexerUTF16::GetNextToken()
{
    if (m_iTokenCount > 0) {
        m_oLastToken = m_pTokens[m_iTokenHead];
        m_iTokenHead = (m_iTokenHead + 1) & m_iTokenBufferMask;
        m_iTokenCount--;
    } else {
        m_oLastToken = get_next_token();
    }
    return m_oLastToken;
}

TFileLexerUTF8::~TFileLexerUTF8()
{
    if (m_pBuffer) {
        delete[] m_pBuffer;
    }
    if (m_pTokens) {
        delete[] m_pTokens;
    }
}

// The buffer is filled right away
void TFileLexerUTF8::SetCharacterLookaheadSize(int size)
{
    m_iBufferSize = TMath::RoundUpPow2(size);
    m_iBufferMask = m_iBufferSize - 1;
    m_iHead = 0;
    m_iTail = 0;
    m_pBuffer = new int[m_iBufferSize];
    for (int i = 0; i < m_iBufferSize; i++) {
        m_pBuffer[i] = m_pFile->GetCChar();
    }
}

// Names that the #ifdef directives of the text test
void TFileLexerUTF8::Define(const char* name)
{
    TPCString text = TSystem::GetCStringPool()->Get(name);
    bool found;
    TArray<TPCString>::Iterator position = m_oDefines.FindSorted(text, found);
    if (!found) {
        m_oDefines.InsertAt(position.m_index, 1);
        m_oDefines[position] = text;
    }
}

void TFileLexerUTF8::Undef(const char* name)
{
    TPCString text = TSystem::GetCStringPool()->Get(name);
    TArray<TPCString>::Iterator position = m_oDefines.Find(text);
    if (position.IsValid()) {
        m_oDefines.Remove(position.m_index);
    }
}

bool TFileLexerUTF8::IfDef(const char* name)
{
    for (TArray<TPCString>::Iterator it(m_oDefines); it.IsValid(); ++it) {
        if (TSystem::StringCompare(name, (*it)->GetString(0), -1) == 0) {
            return true;
        }
    }
    return false;
}

// The token 'ahead' places further on, which stays in the token buffer
TFileLexerUTF8::Token TFileLexerUTF8::PeekNextToken(int ahead)
{
    if (ahead >= m_iTokenCount) {
        while (m_iTokenCount <= ahead) {
            m_pTokens[m_iTokenTail] = get_next_token();
            m_iTokenTail = (m_iTokenTail + 1) & m_iTokenBufferMask;
            m_iTokenCount++;
        }
    }
    m_oLastToken = m_pTokens[(m_iTokenHead + ahead) & m_iTokenBufferMask];
    return m_oLastToken;
}

TFileLexerUTF8::Token TFileLexerUTF8::GetNextToken()
{
    if (m_iTokenCount > 0) {
        m_oLastToken = m_pTokens[m_iTokenHead];
        m_iTokenHead = (m_iTokenHead + 1) & m_iTokenBufferMask;
        m_iTokenCount--;
    } else {
        m_oLastToken = get_next_token();
    }
    return m_oLastToken;
}

} // namespace Toshi
