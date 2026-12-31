// AWindowsVideoOptionsDialog: the choices of the list boxes.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define PGUIITEMDATA_VALUE_CTOR_INLINED
#include "ADialogClasses.h"
#include "PGUIListBox.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"

AWindowsVideoOptionsDialog::~AWindowsVideoOptionsDialog()
{
}

void AWindowsVideoOptionsDialog::FillListBoxLowMedHi(PGUIListBox* listBox)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    listBox->RemoveAllItems();
    listBox->AddItem(new ParamData(locale->Get(0x4C88), 0));
    listBox->AddItem(new ParamData(locale->Get(0x4C89), 1));
    listBox->AddItem(new ParamData(locale->Get(0x4C8A), 2));
    listBox->SelectItem(listBox->GetItemData()->Head());
    listBox->RefreshItemList();
    listBox->SizeToFit(3);
}

void AWindowsVideoOptionsDialog::FillListBoxOnOff(PGUIListBox* listBox)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    listBox->RemoveAllItems();
    listBox->AddItem(new ParamData(locale->Get(0x4C8C), 0));
    listBox->AddItem(new ParamData(locale->Get(0x4C8B), 1));
    listBox->SelectItem(listBox->GetItemData()->Head());
    listBox->RefreshItemList();
    listBox->SizeToFit(2);
}
