// AFunctionMap (SimJP.exe): one behaviour function of the units, found by its name.
#ifndef AFUNCTIONMAP_H
#define AFUNCTIONMAP_H
#include "AActiveUnit.h"
#include "TCString.h"
#include "TNodeList.h"

struct __declspec(dllexport) AFnPtrWrapper
{
    AParam (AActiveUnit::*m_pFunction)(const AParams& params);
};

struct __declspec(dllexport) AFunctionMap : public Toshi::TNodeList<AFunctionMap>::TNode
{
    AFunctionMap()
    {
    }
    ~AFunctionMap()
    {
    }

    /* 0x0C */ Toshi::TCString m_sName;
    /* 0x18 */ AFnPtrWrapper m_oFunction;
    /* 0x20 */ int (__stdcall *m_pConvert)(const char* name);       // turns a text argument into a number, or null
};

#endif
