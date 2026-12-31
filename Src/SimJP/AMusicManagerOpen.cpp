// AMusicManager::OpenStream: the music files are .ogg files in Data\Music on the local file system.
#include <string.h>
#include "AMusicManager.h"
#include "ASoundManager.h"
#include "FMODSound.h"
#include "TFile.h"
#include "TNullFile.h"

extern const char* g_842280;    // ".ogg"

// A track loops when the caller asks for it or when its settings say so; the manager counts the streams it opened
FSOUND_STREAM* AMusicManager::OpenStream(int track, bool loop, bool)
{
    unsigned int mode = 0x80000;
    if (loop == true || (s_aMusicAttribs[track].m_uiFlags & 2) != 0)
    {
        mode = 0x80002;
        m_uiFlags |= 0x100;
    }
    Toshi::TFileSystem* fileSystem = Toshi::TFileManager::GetFileManager()->FindFileSystem(Toshi::TCString("local"));
    char* buffer = ASoundManager::GetStringBuffer();
    buffer[0] = '\0';
    strcat(buffer, fileSystem->GetPrefix().GetString(0));
    strcat(buffer, "\\");
    strcat(buffer, "Data\\Music\\");
    strcat(buffer, s_aMusicAttribs[track].m_oFileName.GetCString().GetString(0));
    strcat(buffer, g_842280);
    FSOUND_STREAM* stream = FSOUND_Stream_OpenFile(buffer, mode, 0);
    if (stream != 0)
    {
        m_unk5C++;
    }
    return stream;
}
