// ATreeManager (SimJP.exe): the park's trees.
#ifndef ATREEMANAGER_H
#define ATREEMANAGER_H
#include "TObject.h"

namespace Toshi
{
template <class T>
class TQList;
class TLightingNode;
}

extern Toshi::TLightingNode* g_85027c;

using Toshi::TClass;
using Toshi::TObject;

class ATreeManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ATreeManager)

public:
    class ATreeNode;

    virtual void OnActivate();
    static Toshi::TLightingNode* GetLightingNode();

private:
    void FillType2Cache(unsigned int first, unsigned short a, unsigned short b);
    void RenderCollisionBoxes(int a, int b, int c, int d);
    void SetAllVisibleTo(Toshi::TQList<ATreeNode>* list, unsigned int count, bool visible);
    void CheckVis(Toshi::TQList<ATreeNode>* list, unsigned int a, unsigned int b);
    void ResetVisibleTrees();
};

#endif
