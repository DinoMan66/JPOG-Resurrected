// AFlockManager: keeps the flocks of dinosaurs.
#include "AFlockManager.h"
#include "AFlock.h"
#include "ASaveData.h"
#include "TNewDelete.h"

// The constructor and destructor are in AFlockManagerConstructor.cpp: ICC would inline a same-file constructor into the factories.
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFlockManager)

bool AFlockManager::GetRenderDebugData()
{
    return m_bRenderDebugData;
}

void AFlockManager::SetRenderDebugData(bool render)
{
    m_bRenderDebugData = render;
}

bool AFlockManager::Create()
{
    return true;
}

bool AFlockManager::JoinFlock(AFlock* flock, unsigned int uid)
{
    return flock->AddUnitInternal(uid);
}

AFlock* AFlockManager::CreateFlock()
{
    AFlock* flock = new AFlock;
    m_oFlocks.InsertTail(flock);
    return flock;
}

bool AFlockManager::Serialise(ASaveData& data)
{
    data.StartSubSection("Flocks");
    data.PutValue("NumFlocks", m_oFlocks.Count());
    Toshi::TNodeList<AFlock>::Iterator end(m_oFlocks.End());
    for (Toshi::TNodeList<AFlock>::Iterator it(m_oFlocks.Begin()); it != end; ++it)
        it->Serialise(data);
    data.EndSubSection("Flocks");
    return true;
}

bool AFlockManager::Deserialise(ASaveData& data)
{
    data.StartSubSection("Flocks");
    int numFlocks;
    data.GetValue("NumFlocks", numFlocks);
    for (int i = 0; i < numFlocks; i++)
        CreateFlock()->Deserialise(data);
    data.EndSubSection("Flocks");
    return true;
}

void AFlockManager::Update(float deltaTime)
{
    Toshi::TNodeList<AFlock>::Iterator end(m_oFlocks.End());
    for (Toshi::TNodeList<AFlock>::Iterator it(m_oFlocks.Begin()); it != end; ++it)
        it->CalcFlockGroupParams();
}

void AFlockManager::RenderDebugData()
{
    if (m_bRenderDebugData)
    {
        Toshi::TNodeList<AFlock>::Iterator end(m_oFlocks.End());
        for (Toshi::TNodeList<AFlock>::Iterator it(m_oFlocks.Begin()); it != end; ++it)
            it->RenderDebugData();
    }
}

bool AFlockManager::LeaveFlock(AFlock* flock, unsigned int uid)
{
    flock->RemoveUnitInternal(uid);
    if (flock->GetFlockSize() == 1)
    {
        delete m_oFlocks.Remove(flock);
        return true;
    }
    return false;
}

bool AFlockManager::MergeFlocks(AFlock* flock, AFlock* other)
{
    flock->AddFlock(other);
    if (other->GetFlockSize() == 0)
    {
        delete m_oFlocks.Remove(other);
        return true;
    }
    return false;
}
