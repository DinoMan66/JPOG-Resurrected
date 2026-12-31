// AAwardTrophyEffect (SimJP.exe): the effect of winning a trophy.
#ifndef AAWARDTROPHYEFFECT_H
#define AAWARDTROPHYEFFECT_H
#include "TObject.h"
#include "TNodeList.h"

class AAwardItem;

using Toshi::TClass;
using Toshi::TObject;

class AAwardItem;
class AAwardManager;
namespace Toshi
{
class TGUITextureSection;
}
class PPropertyValue;

class AAwardEffect : public Toshi::TObject, public Toshi::TNodeList<AAwardEffect>::TNode
{
    TOSHI_DECLARE_CLASS(AAwardEffect)

public:
    __declspec(dllexport) AAwardEffect() {}
    __declspec(dllexport) virtual ~AAwardEffect() {}
    virtual void OnReceive(AAwardItem* item) = 0;
    virtual void OnRetract(AAwardItem* item) = 0;
};

class AAwardTrophyEffect : public AAwardEffect
{
    TOSHI_DECLARE_CLASS(AAwardTrophyEffect)

public:
    __declspec(dllexport) AAwardTrophyEffect() {}

public:
    virtual ~AAwardTrophyEffect();
    static AAwardEffect* __stdcall Create(const PPropertyValue* value, AAwardItem* item, AAwardManager* manager);

private:
    /* 0x10 */ Toshi::TGUITextureSection* m_pIcon;     // name: guess (Create looks the "icon" property up)

    // virtual functions in the original vtable order
public:
    virtual void OnReceive(AAwardItem* item);
    virtual void OnRetract(AAwardItem* item);
};

#endif
