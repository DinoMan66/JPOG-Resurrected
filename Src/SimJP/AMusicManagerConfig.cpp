// AMusicManager: the settings of the tracks come from a property file.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AMusicManager.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TSystem.h"

// The file has one Music section for each track, in the order of the tracks
bool AMusicManager::LoadMusicConfig(const char* fileName)
{
    PPropertyReader reader;
    PProperties properties;
    if (!reader.Load(Toshi::TCString(fileName), properties))
    {
        return false;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString musicName = pool->Get("Music");
    Toshi::TPCString fileNameName = pool->Get("filename");
    Toshi::TPCString typeName = pool->Get("type");
    Toshi::TPCString volumeName = pool->Get("volume");
    Toshi::TPCString priorityName = pool->Get("priority");
    Toshi::TPCString flagsName = pool->Get("flags");
    int track = 0;
    for (Toshi::TQList<PProperties::PProperty>::Iterator it = properties.Begin(); it != properties.End(); ++it)
    {
        AMusicAttrib& attributes = s_aMusicAttribs[track];
        if (it->GetName() == musicName)
        {
            const PProperties* section = it->GetValue()->GetProperties();
            const PPropertyValue* value = section->GetProperty(fileNameName);
            if (value)
            {
                attributes.m_oFileName = value->GetTPCString();
            }
            value = section->GetProperty(typeName);
            if (value)
            {
                attributes.m_unk04 = value->GetInteger();
            }
            value = section->GetProperty(volumeName);
            if (value)
            {
                if (value->GetType() == PPropertyValue::TYPE_FLOAT)
                {
                    attributes.m_ucVolume = static_cast<unsigned char>(value->GetFloat() * 255.0f);
                }
                else if (value->GetType() == PPropertyValue::TYPE_INT)
                {
                    attributes.m_ucVolume = static_cast<unsigned char>(value->GetInteger() * 255.0f);
                }
                attributes.m_ucVolume = static_cast<unsigned char>(attributes.m_ucVolume * 0.5f);
            }
            value = section->GetProperty(priorityName);
            if (value)
            {
                attributes.m_ucPriority = static_cast<unsigned char>(value->GetInteger());
            }
            value = section->GetProperty(flagsName);
            if (value)
            {
                if (value->GetType() == PPropertyValue::TYPE_UINT32)
                {
                    attributes.m_uiFlags = value->GetUINT32();
                }
                else if (value->GetType() == PPropertyValue::TYPE_INT)
                {
                    attributes.m_uiFlags = value->GetInteger();
                }
            }
        }
        track++;
    }
    return true;
}
