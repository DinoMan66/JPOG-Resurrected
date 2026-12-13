// ALoadSaveState (SimJP.exe): the load and save screen.
#ifndef ALOADSAVESTATE_H
#define ALOADSAVESTATE_H
#include "TObject.h"

namespace Toshi
{
class TLString;
}

using Toshi::TClass;
using Toshi::TObject;

class ALoadSaveState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ALoadSaveState)

protected:
    virtual void UpdateInfoPanel(const Toshi::TLString& text);
    virtual int RefreshGameList();
    void ClearMode(unsigned int mode);
    void SetMode(unsigned int mode);
    unsigned int GetMode();

private:
    /* 0x04 */ unsigned char m_unk04[0x84];
    /* 0x88 */ unsigned int m_uiMode;

public:
    virtual void OnRemoval();
};

#endif
