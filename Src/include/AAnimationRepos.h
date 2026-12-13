// AAnimationRepos (SimJP.exe): the store of the animations.
#ifndef AANIMATIONREPOS_H
#define AANIMATIONREPOS_H
#include "TObject.h"

struct AAnimationReposInitData;

using Toshi::TClass;
using Toshi::TObject;

class AAnimationRepos : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAnimationRepos)

public:
    bool Create(const AAnimationReposInitData& data);
};

#endif
