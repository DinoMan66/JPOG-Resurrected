// AScriptMoveManager (SimJP.exe): the manager of the scripted camera moves.
#ifndef ASCRIPTMOVEMANAGER_H
#define ASCRIPTMOVEMANAGER_H
#include "TObject.h"

namespace ACameraMove
{
    class Transition;
}

using Toshi::TClass;
using Toshi::TObject;

class AScriptMoveManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AScriptMoveManager)

public:
    ACameraMove::Transition* GetTransition(const int& index);
    void AddTransition(ACameraMove::Transition* transition);

private:
    /* 0x04 */ unsigned char m_unk04[0x4];
    /* 0x08 */ int m_iNumTransitions;
    /* 0x0C */ int m_unk0C;
    /* 0x10 */ ACameraMove::Transition** m_ppTransitions;

public:
    int GetNumTransitions() const;

public:
    void ClearTransitions();
};

#endif
