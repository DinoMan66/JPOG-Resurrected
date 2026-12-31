// AConstants (SimJP.exe): the game wide tuning constants.
#ifndef ACONSTANTS_H
#define ACONSTANTS_H
#include "TObject.h"
#include "TVector.h"

// The names of the constants in Data/Constant.ini, in the order of the three tables of AConstants.
struct AConstantTypes
{
    enum eIntConstants { };
    enum eVector3Constants { };
    enum eFloatConstants { };

    static const char* sm_caszFloatConstantNames[];
    static const char* sm_caszIntConstantNames[];
    static const char* sm_caszVector3ConstantNames[];
};

using Toshi::TClass;
using Toshi::TObject;

class AConstants
{
public:
    static void __stdcall Initialise();

    __declspec(dllexport) static int GetIntConstant(AConstantTypes::eIntConstants constant)
    {
        return m_aIntConstants[constant];
    }
    __declspec(dllexport) static float GetFloatConstant(AConstantTypes::eFloatConstants constant)
    {
        return m_aFloatConstants[constant];
    }

private:
    static float m_aFloatConstants[708];
    static int m_aIntConstants[154];
    static Toshi::TVector3 m_aVector3Constants[42];
    static bool m_bInitialised;

public:
    __declspec(dllexport) static const Toshi::TVector3& __stdcall GetVector3Constant(AConstantTypes::eVector3Constants constant)
    {
        return m_aVector3Constants[constant];
    }

public:
    ~AConstants();

public:
    AConstants();
};

#endif
