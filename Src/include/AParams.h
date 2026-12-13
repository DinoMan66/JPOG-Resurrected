// AParams (SimJP.exe): the list of values passed to a script action.
#ifndef APARAMS_H
#define APARAMS_H
#include "TObject.h"
#include "AParam.h"

using Toshi::TClass;
using Toshi::TObject;

class AParams : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParams)

public:
    __declspec(dllexport) int NumParams() const
    {
        return m_iNumParams;
    }
    __declspec(dllexport) const AParam& GetParam(int index) const
    {
        return m_pParams[index];
    }
    AParam& Param(int index);
    void SetParam(int index, const AParam& param);

private:
    /* 0x04 */ int m_iNumParams;
    /* 0x08 */ AParam* m_pParams;
};

#endif
