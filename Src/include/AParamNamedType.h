// AParamNamedType (SimJP.exe): the name, type and default value of a parameter.
#ifndef APARAMNAMEDTYPE_H
#define APARAMNAMEDTYPE_H
#include "AParam.h"
#include "TPString.h"

class AParamNamedType
{
public:
    const AParam& GetDefaultParam() const;
    const Toshi::TPCString& GetNamePString() const;
    AParamType GetType() const;
    virtual void AccessSet(class AAutoLoadingData& data, AParam& param, const AParam& value);
    virtual void AccessGet(const class AAutoLoadingData& data, const AParam& param, AParam& value);
    virtual void AccessCanModify(const class AAutoLoadingData& data, const AParam& param, bool& canRead,
                                 bool& canWrite);
    const Toshi::TCString& GetName() const;

private:
    /* 0x04 */ AParam m_oDefaultParam;
    /* 0x0C */ Toshi::TPCString m_oName;
};

#endif
