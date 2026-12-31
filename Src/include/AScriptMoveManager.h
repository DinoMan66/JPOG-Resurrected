// AScriptMoveManager (SimJP.exe): the manager of the scripted camera moves.
#ifndef ASCRIPTMOVEMANAGER_H
#define ASCRIPTMOVEMANAGER_H
#include "TArray.h"
#include "TObject.h"

namespace ACameraMove
{
    class Transition;
}

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;

class AScriptMoveManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AScriptMoveManager)

public:
    virtual ~AScriptMoveManager();

public:
    AScriptMoveManager();
    ACameraMove::Transition* GetTransition(const int& index);
    void AddTransition(ACameraMove::Transition* transition);
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

private:
    /* 0x04 */ Toshi::TArray<ACameraMove::Transition*> m_oTransitions;

public:
    int GetNumTransitions() const;

public:
    void ClearTransitions();
};

#endif
