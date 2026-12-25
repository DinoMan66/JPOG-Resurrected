// PPropertyReader: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define PPROPERTYPARSER_EXPORTS
#define TOSHI_STRING_ASSIGN_NOT_INLINED   // MATCHING_NOTES #21
#include "TNewDelete.h"
#include "PPropertyReader.h"
#include "TSystem.h"

// name  or  name[subname]  where subname is an identifier, a string or a string-pool index.
bool PPropertyReader::LoadPropertyName(TPCString& name, TPCString& subName) // 0x44f0
{
    Token closeToken;
    Token token = m_pLexer->GetNextToken();
    Token next = m_pLexer->PeekNextToken(0);
    if (token.GetType() != TFileLexer::TOKEN_IDENT && token.GetType() != TFileLexer::TOKEN_STRING)
    {
        Error(token, TCString("Expecting property name to be identifer"));
        return false;
    }
    name = token.GetString();
    if (next.GetType() != TFileLexer::TOKEN_OPENSQR)
        return true;

    m_pLexer->GetNextToken();
    Token sub = m_pLexer->GetNextToken();
    if (m_pLexer->Expect(TFileLexer::TOKEN_CLOSESQR, closeToken) != true)
    {
        Error(closeToken, TCString("Expected close bracket after property sub-name"));
        return false;
    }
    if (sub.GetType() == TFileLexer::TOKEN_IDENT || sub.GetType() == TFileLexer::TOKEN_STRING)
        subName = sub.GetString();
    else if (sub.GetType() == TFileLexer::TOKEN_INTEGER)
        subName = TSystem::GetCStringPool()->Get(sub.GetInteger());
    else
    {
        Error(sub, TCString("Expecting property subname to be identifier or integer"));
        return false;
    }
    return true;
}

bool PPropertyReader::Load()                                                // 0x3680
{
    Token token;
    token = m_pLexer->PeekNextToken(0);
    while (token.GetType() != TFileLexer::TOKEN_EOF)
    {
        TPCString name;
        if (!LoadBlockHeader(name))
            return false;
        TArray<BlockEntry>::Iterator it = m_oDefinitionBlocks.Find(BlockEntry(name));
        if (it.m_index == -1)
        {
            Warning(token, TCString().Format("Unknown block labelled '%s' found -- skipping",
                                             name.GetCString().GetString(0)));
            SkipBlock();
        }
        else
        {
            TManagedPtr<PPropertyBlock> definition = it->m_pBlock;
            definition->Load(this);
        }
        token = m_pLexer->PeekNextToken(0);
    }
    return true;
}

bool PPropertyReader::Load(const TCString& fileName, PProperties& properties)  // 0x38c0
{
    if (!Open(fileName))
        return false;
    Token token = m_pLexer->PeekNextToken(0);
    if (token.GetType() != TFileLexer::TOKEN_EOF)
    {
        m_oBlockLines.Clear();
        if (LoadProperty(&properties))
        {
            if (m_pLexer->PeekNextToken(0).GetType() == TFileLexer::TOKEN_EOF)
                return true;
            Error(TCString("Unexpected data at end of file!"));
        }
    }
    Close();
    return false;
}
