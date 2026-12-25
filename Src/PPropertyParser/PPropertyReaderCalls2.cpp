// PPropertyReader: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define PPROPERTYPARSER_EXPORTS
#define TOSHI_STRING_ASSIGN_NOT_INLINED   // MATCHING_NOTES #21
#include "TNewDelete.h"
#include "PPropertyReader.h"
#include "TSystem.h"

// Reads "name[sub] <op> ..." statements into properties until the closing "}" (or end of
// file at the outer level). Operators: ";" (no value), "=" value ";", "." (descend into a
// sub-block, creating it if needed) and "{" (nested block, read recursively).
bool PPropertyReader::LoadProperty(PProperties* properties)              // 0x3b00
{
    Token semicolon;
    PProperties* current = properties;
    for (;;)
    {
        Token token = m_pLexer->PeekNextToken(0);
        if (token.GetType() == TFileLexer::TOKEN_CLOSEBRACE)
        {
            m_oBlockLines.Pop();
            m_pLexer->GetNextToken();
            return true;
        }
        if (token.GetType() == TFileLexer::TOKEN_EOF && m_oBlockLines.Count() != 0)
        {
            Error(token, TCString().Format("Unexpected end of file in middle of property block (started at line %d)",
                                           m_oBlockLines.Last()));
            m_oBlockLines.Pop();
            return false;
        }
        if (token.GetType() != TFileLexer::TOKEN_IDENT && token.GetType() != TFileLexer::TOKEN_STRING &&
            token.GetType() != TFileLexer::TOKEN_COMMENT)
            return true;

        TPCString comment;
        TPCString name;
        TPCString subName;
        while (token.GetType() == TFileLexer::TOKEN_COMMENT && token.GetType() != TFileLexer::TOKEN_EOF)
        {
            comment = token.GetString();
            m_pLexer->GetNextToken();
            token = m_pLexer->PeekNextToken(0);
        }
        if (!LoadPropertyName(name, subName))
            return false;

        PPropertyName propertyName(name, subName);
        Token op = m_pLexer->GetNextToken();
        if (op.GetType() == TFileLexer::TOKEN_OPENBRACE)
        {
            m_oBlockLines.AddEmpty() = op.GetLine();
            PProperties* block = new PProperties(current);
            current->PutProperty(propertyName, PPropertyValue(block), comment);
            if (!LoadProperty(block))
                return false;
        }
        else if (op.GetType() == TFileLexer::TOKEN_DOT)
        {
            const PPropertyValue* value = current->GetProperty(propertyName);
            if (value)
                current = value->GetProperties();
            else
            {
                PProperties* block = new PProperties(current);
                current->PutProperty(propertyName, PPropertyValue(block), comment);
                current = block;
            }
        }
        else if (op.GetType() == TFileLexer::TOKEN_SEMICOLON)
        {
            current->PutProperty(propertyName, PPropertyValue(), comment);
        }
        else if (op.GetType() == TFileLexer::TOKEN_EQUAL)
        {
            PPropertyValue value;
            if (!GetValue(value))
                return false;
            current->PutProperty(propertyName, value, comment);
            if (!m_pLexer->Expect(TFileLexer::TOKEN_SEMICOLON, semicolon))
            {
                Error(semicolon, TCString().Format("Expected semicolon at end of property assignment"));
                return false;
            }
            current = properties;
        }
        else
        {
            Error(op, TCString().Format("Unexpected operator after property '%s'",
                                        propertyName.GetString().GetCString().GetString(0)));
            return false;
        }
    }
}
