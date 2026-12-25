// ADinopediaDialog (SimJP.exe): a page of the dinopedia.
#ifndef ADINOPEDIADIALOG_H
#define ADINOPEDIADIALOG_H
#include "AFullScreenDialog.h"

namespace Toshi
{
class TClass;
}

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaDialog : public AFullScreenDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaDialog)

public:
    ADinopediaDialog();
    ADinopediaDialog(const char* name);

public:
    enum DINOPEDIA_TYPE
    {
        DINOPEDIA_TYPE_1 = 1,
        DINOPEDIA_TYPE_2 = 2,
        DINOPEDIA_TYPE_3 = 3,
        DINOPEDIA_TYPE_4 = 4,
        DINOPEDIA_TYPE_5 = 5
    };

    // Virtual slots 17 to 27 in the original order
    virtual DINOPEDIA_TYPE GetType() const;
    virtual Toshi::TClass const& GetNextDialog() const;
    virtual void Reset();
    virtual void HandleUp();
    virtual void HandleDown();
    virtual void HandleLeft();
    virtual void HandleRight();
    virtual void NextPage();
    virtual void PrevPage();
    virtual void UpdatePage();

protected:
    virtual void SetCurDialog(int dialog);
    int GetNumDialogs() const;

protected:
    /* 0x68 */ int m_iCurDialog;
    /* 0x6C */ int m_iNumDialogs;

public:
    virtual bool OnDeactivate();
    virtual bool OnActivate();
    virtual bool OnUpdate(float deltaTime);

public:
    virtual ~ADinopediaDialog();

protected:
    /* 0x70 */ const Toshi::TClass** m_apDialogClasses;    // the class of each page, m_iNumDialogs of them
};

#endif
