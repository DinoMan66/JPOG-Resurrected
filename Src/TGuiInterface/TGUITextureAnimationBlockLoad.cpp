// TGUITextureAnimationBlock::Load: reads the texture animations of the interface.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUITextureAnimationBlock.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TFileLexer.h"
#include "TGUIInterface.h"
#include "TGUITextureAnimation.h"
#include "TGUITextureSection.h"

namespace Toshi {

// A line holds the name, the texture, the frequency, the box, the rotation, the three flags and the boxes of the frames
bool TGUITextureAnimationBlock::Load(PPropertyReader* reader)
{
    TFileLexerUTF8* lexer = reader->GetLexer();
    while (lexer->PeekNextToken(0).GetType() == TFileLexer::TOKEN_STRING || lexer->PeekNextToken(0).GetType() == TFileLexer::TOKEN_IDENT) {
        PPropertyReader::Token token;
        PPropertyValue value;
        TPCString name(reader->Token2Value(lexer->GetNextToken()).GetTPCString());
        TPCString texture(reader->Token2Value(lexer->GetNextToken()).GetTPCString());
        short textureIndex = m_pInterface->FindTexture(texture);
        if (textureIndex == -1) {
            reader->Error(token, TCString("Couldn't find texture named '") + texture + "'");
            return false;
        }
        if (m_pInterface->FindTextureSection(name) != 0) {
            reader->Error(TCString().Format("Texture section '%s' already declared!", texture.GetCString().GetString(0)));
            return false;
        }
        float frequency = reader->Token2Value(lexer->GetNextToken()).GetFloat();
        int x = reader->Token2Value(lexer->GetNextToken()).GetInteger();
        int y = reader->Token2Value(lexer->GetNextToken()).GetInteger();
        int width = reader->Token2Value(lexer->GetNextToken()).GetInteger();
        int height = reader->Token2Value(lexer->GetNextToken()).GetInteger();
        int rotation = reader->Token2Value(lexer->GetNextToken()).GetInteger();
        bool wrap = reader->Token2Value(lexer->GetNextToken()).GetBoolean();
        bool mirrorX = reader->Token2Value(lexer->GetNextToken()).GetBoolean();
        bool mirrorY = reader->Token2Value(lexer->GetNextToken()).GetBoolean();
        if (!reader->GetValue(value) || !value.IsType(PPropertyValue::TYPE_ARRAY)) {
            reader->Error(TCString().Format("Expected list of texture coordinates!"));
            return false;
        }
        if (!value.GetArray()->CanBeTypeArray(PPropertyValue::TYPE_ARRAY, -1)) {
            reader->Error(TCString().Format("Expected list of texture coordinates!"));
            return false;
        }
        PPropertyValue frames(value);
        if (!lexer->Expect(TFileLexer::TOKEN_SEMICOLON)) {
            return false;
        }
        TGUITextureAnimation* animation = new TGUITextureAnimation(textureIndex, name, frames.GetArray()->Count(), frequency, x, y,
                                                                   width, height, rotation, wrap, mirrorX, mirrorY);
        for (int i = 0; i < frames.GetArray()->Count(); i++) {
            value = (*frames.GetArray())[i];
            PPropertyValueArray* box = value.GetArray();
            if (!box->CanBeTypeArray(PPropertyValue::TYPE_INT, 4)) {
                reader->Error(TCString().Format("Expected a set of texture coordinates!"));
                return false;
            }
            animation->GetFrames()[i].Set((*box)[0].GetInteger(), (*box)[1].GetInteger(), (*box)[2].GetInteger(),
                                          (*box)[3].GetInteger());
        }
        m_pInterface->AddTextureSection(animation);
    }
    return true;
}

} // namespace Toshi
