// ADialogPictureField: shows one of its pictures.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AGameDialog.h"
#include "PGUIDialog.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "PPropertyValue.h"

ADialogPictureField::ADialogPictureField()
    : m_pWidget(0),
      m_iPicture(-2),
      m_iNumPictures(0)
{
}

ADialogPictureField::ADialogPictureField(const char* name)
    : ADialogField(name, 0),
      m_pWidget(0),
      m_iPicture(-2),
      m_iNumPictures(0)
{
}

ADialogPictureField::~ADialogPictureField()
{
}

void ADialogPictureField::Connect(AGameDialog* dialog)
{
    m_pDialog = dialog;
    m_pWidget = dialog->GetGUIDialog()->FindNamedChild(GetGUIName());
}

void ADialogPictureField::AddPicture(const char* name)
{
    m_aPictures[m_iNumPictures] = Toshi::TSystem::GetCStringPool()->Get(name);
    m_iNumPictures++;
}

void ADialogPictureField::UpdateImpl(const PPropertyValue& value, bool, bool)
{
    int picture = -1;
    if (value.IsType(PPropertyValue::TYPE_BOOL))
    {
        picture = value.GetBoolean() ? 0 : -1;
    }
    else if (value.IsType(PPropertyValue::TYPE_INT))
    {
        picture = value.GetInteger();
    }
    if (picture != m_iPicture)
    {
        m_iPicture = picture;
        if (picture != -1)
        {
            SetPicture(m_aPictures[picture]);
        }
        else
        {
            SetPicture(Toshi::TPCString());
        }
    }
}

void ADialogPictureField::SetPicture(const Toshi::TPCString& name)
{
    Toshi::TGUITextureSection* section = 0;
    if (!name.IsEmpty())
    {
        section = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTextureSection(name);
    }
    PPropertyValue value;
    value.SetTObject(section);
    m_pWidget->SetParameter(0, value);
    m_pWidget->GetWindow()->Layout(-1, -1);
    m_pWidget->GetWindow()->Pack();
}

// "numpictures", and under "picture" the names of the pictures by their numbers
bool ADialogPictureField::Deserialise(const char* name, const PProperties* properties)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oNumPictures = pool->Get("numpictures");
    static Toshi::TPCString s_oPicture = pool->Get("picture");
    static Toshi::TPCString s_oName = pool->Get("name");
    const PPropertyValue* value = properties->GetRequiredProperty(s_oNumPictures, PPropertyValue::TYPE_INT);
    if (value)
    {
        m_iNumPictures = value->GetInteger();
        for (int i = 0; i < m_iNumPictures; i++)
        {
            Toshi::TCString number;
            number.Format("%i", i);
            Toshi::TPCString key = pool->Get(number);
            const PPropertyValue* picture = properties->GetRequiredProperty(s_oPicture, key, PPropertyValue::TYPE_PROPS);
            if (picture)
            {
                const PPropertyValue* pictureName = picture->GetProperties()->GetRequiredProperty(s_oName, PPropertyValue::TYPE_TPCSTRING);
                if (pictureName)
                {
                    m_aPictures[i] = pictureName->GetTPCString();
                }
            }
        }
    }
    return ADialogField::Deserialise(name, properties);
}
