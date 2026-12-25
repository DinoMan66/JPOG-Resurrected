// AWallManager: saving and loading.
#include "AWallManager.h"
#include "ASaveData.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "TFile.h"
#include "TCString.h"

bool AWallManager::Serialise(ASaveData& data)
{
    Toshi::TCString name("wall");
    Toshi::TFile* file = data.CreateBinarySubFile(name);
    if (file == 0)
    {
        return false;
    }
    WriteSaveData(file);
    data.AddSaveSize(file);
    Toshi::TFile::Destroy(file);
    return true;
}

bool AWallManager::Deserialise(ASaveData& data)
{
    DestroyAllUnits();
    Toshi::TCString name("wall");
    Toshi::TFile* file = data.OpenBinarySubFile(name);
    SetRenderBufDirty(0, 0, AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeX(), AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeZ());
    if (file == 0)
    {
        return false;
    }
    if (file->GetSize() > 0)
    {
        if (data.GetClassVersionMajor(ASaveData::m_sClass) > 0 && data.GetClassVersionMinor(ASaveData::m_sClass) > 0)
        {
            ReadSaveDataV11(file);
        }
        else
        {
            ReadSaveData(file);
        }
    }
    Toshi::TFile::Destroy(file);
    return true;
}
