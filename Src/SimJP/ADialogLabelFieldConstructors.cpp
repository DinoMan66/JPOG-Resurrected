// ADialogLabelFieldConstructors (SimJP.exe): constructors of the label field.
// Own translation unit: ADialogLabelField::CreateObject calls the default constructor out of line.
#include "ADialogClasses.h"

ADialogLabelField::ADialogLabelField()
    : m_pWidget(0),
      m_pTexts(0),
      m_iNumTexts(0)
{
}

ADialogLabelField::ADialogLabelField(const char* name)
    : ADialogField(name, 0),
      m_pWidget(0),
      m_pTexts(0),
      m_iNumTexts(0)
{
}

ADialogLabelField::ADialogLabelField(const char* name, ValueConverter converter)
    : ADialogField(name, converter),
      m_pWidget(0),
      m_pTexts(0),
      m_iNumTexts(0)
{
}
