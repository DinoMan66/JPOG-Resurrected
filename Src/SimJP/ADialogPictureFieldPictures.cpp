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
