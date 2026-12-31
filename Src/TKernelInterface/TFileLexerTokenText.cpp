// TFileLexerUTF16 and TFileLexerUTF8: a token as text.
#define TOSHI_API __declspec(dllexport)
#include "TKernelLexer.h"

namespace Toshi {

// The token as text for messages
TCString TFileLexerUTF16::Token::tostring() const
{
    TCString text;
    switch (m_type) {
    case TOKEN_IDENT:
        text = "IDENT:" + TCString(*GetString());
        break;
    case TOKEN_STRING:
        text = "STRING:" + TCString(*GetString());
        break;
    case TOKEN_INTEGER:
        text.Format("%sINTEGER:%d", text.GetString(0), m_value.i);
        break;
    case TOKEN_UINTEGER:
        text.Format("%sUINTEGER:%d", text.GetString(0), m_value.u);
        break;
    case TOKEN_FLOAT:
        text.Format("%sFLOAT:%f", text.GetString(0), m_value.f);
        break;
    default:
        text = TFileLexerUTF16::tostring(m_type);
        break;
    }
    return TCString().Format("Token[Line: %d, %s]", m_line, text.GetString(0));
}

// The token as text for messages
TCString TFileLexerUTF8::Token::tostring() const
{
    TCString text;
    switch (m_type) {
    case TOKEN_IDENT:
        text = "IDENT:" + *GetString();
        break;
    case TOKEN_STRING:
        text = "STRING:" + *GetString();
        break;
    case TOKEN_INTEGER:
        text.Format("%sINTEGER:%d", text.GetString(0), m_value.i);
        break;
    case TOKEN_UINTEGER:
        text.Format("%sUINTEGER:%d", text.GetString(0), m_value.u);
        break;
    case TOKEN_FLOAT:
        text.Format("%sFLOAT:%f", text.GetString(0), m_value.f);
        break;
    default:
        text = TFileLexerUTF8::tostring(m_type);
        break;
    }
    return TCString().Format("Token[Line: %d, %s]", m_line, text.GetString(0));
}

} // namespace Toshi
