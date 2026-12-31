// Z:\Toshi\Source\TKernel\TFileLexerUTF16.cpp - the Token members of the UTF-16 lexer.
// Everything but assign() is inline in TKernelLexer.h; this file only makes the compiler emit it.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include <wchar.h>
#include <wctype.h>
#include "TNewDelete.h"
#include "TKernelMisc.h"
#include "TKernelLexer.h"

namespace Toshi {

// the word being read (its size is a guess)
static TWChar s_aText[2048];

TFileLexerUTF16::ParseError& TFileLexerUTF16::ParseError::operator=(const ParseError& other)
{
    m_iLine = other.m_iLine;
    m_szMessage = other.m_szMessage;
    return *this;
}

void TFileLexerUTF16::SetInputStream(TFile* file)
{
    m_pFile = file;
    m_iLine = 1;
    m_iIfDepth = 0;
    m_abIfStack[0] = true;
    m_bPreprocessorAllow = ComputePreprocessorAllow();
    SetCharacterLookaheadSize(3);
}

void TFileLexerUTF16::SetOutputComments(bool outputComments)
{
    m_bOutputComments = outputComments;
}

TEmitter<TFileLexerUTF16, TFileLexerUTF16::ParseError>* TFileLexerUTF16::GetParseErrorEmitter()
{
    return &m_oParseErrorEmitter;
}

void TFileLexerUTF16::ThrowError(const char* message)
{
    ParseError error;
    error.m_iLine = m_iLine;
    error.m_szMessage = message;
    m_oParseErrorEmitter.Throw(error);
}

void TFileLexerUTF16::advance()
{
    m_iHead = (m_iHead + 1) & m_iBufferMask;
    m_pBuffer[m_iTail] = m_pFile->GetWChar();
    m_iTail = m_iHead;
}

void TFileLexerUTF16::advance(int count)
{
    m_iHead = (m_iHead + count) & m_iBufferMask;
    fillLookAhead();
}

int TFileLexerUTF16::peek()
{
    return m_pBuffer[m_iHead];
}

int TFileLexerUTF16::peek(int ahead)
{
    return m_pBuffer[(m_iHead + ahead) & m_iBufferMask];
}

void TFileLexerUTF16::fillLookAhead()
{
    while (m_iTail != m_iHead) {
        m_pBuffer[m_iTail] = m_pFile->GetWChar();
        m_iTail = (m_iTail + 1) & m_iBufferMask;
    }
}

// the directives that skipWhiteSpace knows
enum PreprocessorDirective
{
    DIRECTIVE_IFDEF,
    DIRECTIVE_IFNDEF,
    DIRECTIVE_ELSE,
    DIRECTIVE_ENDIF,
    DIRECTIVE_STOP
};

// Skips white space, comments and what the preprocessor leaves out, and carries out the directives: a '#' that is the first
// character of a line after the white space.
void TFileLexerUTF16::skipWhiteSpace()
{
    while (true) {
        bool newLine = false;
        int character;
        while (iswspace(character = peek()) || character == 0xFEFF) {       // 0xFEFF: byte order mark
            advance();
            if (character == '\n') {
                m_iLine++;
                newLine = true;
            } else {
                newLine = false;
            }
        }
        if (!m_bPreprocessorAllow) {
            while ((character = peek()) != '#' || !newLine) {
                advance();
                if (character == '\n') {
                    m_iLine++;
                    newLine = true;
                } else {
                    newLine = false;
                }
            }
        }

        if (newLine && peek() == '#') {
            advance();
            int length = 0;
            while (!iswspace(peek()) && peek() != -1) {
                s_aText[length++] = peek();
                advance();
            }
            s_aText[length] = 0;

            unsigned char directive;
            if (TSystem::StringCompare(s_aText, L"ifdef", -1) == 0) {
                directive = DIRECTIVE_IFDEF;
            } else if (TSystem::StringCompare(s_aText, L"ifndef", -1) == 0) {
                directive = DIRECTIVE_IFNDEF;
            } else if (TSystem::StringCompare(s_aText, L"else", -1) == 0) {
                directive = DIRECTIVE_ELSE;
            } else if (TSystem::StringCompare(s_aText, L"endif", -1) == 0) {
                directive = DIRECTIVE_ENDIF;
            } else if (TSystem::StringCompare(s_aText, L"stop", -1) == 0) {
                directive = DIRECTIVE_STOP;
            } else {
                TCString message;
                ThrowError(message.Format("Unknown preprocessor command '#%s'", s_aText));
                continue;
            }

            if (directive == DIRECTIVE_IFDEF || directive == DIRECTIVE_IFNDEF) {
                while (peek() == ' ') {
                    advance();
                }
                length = 0;
                while (!iswspace(peek()) && peek() != -1) {
                    s_aText[length++] = peek();
                    advance();
                }
                s_aText[length] = 0;
                if (peek() == -1) {
                    ThrowError("Unexpected EOF while processing preprocessor directive");
                    continue;
                }
                if (IfDef(s_aText)) {
                    PushIf(directive == DIRECTIVE_IFDEF);
                } else {
                    PushIf(directive != DIRECTIVE_IFDEF);
                }
                m_bPreprocessorAllow = ComputePreprocessorAllow();
            } else if (directive == DIRECTIVE_ELSE) {
                if (m_iIfDepth == 0) {
                    ThrowError("Unexpected #else directive");
                    continue;
                }
                m_abIfStack[m_iIfDepth] = !m_abIfStack[m_iIfDepth];
                m_bPreprocessorAllow = ComputePreprocessorAllow();
            } else if (directive == DIRECTIVE_ENDIF) {
                if (m_iIfDepth == 0) {
                    ThrowError("Unexpected #endif directive");
                    continue;
                }
                if (--m_iIfDepth < 0) {
                    m_iIfDepth = 0;
                }
                m_bPreprocessorAllow = ComputePreprocessorAllow();
            } else if (directive == DIRECTIVE_STOP) {
                if (m_bPreprocessorAllow) {
                    for (int i = 0; i < m_iTokenBufferSize; i++) {
                        m_pTokens[i] = Token(m_iLine);
                    }
                    m_pBuffer[m_iHead] = -1;
                    m_bStopped = true;
                    return;
                }
            }
            while (peek() != '\n' && peek() != -1) {
                advance();
            }
            continue;
        }

        if (m_bOutputComments == true) {
            return;
        }
        if (peek(0) == '/' && peek(1) == '/') {
            advance(1);
            advance();
            while (peek(0) != -1 && peek(0) != '\n') {
                advance();
            }
            continue;
        }
        if (peek(0) == '/' && peek(1) == '*') {
            advance(2);
            while (peek(0) != '*' || peek(1) != '/') {
                if (peek(0) == -1) {
                    ThrowError("Unterminated block comment /* ... */");
                    return;
                }
                if (peek() == '\n') {
                    m_iLine++;
                }
                advance();
            }
            advance(2);
            continue;
        }
        return;
    }
}

// name: guess (get_next_token has it inlined)
static inline int StringToInteger(const TWChar* text)
{
    int value = 0;
    int i = 0;
    if (text[0] == '-') {
        i = 1;
    }
    while (text[i]) {
        value = value * 10 + text[i] - '0';
        i++;
    }
    if (text[0] == '-') {
        value = -value;
    }
    return value;
}

// Reads one token: a comment when the caller wants those, a name, a number, a string or a single character.
TFileLexerUTF16::Token TFileLexerUTF16::get_next_token()
{
    if (m_bStopped) {
        return Token(TOKEN_EOF, m_iLine);
    }
    skipWhiteSpace();
    int character = peek();
    if (character == -1) {
        return Token(TOKEN_EOF, m_iLine);
    }

    if (m_bOutputComments == true) {
        int length = 0;
        if (peek(0) == '/' && peek(1) == '/') {
            advance(2);
            while (peek() != '\n' && peek() != '\r') {
                s_aText[length++] = peek();
                advance();
            }
            s_aText[length] = 0;
            return Token(TOKEN_COMMENT, m_iLine, TSystem::GetWStringPool()->Get(s_aText));
        }
        if (peek(0) == '/' && peek(1) == '*') {
            advance(2);
            while (peek(0) != '*' || peek(1) != '/') {
                if (peek() == -1) {
                    break;
                }
                if (peek() == '\n') {
                    m_iLine++;
                }
                s_aText[length++] = peek();
                advance();
            }
            s_aText[length] = 0;
            advance(2);
            return Token(TOKEN_COMMENT, m_iLine, TSystem::GetWStringPool()->Get(s_aText));
        }
    }

    if (iswalpha(character) || character == '_') {
        int length = 0;
        s_aText[length++] = character;
        advance();
        while (iswalnum(peek()) || peek() == '_') {
            s_aText[length++] = peek();
            advance();
        }
        s_aText[length] = 0;
        return Token(TOKEN_IDENT, m_iLine, TSystem::GetWStringPool()->Get(s_aText));
    }

    if (iswdigit(character) || character == '-' || (character == '.' && iswdigit(peek(1)))) {
        int length = 0;
        bool isFloat = false;
        bool isHex = false;
        bool isUnsigned = false;
        if (character == '.') {
            isFloat = true;
            s_aText[length++] = '0';
        }
        s_aText[length++] = character;
        advance();
        if (peek() == 'x' || peek() == 'X') {
            isHex = true;
            length = 0;
            advance();
            while (iswxdigit(peek())) {
                s_aText[length++] = peek();
                advance();
            }
            if (peek() == 'u') {
                advance();
                isUnsigned = true;
            }
        } else {
            while (true) {
                while (iswdigit(peek())) {
                    s_aText[length++] = peek();
                    advance();
                }
                if (peek() != '.') {
                    break;
                }
                if (isFloat) {
                    ThrowError("Floating point number has multiple decimal places");
                    return Token();
                }
                s_aText[length++] = peek();
                advance();
                isFloat = true;
            }
            switch (peek()) {
            case 'f':
                advance();
                isFloat = true;
                break;
            case 'u':
                advance();
                isUnsigned = true;
                break;
            case 'e':
            case 'E':
                s_aText[length++] = peek();
                advance();
                if (peek() != '+' && peek() != '-') {
                    ThrowError("Exponential number not of form e+ or e-");
                    return Token();
                }
                s_aText[length++] = peek();
                advance();
                while (iswdigit(peek())) {
                    s_aText[length++] = peek();
                    advance();
                }
                if (peek() == 'f') {
                    advance();
                }
                isFloat = true;
                break;
            case '#':
                // the text that the C library writes for an infinity or a NaN, such as 1.#INF
                s_aText[length++] = peek();
                advance();
                while (iswalpha(peek())) {
                    s_aText[length++] = peek();
                    advance();
                }
                isFloat = true;
                break;
            }
        }
        s_aText[length] = 0;

        if (isUnsigned == true) {
            unsigned int value;
            if (isHex == true) {
                swscanf(s_aText, L"%x", &value);
                return Token(m_iLine, value);
            }
            swscanf(s_aText, L"%u", &value);
            return Token(m_iLine, value);
        }
        if (isHex == true) {
            int value;
            swscanf(s_aText, L"%x", &value);
            return Token(m_iLine, value);
        }
        if (isFloat == true) {
            float value;
            swscanf(s_aText, L"%f", &value);
            return Token(m_iLine, value);
        }
        return Token(m_iLine, StringToInteger(s_aText));
    }

    if (character == '"') {
        int length = 0;
        advance();
        TWChar previous = character;
        while (peek() != '"' || previous == '\\') {
            if (peek() == '\\') {
                advance();
                character = peek();
                if (character == '\n') {
                    m_iLine++;
                } else if (character == 'n') {
                    character = '\n';
                }
                s_aText[length++] = character;
                advance();
                previous = 0;
            } else {
                if (peek() == '\n') {
                    m_iLine++;
                }
                previous = peek();
                s_aText[length++] = previous;
                advance();
            }
        }
        advance();
        s_aText[length] = 0;
        return Token(TOKEN_STRING, m_iLine, TSystem::GetWStringPool()->Get(s_aText));
    }

    switch (character) {
    case '$':
        advance();
        return Token(TOKEN_DOLLAR, m_iLine);
    case '(':
        advance();
        return Token(TOKEN_OPENPAREN, m_iLine);
    case ')':
        advance();
        return Token(TOKEN_CLOSEPAREN, m_iLine);
    case '*':
        advance();
        return Token(TOKEN_ASTERISK, m_iLine);
    case ',':
        advance();
        return Token(TOKEN_COMMA, m_iLine);
    case '.':
        advance();
        return Token(TOKEN_DOT, m_iLine);
    case ':':
        advance();
        return Token(TOKEN_COLON, m_iLine);
    case ';':
        advance();
        return Token(TOKEN_SEMICOLON, m_iLine);
    case '<':
        advance();
        return Token(TOKEN_LESSTHAN, m_iLine);
    case '=':
        advance();
        return Token(TOKEN_EQUAL, m_iLine);
    case '>':
        advance();
        return Token(TOKEN_GREATERTHAN, m_iLine);
    case '[':
        advance();
        return Token(TOKEN_OPENSQR, m_iLine);
    case ']':
        advance();
        return Token(TOKEN_CLOSESQR, m_iLine);
    case '{':
        advance();
        return Token(TOKEN_OPENBRACE, m_iLine);
    case '}':
        advance();
        return Token(TOKEN_CLOSEBRACE, m_iLine);
    }
    ThrowError("Invalid character");
    return Token();
}

TClass& TFileLexerUTF16::GetClass() const
{
    return m_sClass;
}

void __stdcall TFileLexerUTF16::DeinitialiseStatic()
{
}

void __stdcall TFileLexerUTF16::InitialiseStatic()
{
}

TObject* __stdcall TFileLexerUTF16::CreateObjectInPlace(void* memory)
{
    return new (memory) TFileLexerUTF16;
}

TObject* __stdcall TFileLexerUTF16::CreateObject()
{
    return new TFileLexerUTF16;
}

TFileLexerUTF16::Token TFileLexerUTF16::GetLastToken()
{
    return m_oLastToken;
}

} // namespace Toshi
