// AGameDialog: the face on the dialog picks the voice that reads it out.
#include "AGameDialog.h"
#include "PGUIDialog.h"
#include "PPropertyValue.h"
#include "TGUIStyle.h"
#include "TGUITextureSection.h"
#include "TSystem.h"

int AGameDialog::ChooseVoice()
{
    int voice = -1;
    Toshi::TGUIStyle* style = m_pDialog->GetStyle();
    if (style && style->GetParameterCount() > 0)
    {
        int face = style->FindParameter(Toshi::TSystem::GetCStringPool()->Get("FACE"));
        if (face >= 0)
        {
            Toshi::TObject* object = m_pDialog->GetParameter(face).GetTObject();
            if (object && object->IsA(Toshi::TGUITextureSection::m_sClass))
            {
                Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
                Toshi::TPCString name = static_cast<Toshi::TGUITextureSection*>(object)->GetName();
                if (name == pool->Get("facebuttonGrant"))
                {
                    voice = 0;
                }
                else if (name == pool->Get("facebuttonSattler"))
                {
                    voice = 1;
                }
                else if (name == pool->Get("facebuttonArnold"))
                {
                    voice = 5;
                }
                else if (name == pool->Get("facebuttonMuldoon"))
                {
                    voice = 6;
                }
                else if (name == pool->Get("facebuttonJanePower"))
                {
                    voice = 7;
                }
                else if (name == pool->Get("facebuttonHammond"))
                {
                    voice = 3;
                }
                else if (name == pool->Get("facebuttonLudlow"))
                {
                    voice = 4;
                }
                else if (name == pool->Get("facebuttonWu"))
                {
                    voice = 2;
                }
            }
        }
    }
    return voice;
}
