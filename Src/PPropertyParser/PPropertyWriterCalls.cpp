// PPropertyWriter: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define PPROPERTYPARSER_EXPORTS
#include "TNewDelete.h"
#include "PPropertyWriter.h"
#include "TSystem.h"
#include <ctype.h>
#include <stdarg.h>
using namespace Toshi;

bool PPropertyWriter::PutPropertyName(const TPCString& name, const TPCString& subName)   // 0x8220
{
    if (!Put(name))
        return false;
    if (subName.IsEmpty())
        return true;
    if (BufferCPrintf("[") < 0 || Put(subName) != true)
        return false;
    return BufferCPrintf("]") >= 0 ? true : false;
}

bool PPropertyWriter::PutToken(TFileLexer::TokenType token)               // 0x8bf0
{
    switch (token)
    {
    case TFileLexer::TOKEN_SEMICOLON:
        return BufferCChar(';') != -1 ? true : false;
    case TFileLexer::TOKEN_COLON:
        return BufferCChar(':') != -1 ? true : false;
    case TFileLexer::TOKEN_DOT:
        return BufferCChar('.') != -1 ? true : false;
    case TFileLexer::TOKEN_ASTERISK:
        return BufferCChar('*') != -1 ? true : false;
    case TFileLexer::TOKEN_COMMA:
        return BufferCChar(',') != -1 ? true : false;
    case TFileLexer::TOKEN_DOLLAR:
        return BufferCChar('$') != -1 ? true : false;
    case TFileLexer::TOKEN_OPENSQR:
        return BufferCChar('[') != -1 ? true : false;
    case TFileLexer::TOKEN_CLOSESQR:
        return BufferCChar(']') != -1 ? true : false;
    case TFileLexer::TOKEN_OPENBRACE:
        return BufferCChar('{') != -1 ? true : false;
    case TFileLexer::TOKEN_CLOSEBRACE:
        return BufferCChar('}') != -1 ? true : false;
    case TFileLexer::TOKEN_OPENPAREN:
        return BufferCChar('(') != -1 ? true : false;
    case TFileLexer::TOKEN_CLOSEPAREN:
        return BufferCChar(')') != -1 ? true : false;
    case TFileLexer::TOKEN_LESSTHAN:
        return BufferCChar('<') != -1 ? true : false;
    case TFileLexer::TOKEN_GREATERTHAN:
        return BufferCChar('>') != -1 ? true : false;
    case TFileLexer::TOKEN_EQUAL:
        return BufferCChar('=') != -1 ? true : false;
    case TFileLexer::TOKEN_EOF:
    case TFileLexer::TOKEN_IDENT:
    case TFileLexer::TOKEN_STRING:
    case TFileLexer::TOKEN_INTEGER:
    case TFileLexer::TOKEN_UINTEGER:
    case TFileLexer::TOKEN_FLOAT:
    case TFileLexer::TOKEN_COMMENT:
        return false;
    }
    return false;
}
