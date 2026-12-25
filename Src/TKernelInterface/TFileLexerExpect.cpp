// TFileLexerUTF16::Expect and TFileLexerUTF8::Expect, which call Token::assign out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#define TOSHI_STRING_DTOR_INLINED
#include "TKernelLexer.h"

namespace Toshi {

// Reads the next token into 'token'; false when it is not of the type
bool TFileLexerUTF16::Expect(TokenType type, Token& token)
{
    token = GetNextToken();
    if (token.GetType() != type) {
        return false;
    }
    return true;
}

bool TFileLexerUTF8::Expect(TokenType type, Token& token)
{
    token = GetNextToken();
    if (token.GetType() != type) {
        return false;
    }
    return true;
}

} // namespace Toshi
