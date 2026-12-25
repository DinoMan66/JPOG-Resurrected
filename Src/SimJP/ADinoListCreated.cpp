// ADinoList: a dinosaur has come out of a hatchery.
#include "ADinoList.h"
#include "AMusicManager.h"
#include "ASoundManager.h"
#include "TSystem.h"

// The first of a species is announced, and has its own music
// The music for the first dinosaur of a kind: the big names have their own, the others share two by class.
// name: guess (the original has it inlined)
inline void PlayFirstDinosaurMusic(const ADinoInfo& info)
{
    AMusicManager* musicManager = AMusicManager::GetInstance();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AMusic::MUSICID music;
    if (info.m_oTypeName.Compare(pool->Get("trex")) == 0)
    {
        music = static_cast<AMusic::MUSICID>(0x16);
    }
    else if (info.m_oTypeName.Compare(pool->Get("spino")) == 0)
    {
        music = static_cast<AMusic::MUSICID>(0x17);
    }
    else if (info.m_oTypeName.Compare(pool->Get("brach")) == 0)
    {
        if (musicManager->GetCurrentTrack() != static_cast<AMusic::MUSICID>(-1))
        {
            return;
        }
        music = static_cast<AMusic::MUSICID>(1);
    }
    else if (info.GetDinoClass() == static_cast<ADinoConstants::DinoClass>(3) || info.GetDinoClass() == static_cast<ADinoConstants::DinoClass>(2))
    {
        music = static_cast<AMusic::MUSICID>(0x10);
    }
    else
    {
        if (musicManager->GetCurrentTrack() != static_cast<AMusic::MUSICID>(-1))
        {
            return;
        }
        music = static_cast<AMusic::MUSICID>(0xF);
    }
    musicManager->PlayTrack(music, 0x80);
}

void ADinoList::HaveCreatedDinosaur(int index)
{
    m_iDinoPop++;
    ADinoInfo& info = m_aDinoInfo[index];
    m_aiDinoPopForClass[info.GetDinoClass()]++;
    if (!info.m_bBeenInPark)
    {
        ASoundManager::GetInstance()->PlaySound(info.m_iCreationVO);
        PlayFirstDinosaurMusic(info);
    }
    info.IncreasePopulation(1);
}
