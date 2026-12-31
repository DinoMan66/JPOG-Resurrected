// AMissionFnMap (SimJP.exe): one script function of the missions, found by its name.
#ifndef AMISSIONFNMAP_H
#define AMISSIONFNMAP_H
#include "AMission.h"
#include "TCString.h"
#include "TNodeList.h"

struct __declspec(dllexport) AMissionFnPtrWrapper
{
    AParam (AMission::*m_pFunction)(const AParams& params, AParams& result);
};

struct __declspec(dllexport) AMissionFnMap : public Toshi::TNodeList<AMissionFnMap>::TNode
{
    AMissionFnMap()
    {
    }

    /* 0x0C */ Toshi::TCString m_sName;
    /* 0x18 */ AMissionFnPtrWrapper m_oFunction;
};

#endif
