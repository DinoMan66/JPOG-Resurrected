// AInstanceNode (SimJP.exe): the link between an animated object and the model instance that shows it.
#ifndef AINSTANCENODE_H
#define AINSTANCENODE_H
#include "TNodeList.h"

namespace Toshi
{
class TGFXFileInstanceObject;
class TResource;
}

struct AModel;

// One placed instance of a model; it sits in the model's list of visible or of free instances.
struct AInstanceNodeModel : public Toshi::TNodeList<AInstanceNodeModel>::TNode
{
#ifndef AINSTANCENODEMODEL_NO_DTOR            // AModelRepos frees the nodes without a destructor
    ~AInstanceNodeModel() {}
#endif

    /* 0x0C */ Toshi::TGFXFileInstanceObject* m_pInstance;
    /* 0x10 */ Toshi::TNodeList<AInstanceNodeModel>* m_pOwnerList;     // name: caller (RemoveInvisibleModel)
};

struct __declspec(dllexport) AInstanceNode
{
public:
    Toshi::TGFXFileInstanceObject* GetInstance()
    {
        return m_pModel->m_pInstance;
    }

    /* 0x00 */ AInstanceNodeModel* m_pModel;
    /* 0x04 */ Toshi::TResource* m_pParentResource;                  // name: caller (InstantiateModel)
    /* 0x08 */ AModel* m_pOwnerModel;                                  // name: caller (RemoveInvisibleModel)

public:
    bool IsVisible();
};

#endif
