// TGUITextureAnimationBlock::Save: writes the texture animations of the interface.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "PPropertyValue.h"
#include "PPropertyWriter.h"
#include "TGUIInterface.h"
#include "TGUITextureAnimation.h"
#include "TGUITextureAnimationBlock.h"
#include "TGUITextureFactory.h"

namespace Toshi {

// A line holds the name, the texture, the frequency, the box, the flags and the boxes of the frames
bool TGUITextureAnimationBlock::Save(PPropertyWriter* writer)
{
    const TNodeList<TGUITextureSection>& sections = m_pInterface->GetTextureSectionList();
    if (!writer->PutBlockHeader(GetName())) {
        return false;
    }
    for (TNodeList<TGUITextureSection>::Iterator it = sections.Begin(); it != sections.End(); ++it) {
        if (it->GetClass().IsExactly(TGUITextureAnimation::m_sClass)) {
            TGUITextureAnimation* animation = static_cast<TGUITextureAnimation*>(it.Get());
            PPropertyValue frames(new PPropertyValueArray);
            frames.GetArray()->SetCount(animation->GetFrames().Count());
            for (int i = 0; i < animation->GetFrames().Count(); i++) {
                PPropertyValue frame(new PPropertyValueArray);
                frame.GetArray()->SetCount(4);
                unsigned short x;
                unsigned short y;
                unsigned short width;
                unsigned short height;
                animation->GetBBox(x, y, width, height, i + 1);
                (*frame.GetArray())[0] = PPropertyValue(static_cast<int>(x));
                (*frame.GetArray())[1] = PPropertyValue(static_cast<int>(y));
                (*frame.GetArray())[2] = PPropertyValue(static_cast<int>(width));
                (*frame.GetArray())[3] = PPropertyValue(static_cast<int>(height));
                (*frames.GetArray())[i] = frame;
            }
            writer->Put(animation->GetName());
            writer->PutSpace();
            writer->Put(m_pInterface->GetTextureFactory()->GetTextureName(animation->GetTexture()));
            writer->PutSpace();
            writer->Put(animation->GetFrequency());
            writer->PutSpace();
            writer->Put(animation->GetX());
            writer->PutSpace();
            writer->Put(animation->GetY());
            writer->PutSpace();
            writer->Put(animation->GetWidth());
            writer->PutSpace();
            writer->Put(animation->GetHeight());
            writer->PutSpace();
            writer->Put(animation->GetRotation());
            writer->PutSpace();
            writer->Put(animation->GetWrap());
            writer->PutSpace();
            writer->Put(animation->GetMirrorX());
            writer->PutSpace();
            writer->Put(animation->GetMirrorY());
            writer->PutSpace();
            writer->Put(PPropertyValue(frames));
            writer->PutEndLine();
        }
    }
    return true;
}

} // namespace Toshi
