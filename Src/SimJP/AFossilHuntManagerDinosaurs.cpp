// AFossilHuntManager: which dinosaurs the hunting grounds hold in this game. Apart from the functions it calls out of line.
#include "AFossilHuntManager.h"
#include "AApplication.h"
#include "ADNAManager.h"
#include "ADinoInfo.h"
#include "ADinoList.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntGroundSet.h"
#include "AMissionController.h"
#include "AParkManager.h"
#include "ARandVector.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

// The dinosaurs that a ground always has come first; then every ground gets an optional one in turn, until there are enough
void AFossilHuntManager::AssignDinosaurs()
{
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    ARandVector<int> choice(32);
    int numDinos = 0;
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator it = m_oHuntGrounds.Begin(); it != m_oHuntGrounds.End(); ++it)
    {
        AFossilHuntGround* ground = static_cast<AFossilHuntGround*>(it.Get());
        if (!ground->IsLinkedToGroundSet())
        {
            Toshi::TArray<int>& chosenDinos = ground->GetChosenDinos();
            int chosenCount = chosenDinos.Count();
            for (int i = 0; i < chosenCount; i++)
            {
                const_cast<ADinoInfo*>(dinoList->GetDinoInfo(chosenDinos[i]))->PutInSelectedSet();
                numDinos++;
            }
        }
    }
    bool added = true;
    while ((numDinos < m_iMaxDinos || m_iMaxDinos == -1) && added)
    {
        added = false;
        for (Toshi::TNodeList<AFossilHuntRegion>::Iterator optionalIt = m_oHuntGrounds.Begin(); optionalIt != m_oHuntGrounds.End(); ++optionalIt)
        {
            AFossilHuntGround* ground = static_cast<AFossilHuntGround*>(optionalIt.Get());
            if (!ground->IsLinkedToGroundSet())
            {
                Toshi::TArray<int>& optionalDinos = ground->GetOptionalDinos();
                choice.Clear();
                int optionalCount = optionalDinos.Count();
                for (int i = 0; i < optionalCount; i++)
                {
                    choice.Add(1);
                }
                if (choice.GetTotal() != 0)
                {
                    added = true;
                    int index = choice.f4c93f0();
                    const_cast<ADinoInfo*>(dinoList->GetDinoInfo(optionalDinos[index]))->PutInSelectedSet();
                    ground->AssignOptionalDinosaur(index);
                    numDinos++;
                }
            }
        }
    }

    bool giveInitialSites = g_oTheApp.GetRootTask()->GetMissionController()->GetMissionIndex() == 0
        && !AParkManager::GetParkManager()->SaveAsMission();
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator digIt = m_oHuntGrounds.Begin(); digIt != m_oHuntGrounds.End(); ++digIt)
    {
        static_cast<AFossilHuntGround*>(digIt.Get())->AssignDinosaursToDigSites();
    }
    if (giveInitialSites)
    {
        for (Toshi::TNodeList<AFossilHuntGroundSet>::Iterator setIt = m_oGroundSets.Begin(); setIt != m_oGroundSets.End(); ++setIt)
        {
            setIt->GiveInitialSite();
        }
    }
    if (m_bAlwaysHave5Star)
    {
        int numTypes = dinoList->GetNumDinoTypes();
        for (int type = 0; type < numTypes; type++)
        {
            ADinoInfo* info = const_cast<ADinoInfo*>(dinoList->GetDinoInfo(type));
            if (info->m_uiRating == 5)
            {
                info->PutInSelectedSet();
            }
        }
    }
    if (g_oTheApp.GetRootTask()->GetMissionController()->IsMissionSiteB(-1) || AParkManager::GetParkManager()->SaveAsMission())
    {
        dinoList->CheatGiveValidFullDNA();
        for (Toshi::TNodeList<AFossilHuntGroundSet>::Iterator openIt = m_oGroundSets.Begin(); openIt != m_oGroundSets.End(); ++openIt)
        {
            openIt->ForceStatusOpen();
        }
    }
    else
    {
        AParkManager::GetDNAManager()->GetDinoList()->AddInitialDNA();
    }
}
