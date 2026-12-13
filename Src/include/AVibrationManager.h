// AVibrationManager (SimJP.exe): the manager of controller vibration.
#ifndef AVIBRATIONMANAGER_H
#define AVIBRATIONMANAGER_H
#include "TObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class AVibrationManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AVibrationManager)

public:
    static AVibrationManager* ms_pVibrationManager;

    static AVibrationManager* GetVibrationManager();
    void SetFeelerPosition(const Toshi::TVector4& position);

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ Toshi::TVector4 m_oFeelerPosition;
};

#endif
