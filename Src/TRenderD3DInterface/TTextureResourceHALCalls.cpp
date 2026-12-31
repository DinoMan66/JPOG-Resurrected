// TTextureResourceHAL: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TTextureResourceHAL.h"

namespace Toshi {

// Fills the texture from the data that CreateEx was given.  The formats are named after the functions they lead to.
bool TTextureResourceHAL::CreateFromFormat()
{
    bool created = false;
    unsigned int mipLevels = (m_unk58 & 1) ? 0 : m_unk54;
    switch (m_unk5C)
    {
    case 1:
        created = CreateFromMemory8888(m_unk4C, m_unk50, mipLevels, m_pData);
        break;
    case 2:
        created = CreateFromMemory888(m_unk4C, m_unk50, mipLevels, m_pData);
        break;
    case 3:
        created = CreateFromMemory5551(m_unk4C, m_unk50, mipLevels, m_pData);
        break;
    case 4:
        created = CreateFromMemoryDDS(m_unk4C, m_unk50, mipLevels, m_pData);
        break;
    case 5:
        created = CreateFromMemory4444(m_unk4C, m_unk50, mipLevels, m_pData);
        break;
    }
    return created;
}

} // namespace Toshi
