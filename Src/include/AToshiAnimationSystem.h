// AToshiAnimationSystem (SimJP.exe): the animation system built on the Toshi model code.
#ifndef ATOSHIANIMATIONSYSTEM_H
#define ATOSHIANIMATIONSYSTEM_H
#include "TVector.h"
#include "TObject.h"

namespace Toshi
{
class TBoneObject;
}
class AModelRepos;
struct AModel;

using Toshi::TClass;
using Toshi::TObject;

class AToshiAnimationSystem : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AToshiAnimationSystem)

public:
    virtual AModelRepos* GetModelRepos();
    virtual const Toshi::TVector3& GetRootNodeRotOffset(AModel* model);
    virtual const Toshi::TVector3& GetRootNodeOffset(AModel* model);
    virtual void OnDeactivate();
    virtual void OnActivate();
    virtual bool UnloadModel(const AModel* model);

private:
    virtual void UpdateParentBoneTransform(Toshi::TBoneObject* boneObject);

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ AModelRepos* m_pModelRepos;
};

#endif
