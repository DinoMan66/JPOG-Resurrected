// TFileLexerUTF16 and TFileLexerUTF8: the token names, the one-argument Expect and the state of the preprocessor
// (they call other members out of line, TU-split rule).
#define TOSHI_API __declspec(dllexport)
#define TOSHI_STRING_DTOR_INLINED
#include "TKernelLexer.h"

namespace Toshi {

// Reads the next token and drops it; false when it is not of the type
bool TFileLexerUTF16::Expect(TokenType type)
{
    Token token = GetNextToken();
    if (token.GetType() != type) {
        return false;
    }
    return true;
}

const char* __stdcall TFileLexerUTF16::tostring(TokenType type)
{
    switch (type) {
    case TOKEN_EOF:
        return "EOF";
    case TOKEN_SEMICOLON:
        return "SEMI";
    case TOKEN_COLON:
        return "COLON";
    case TOKEN_COMMA:
        return "COMMA";
    case TOKEN_DOT:
        return "DOT";
    case TOKEN_DOLLAR:
        return "DOLLAR";
    case TOKEN_OPENSQR:
        return "OPENSQR";
    case TOKEN_CLOSESQR:
        return "CLOSESQR";
    case TOKEN_OPENBRACE:
        return "OPENBRACE";
    case TOKEN_CLOSEBRACE:
        return "CLOSEBRACE";
    case TOKEN_OPENPAREN:
        return "OPENPAREN";
    case TOKEN_CLOSEPAREN:
        return "CLOSEPAREN";
    case TOKEN_LESSTHAN:
        return "LESSTHAN";
    case TOKEN_GREATERTHAN:
        return "GREATERTHAN";
    case TOKEN_EQUAL:
        return "EQUAL";
    }
    return "?????";
}

// The text counts only while every enclosing condition holds
bool TFileLexerUTF16::ComputePreprocessorAllow()
{
    for (int i = 0; i < m_iIfDepth; i++) {
        // The depth minus i written out twice: the original works out the element's address again.
        const bool& allowed = m_iIfDepth - i < 0 ? m_abIfStack[0] : m_abIfStack[m_iIfDepth - i];
        if (!allowed) {
            return false;
        }
    }
    return true;
}

// Reads the next token and drops it; false when it is not of the type
bool TFileLexerUTF8::Expect(TokenType type)
{
    Token token = GetNextToken();
    if (token.GetType() != type) {
        return false;
    }
    return true;
}

const char* __stdcall TFileLexerUTF8::tostring(TokenType type)
{
    switch (type) {
    case TOKEN_EOF:
        return "EOF";
    case TOKEN_SEMICOLON:
        return "SEMI";
    case TOKEN_COLON:
        return "COLON";
    case TOKEN_COMMA:
        return "COMMA";
    case TOKEN_DOT:
        return "DOT";
    case TOKEN_DOLLAR:
        return "DOLLAR";
    case TOKEN_OPENSQR:
        return "OPENSQR";
    case TOKEN_CLOSESQR:
        return "CLOSESQR";
    case TOKEN_OPENBRACE:
        return "OPENBRACE";
    case TOKEN_CLOSEBRACE:
        return "CLOSEBRACE";
    case TOKEN_OPENPAREN:
        return "OPENPAREN";
    case TOKEN_CLOSEPAREN:
        return "CLOSEPAREN";
    case TOKEN_LESSTHAN:
        return "LESSTHAN";
    case TOKEN_GREATERTHAN:
        return "GREATERTHAN";
    case TOKEN_EQUAL:
        return "EQUAL";
    }
    return "?????";
}

// The text counts only while every enclosing condition holds
bool TFileLexerUTF8::ComputePreprocessorAllow()
{
    for (int i = 0; i < m_iIfDepth; i++) {
        // The depth minus i written out twice: the original works out the element's address again.
        const bool& allowed = m_iIfDepth - i < 0 ? m_abIfStack[0] : m_abIfStack[m_iIfDepth - i];
        if (!allowed) {
            return false;
        }
    }
    return true;
}

} // namespace Toshi
