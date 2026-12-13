// ADinopediaSpeciesListDialog: the dinopedia page that lists the species.
#include "ADinopediaSpeciesListDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADinopediaSpeciesListDialog)

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaSpeciesListDialog::GetType() const
{
    return DINOPEDIA_TYPE_5;
}

void ADinopediaSpeciesListDialog::SetCurrentNotes(int species)
{
    s_iCurNotes = species;
}

void ADinopediaSpeciesListDialog::UnloadNotes()
{
}

int ADinopediaSpeciesListDialog::s_iCurNotes;

Toshi::TClass const& ADinopediaSpeciesListDialog::GetNextDialog() const
{
    return ADinopediaDialog::GetNextDialog();
}

const ADinopediaSpeciesListDialog::ADinoNotes& ADinopediaSpeciesListDialog::GetCurrentNotes()
{
    return s_aDinoNotes[s_iCurNotes];
}

Toshi::TGUITextureSection* ADinopediaSpeciesListDialog::GetCurrentTexture()
{
    return s_aDinoTextures[s_iCurNotes];
}
