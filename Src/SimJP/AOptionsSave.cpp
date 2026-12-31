#include "AOptions.h"
#include "PPropertyWriter.h"
#include "TCString.h"

AOptions::Result AOptions::SaveOptions(int unk1, int unk2, const Toshi::TCString& directory, const Toshi::TCString& name)
{
    PPropertyWriter writer;
    writer.PrintUnsignedAsHex(false);
    {
        Toshi::TCString fileName;
        fileName.Format("%s/%s.ini", directory.GetString(0), name.GetString(0));
        if (writer.Open(Toshi::TWString(fileName)) == false)
        {
            return static_cast<Result>(2);
        }
    }
    if (writer.PutPropertyBlock(m_pProperties) != true)
    {
        return static_cast<Result>(2);
    }
    writer.Close();
    m_iAutoSaveState = 2;
    return static_cast<Result>(0);
}
