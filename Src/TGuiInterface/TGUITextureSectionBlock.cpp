// Z:\Toshi\Source\TGUI - TGUITextureSectionBlock. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUITextureSectionBlock.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "PPropertyWriter.h"
#include "TCString.h"
#include "TFileLexer.h"
#include "TGUIInterface.h"
#include "TGUITextureFactory.h"
#include "TGUITextureSection.h"
#include "TSystem.h"

namespace Toshi {

TGUITextureSectionBlock::~TGUITextureSectionBlock()
{
}

TClass TGUITextureSectionBlock::m_sClass("TGUITextureSectionBlock", &PPropertyBlock::m_sClass,
                                         TGUITextureSectionBlock::CreateObject,
                                         TGUITextureSectionBlock::CreateObjectInPlace,
                                         TGUITextureSectionBlock::InitialiseStatic,
                                         TGUITextureSectionBlock::DeinitialiseStatic, 0x10000);

TClass& TGUITextureSectionBlock::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUITextureSectionBlock::DeinitialiseStatic()
{
}

void __stdcall TGUITextureSectionBlock::InitialiseStatic()
{
}

// Blocks are created by the GUI interface, which passes itself to the constructor, so the factory functions create nothing
TObject* __stdcall TGUITextureSectionBlock::CreateObjectInPlace(void* memory)
{
    return 0;
}

TObject* __stdcall TGUITextureSectionBlock::CreateObject()
{
    return 0;
}

TGUITextureSectionBlock::TGUITextureSectionBlock(TGUIInterface* gui)
    : PPropertyBlock(TSystem::GetCStringPool()->Get("texturesections"), PRIORITY_1), m_pInterface(gui)
{
}

// One line for each section: the name, the texture, the rectangle, the rotation and the flags.  Animations have a block of their own
bool TGUITextureSectionBlock::Save(PPropertyWriter* writer)
{
    const TNodeList<TGUITextureSection>& sections = m_pInterface->GetTextureSectionList();
    if (!writer->PutBlockHeader(GetName())) {
        return false;
    }
    for (TNodeList<TGUITextureSection>::Iterator it = sections.Begin(); it != sections.End(); ++it) {
        if (it->GetClass().IsExactly(TGUITextureSection::m_sClass)) {
            writer->Put(it->GetName());
            writer->PutSpace();
            writer->Put(m_pInterface->GetTextureFactory()->GetTextureName(it->GetTexture()));
            writer->PutSpace();
            writer->Put(it->GetX());
            writer->PutSpace();
            writer->Put(it->GetY());
            writer->PutSpace();
            writer->Put(it->GetWidth());
            writer->PutSpace();
            writer->Put(it->GetHeight());
            writer->PutSpace();
            writer->Put(it->GetRotation());
            writer->PutSpace();
            writer->Put(it->GetWrap());
            writer->PutSpace();
            writer->Put(it->GetMirrorX());
            writer->PutSpace();
            writer->Put(it->GetMirrorY());
            writer->PutEndLine();
        }
    }
    return true;
}

// A line holds the name of the section, its texture, the box, the rotation and the three flags
bool TGUITextureSectionBlock::Load(PPropertyReader* reader)
{
    TFileLexerUTF8* lexer = reader->GetLexer();
    while (lexer->PeekNextToken(0).GetType() == TFileLexer::TOKEN_STRING || lexer->PeekNextToken(0).GetType() == TFileLexer::TOKEN_IDENT) {
        PPropertyReader::Token token;
        PPropertyValue value;
        TPCString name(reader->Token2Value(lexer->GetNextToken()).GetTPCString());
        TPCString texture(reader->Token2Value(lexer->GetNextToken()).GetTPCString());
        int x = reader->Token2Value(lexer->GetNextToken()).GetInteger();
        int y = reader->Token2Value(lexer->GetNextToken()).GetInteger();
        int width = reader->Token2Value(lexer->GetNextToken()).GetInteger();
        int height = reader->Token2Value(lexer->GetNextToken()).GetInteger();
        int rotation = reader->Token2Value(lexer->GetNextToken()).GetInteger();
        bool wrap = reader->Token2Value(lexer->GetNextToken()).GetBoolean();
        bool mirrorX = reader->Token2Value(lexer->GetNextToken()).GetBoolean();
        bool mirrorY = reader->Token2Value(lexer->GetNextToken()).GetBoolean();
        if (!lexer->Expect(TFileLexer::TOKEN_SEMICOLON)) {
            return false;
        }
        short textureIndex = m_pInterface->FindTexture(texture);
        if (textureIndex == -1) {
            reader->Error(token, TCString("Couldn't find texture named '") + texture + "'");
            return false;
        }
        TGUITextureSection* section = m_pInterface->FindTextureSection(name);
        if (section != 0) {
            section->Set(textureIndex, name, x, y, width, height, rotation, wrap, mirrorX, mirrorY);
        } else {
            m_pInterface->AddTextureSection(
                new TGUITextureSection(textureIndex, name, x, y, width, height, rotation, wrap, mirrorX, mirrorY));
        }
    }
    return true;
}

} // namespace Toshi
