// TLocale: reading the list of locales and the strings of a locale, and letting go of a string.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TKernelFiles.h"
#include "TKernelLexer.h"
#include "TKernelLocale.h"
#include "TKernelLString.h"
#include "TKernelMisc.h"

namespace Toshi {

// Each entry is the name of a locale, a separator and the name of its file
bool TLocale::LoadInfo(const TCString& fileName)
{
    TSystem::GetWStringPool();
    int index = 0;
    m_oAvailLocaleInfo.Clear();
    TFile* file = TFile::Create(fileName, 1);
    TCString name;
    TFile::SplitPath(fileName, m_oPath, name);
    TFileLexerUTF8 lexer(file, 2);
    TFileLexerUTF8::Token token;
    token = lexer.GetNextToken();
    while (token.GetType() != TFileLexer::TOKEN_EOF) {
        TPCString locale;
        if (token.GetType() == TFileLexer::TOKEN_IDENT) {
            locale = token.GetString();
        }
        token = lexer.GetNextToken();
        TPCString localeFile(token.GetString());
        token = lexer.GetNextToken();
        TLocaleInfo* info = new TLocaleInfo(index, locale, localeFile);
        m_oAvailLocaleInfo.Insert(locale, info);
        index++;
        token = lexer.GetNextToken();
    }
    if (file != 0) {
        TFile::Destroy(file);
    }
    return true;
}

// Each entry is a number or a name, a separator and the text
bool TLocale::Load(const TCString& fileName)
{
    TSystem::GetWStringPool();
    TFile* file = TFile::Create(fileName, 1);
    TFileLexerUTF16 lexer(file, 2);
    TFileLexerUTF16::Token token;
    token = lexer.GetNextToken();
    while (token.GetType() != TFileLexer::TOKEN_EOF) {
        int number = -1;
        TPCString name;
        if (token.GetType() == TFileLexer::TOKEN_INTEGER) {
            number = token.GetInteger();
        } else if (token.GetType() == TFileLexer::TOKEN_IDENT) {
            name = TSystem::GetCStringPool()->Get(TCString(token.GetString().GetWString().GetString(0)));
        }
        token = lexer.GetNextToken();
        TPWString text(token.GetString());
        token = lexer.GetNextToken();
        if (number > 0) {
            Insert(number, text);
        } else if (!name.GetCString().IsEmpty()) {
            Insert(name, text);
        }
        token = lexer.GetNextToken();
    }
    if (file != 0) {
        TFile::Destroy(file);
    }
    return true;
}

void TLocale::Remove(TLocalisedString& string)
{
    if (!string.m_oIdentifier->IsEmpty()) {     // operator->: the original tests the empty string out of line
        TMap<TPCString, TLocalisedString*, TPCString::Comparator>::Iterator it = m_oNamedStrings.FindKey(string.m_oIdentifier);
        m_oNamedStrings.Remove(it.m_index);
    } else {
        TMap<int, TLocalisedString*, TComparator<int> >::Iterator it = m_oNumberedStrings.FindKey(string.m_iIndex);
        m_oNumberedStrings.Remove(it.m_index);
    }
}

bool TLocalisedString::IsTemporary() const
{
    return m_iIndex >= TLocale::TEMP_START_INDEX;
}

} // namespace Toshi
