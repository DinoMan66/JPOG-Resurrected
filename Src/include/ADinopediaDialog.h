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
    enum DINOPEDIA_TYPE
    {
        DINOPEDIA_TYPE_1 = 1,
        DINOPEDIA_TYPE_2 = 2,
        DINOPEDIA_TYPE_3 = 3,
        DINOPEDIA_TYPE_4 = 4,
        DINOPEDIA_TYPE_5 = 5
    };

    virtual void UpdatePage();
    virtual void PrevPage();
    virtual void NextPage();
    virtual void Reset();
    virtual void HandleRight();
    virtual void HandleLeft();

protected:
    virtual void SetCurDialog(int dialog);
    int GetNumDialogs() const;

private:
    /* 0x60 */ unsigned char m_unk60[0x8];
    /* 0x68 */ int m_iCurDialog;
    /* 0x6C */ int m_iNumDialogs;

public:
    virtual void HandleDown();
    virtual void HandleUp();

public:
    virtual bool OnDeactivate();

public:
    virtual Toshi::TClass const& GetNextDialog() const;

public:
    virtual DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaDialog();
};

#endif
