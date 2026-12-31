// TFileLexerUTF16 and TFileLexerUTF8: the assignment of tokens.
#define TOSHI_API __declspec(dllexport)
#define TOSHI_STRING_DTOR_INLINED
#include "TKernelLexer.h"

namespace Toshi {

// name: guess (Token::assign has it inlined): the types whose value is a pooled string
static inline bool IsString(TFileLexer::TokenType type)
{
    return type == TFileLexer::TOKEN_IDENT || type == TFileLexer::TOKEN_STRING || type == TFileLexer::TOKEN_COMMENT;
}

// Only the value that belongs to the type is copied; the string is made or let go when the type starts or stops having one
void TFileLexerUTF16::Token::assign(const Token& other)
{
    if (IsString(m_type) && !IsString(other.m_type)) {
        GetString().~TPWString();
    } else if (!IsString(m_type) && IsString(other.m_type)) {
        new (&m_value) TPWString();
    }
    m_type = other.m_type;
    m_line = other.m_line;
    switch (m_type) {
    case TOKEN_IDENT:
    case TOKEN_STRING:
    case TOKEN_COMMENT:
        GetString() = other.GetString();
        break;
    case TOKEN_INTEGER:
        m_value.i = other.m_value.i;
        break;
    case TOKEN_UINTEGER:
        m_value.u = other.m_value.u;
        break;
    case TOKEN_FLOAT:
        m_value.f = other.m_value.f;
        break;
    }
}

// Only the value that belongs to the type is copied; the string is made or let go when the type starts or stops having one
void TFileLexerUTF8::Token::assign(const Token& other)
{
    if (IsString(m_type) && !IsString(other.m_type)) {
        GetString().~TPCString();
    } else if (!IsString(m_type) && IsString(other.m_type)) {
        new (&m_value) TPCString();
    }
    m_type = other.m_type;
    m_line = other.m_line;
    switch (m_type) {
    case TOKEN_IDENT:
    case TOKEN_STRING:
    case TOKEN_COMMENT:
        GetString() = other.GetString();
        break;
    case TOKEN_INTEGER:
        m_value.i = other.m_value.i;
        break;
    case TOKEN_UINTEGER:
        m_value.u = other.m_value.u;
        break;
    case TOKEN_FLOAT:
        m_value.f = other.m_value.f;
        break;
    }
}

} // namespace Toshi
