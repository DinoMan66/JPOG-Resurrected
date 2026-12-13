// ADinopediaSpeciesListDialog (SimJP.exe): the dinopedia page that lists the species.
#ifndef ADINOPEDIASPECIESLISTDIALOG_H
#define ADINOPEDIASPECIESLISTDIALOG_H
#include "ADinopediaDialog.h"

namespace Toshi
{
class TClass;
}

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi
{
    class TGUITextureSection;
}

class ADinopediaSpeciesListDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaSpeciesListDialog)

public:
    struct ADinoNotes
    {
        unsigned char m_unk00[0x2C];
    };


    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;
    static void SetCurrentNotes(int species);
    static void UnloadNotes();
    static const ADinoNotes& GetCurrentNotes();
    static Toshi::TGUITextureSection* GetCurrentTexture();

private:
    static int s_iCurNotes;
    static ADinoNotes s_aDinoNotes[];
    static Toshi::TGUITextureSection* s_aDinoTextures[];

public:
    virtual Toshi::TClass const& GetNextDialog() const;
};

#endif
