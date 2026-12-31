// TFileLexerUTF16 and TFileLexerUTF8: the constructors (they call Define out of line, TU-split rule).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TKernelMisc.h"
#include "TKernelLexer.h"

namespace Toshi {

TFileLexerUTF16::TFileLexerUTF16()
    : m_pFile(0), m_bOutputComments(false), m_iBufferSize(0), m_iBufferMask(0), m_pBuffer(0), m_iHead(0), m_iTail(0),
      m_iLine(0), m_iTokenBufferSize(1), m_iTokenBufferMask(1), m_pTokens(new Token[1]), m_iTokenCount(0), m_iTokenHead(0),
      m_iTokenTail(0), m_iIfDepth(0), m_bPreprocessorAllow(true), m_bStopped(false), m_oDefines(10), m_oParseErrorEmitter(this)
{
    Define(L"TOSHI_SKU_WINDOWS");
}

TFileLexerUTF16::TFileLexerUTF16(TFile* file, int lookahead)
    : m_pFile(file), m_bOutputComments(false), m_iBufferSize(0), m_iBufferMask(0), m_pBuffer(0), m_iHead(0), m_iTail(0),
      m_iLine(0), m_iTokenBufferSize(1), m_iTokenBufferMask(1), m_pTokens(new Token[lookahead]), m_iTokenCount(0),
      m_iTokenHead(0), m_iTokenTail(0), m_iIfDepth(0), m_bPreprocessorAllow(true), m_bStopped(false), m_oDefines(10),
      m_oParseErrorEmitter(this)
{
    m_iTokenBufferSize = TMath::RoundUpPow2(lookahead);
    m_iTokenBufferMask = TMath::Max(1, m_iTokenBufferSize - 1);
    SetInputStream(m_pFile);
    Define(L"TOSHI_SKU_WINDOWS");
}

TFileLexerUTF8::TFileLexerUTF8()
    : m_pFile(0), m_bOutputComments(false), m_iBufferSize(0), m_iBufferMask(0), m_pBuffer(0), m_iHead(0), m_iTail(0),
      m_iLine(0), m_iTokenBufferSize(1), m_iTokenBufferMask(1), m_pTokens(new Token[1]), m_iTokenCount(0), m_iTokenHead(0),
      m_iTokenTail(0), m_iIfDepth(0), m_bPreprocessorAllow(true), m_bStopped(false), m_oDefines(10), m_oParseErrorEmitter(this)
{
    Define("TOSHI_SKU_WINDOWS");
}

TFileLexerUTF8::TFileLexerUTF8(TFile* file, int lookahead)
    : m_pFile(file), m_bOutputComments(false), m_iBufferSize(0), m_iBufferMask(0), m_pBuffer(0), m_iHead(0), m_iTail(0),
      m_iLine(0), m_iTokenBufferSize(1), m_iTokenBufferMask(1), m_pTokens(new Token[lookahead]), m_iTokenCount(0),
      m_iTokenHead(0), m_iTokenTail(0), m_iIfDepth(0), m_bPreprocessorAllow(true), m_bStopped(false), m_oDefines(10),
      m_oParseErrorEmitter(this)
{
    m_iTokenBufferSize = TMath::RoundUpPow2(lookahead);
    m_iTokenBufferMask = TMath::Max(1, m_iTokenBufferSize - 1);
    SetInputStream(m_pFile);
    Define("TOSHI_SKU_WINDOWS");
}

} // namespace Toshi
