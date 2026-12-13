// AOptions (SimJP.exe): the player's settings.
#ifndef AOPTIONS_H
#define AOPTIONS_H
#include "TObject.h"

class PProperties;

using Toshi::TClass;
using Toshi::TObject;

class AOptionChangeEvent
{
};

class AOptionLoadEvent
{
};

class AOptions : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AOptions)

public:

    int GetAutoSaveState() const;
    void SetAutoSaveState(int state);
    PProperties* GetCurrentProperties();
    Toshi::TEmitter<AOptions, AOptionChangeEvent>* GetOptionChangeEmitter();
    Toshi::TEmitter<AOptions, AOptionLoadEvent>* GetOptionLoadEmitter();

private:
    /* 0x04 */ Toshi::TEmitter<AOptions, AOptionLoadEvent> m_oOptionLoadEmitter;
    /* 0x10 */ Toshi::TEmitter<AOptions, AOptionChangeEvent> m_oOptionChangeEmitter;
    /* 0x1C */ int m_iAutoSaveState;
    /* 0x20 */ unsigned char m_unk20[0x4];
    /* 0x24 */ PProperties* m_pCurrentProperties;

public:
    static AOptions* __stdcall GetOptions();
};

#endif
