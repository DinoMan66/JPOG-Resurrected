// ADialogLabelField: shows a value as text, with a format or with one text for each value.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AGameDialog.h"
#include "PGUIDialog.h"
#include "TSystem.h"

ADialogLabelField::ADialogLabelField(const char* name, int* textIds, int count)
    : ADialogField(name, 0),
      m_pWidget(0),
      m_pTexts(0),
      m_iNumTexts(count)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pTexts = new Toshi::TLString[m_iNumTexts];
    for (int i = 0; i < m_iNumTexts; i++)
    {
        m_pTexts[i] = locale->Get(textIds[i]);
    }
}

ADialogLabelField::ADialogLabelField(const char* name, int formatId)
    : ADialogField(name, 0),
      m_pWidget(0),
      m_pTexts(0),
      m_iNumTexts(0)
{
    m_oFormat = Toshi::TSystem::GetLocale()->Get(formatId);
}

ADialogLabelField::ADialogLabelField(const char* name, Toshi::TLString format)
    : ADialogField(name, 0),
      m_pWidget(0),
      m_pTexts(0),
      m_iNumTexts(0)
{
    m_oFormat = format;
}

ADialogLabelField::ADialogLabelField(const char* name, const unsigned short* format)
    : ADialogField(name, 0),
      m_pWidget(0),
      m_pTexts(0),
      m_iNumTexts(0)
{
    m_oFormat = Toshi::TSystem::GetLocale()->GetTemporary(format);
}

ADialogLabelField::ADialogLabelField(const char* name, const unsigned short* format, ValueConverter converter)
    : ADialogField(name, converter),
      m_pWidget(0),
      m_pTexts(0),
      m_iNumTexts(0)
{
    m_oFormat = Toshi::TSystem::GetLocale()->GetTemporary(format);
}

ADialogLabelField::~ADialogLabelField()
{
    if (m_pWidget)
    {
        m_pWidget->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));
    }
    if (m_pTexts)
    {
        delete[] m_pTexts;
    }
}

void ADialogLabelField::Connect(AGameDialog* dialog)
{
    m_pDialog = dialog;
    m_pWidget = dialog->GetGUIDialog()->FindNamedChild(GetGUIName());
    m_pWidget->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));
}
