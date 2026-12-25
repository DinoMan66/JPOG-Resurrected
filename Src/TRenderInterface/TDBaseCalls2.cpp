// TSequence: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TDBase.h"
#include "TSystem.h"
#include <math.h>

namespace Toshi {

char TDBase::s_BlockNames[BLOCK_NUMOF][5] = {
    "SMSH", "BONE", "KEYF", "SKEY", "ASEQ", "SSET", "MATL", "IAUX", "SKEL", "MSET", "SMPX",
    "IAPX", "ASE1", "SKE1", "KEY1", "QKEY", "ASE2", "SKE2", "PKEY", "PQKE", "MSE2", "PRMS"
};

TDBase::TSequence::~TSequence()                                         // 0x13be0
{
    DeleteData();
}

} // namespace Toshi
