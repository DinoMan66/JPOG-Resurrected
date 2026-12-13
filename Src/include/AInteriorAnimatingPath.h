// AInteriorAnimatingPath (SimJP.exe): an interior path that plays an animation.
#ifndef AINTERIORANIMATINGPATH_H
#define AINTERIORANIMATINGPATH_H
#include "TObject.h"
#include "AInteriorPath.h"

class AUnit;
using Toshi::TClass;
using Toshi::TObject;

class AInteriorAnimatingPath : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AInteriorAnimatingPath)

protected:
    virtual void UnitDequeue(AUnit& unit, AInteriorPath::AUserData& data);
    virtual void UnitEnqueue(AUnit& unit, AInteriorPath::AUserData& data);

public:
    enum UserState
    {
        USERSTATE_FORCE_DWORD = 0x7FFFFFFF
    };
    
private:
    UserState GetUserState(AInteriorPath::AUserData& data);
public:
};

#endif
