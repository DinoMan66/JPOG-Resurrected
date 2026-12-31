// AFossilHuntGround: which fossils the dig sites of a ground hold. Apart from the functions it calls out of line.
#include "TNewDelete.h"
#include "AFossilHuntGround.h"
#include "ADNAManager.h"
#include "ADinoInfo.h"
#include "ADinoList.h"
#include "AFossilHuntDigSite.h"
#include "AParkManager.h"
#include "ARandVector.h"
#include "TMath.h"

extern int g_8c5530;            // names: caller (AssignDinosaursToDigSites): how much there is of a dinosaur with one star or none
extern int g_8c5534;            // two stars
extern int g_8c5538;
extern int g_8c553c;
extern int g_8c5540;            // five stars
extern int g_8c5544;            // the most that goes to a site at once

// Shares out the fossils of every dinosaur, and the gold at last, over the sites at random
void AFossilHuntGround::AssignDinosaursToDigSites()
{
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    int numDinos = m_aChosenDinos.Count();
    int candidateCount = m_unk54.Count();
    for (int i = 0; i < candidateCount; i++)
    {
        if (dinoList->GetDinoInfo(m_unk54[i])->m_uiSelectedSet)
        {
            m_aChosenDinos.Add(m_unk54[i]);
        }
    }

    ARandVector<int> choice(m_oDigSites.Count());
    int largestShare = g_8c5544;
    int amounts[6] = { g_8c5530, g_8c5530, g_8c5534, g_8c5538, g_8c553c, g_8c5540 };
    m_aOptionalDinos.Clear();
    int contentCount = m_aChosenDinos.Count();
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator startIt = m_oDigSites.Begin(); startIt != m_oDigSites.End(); ++startIt)
    {
        static_cast<AFossilHuntDigSite*>(startIt.Get())->StartAssignContent(contentCount);
    }
    for (int content = 0; content <= numDinos; content++)
    {
        int remaining;
        if (content < numDinos)
        {
            remaining = amounts[dinoList->GetDinoInfo(m_aChosenDinos[content])->m_uiRating];
        }
        else
        {
            remaining = m_unk78;
        }
        while (remaining > 0)
        {
            choice.Clear();
            for (Toshi::TNodeList<AFossilHuntRegion>::Iterator weightIt = m_oDigSites.Begin(); weightIt != m_oDigSites.End(); ++weightIt)
            {
                choice.Add(1);
            }
            int siteIndex = choice.f4c93f0();
            Toshi::TNodeList<AFossilHuntRegion>::Iterator siteIt = m_oDigSites.Begin();
            for (int site = 0; site < siteIndex; site++)
            {
                ++siteIt;
            }
            int share = Toshi::TMath::Min(remaining, largestShare);
            if (content < numDinos)
            {
                static_cast<AFossilHuntDigSite*>(siteIt.Get())->AssignContent(content, share);
            }
            else
            {
                static_cast<AFossilHuntDigSite*>(siteIt.Get())->AssignGold(share);
            }
            remaining -= share;
        }
    }
    for (Toshi::TNodeList<AFossilHuntRegion>::Iterator endIt = m_oDigSites.Begin(); endIt != m_oDigSites.End(); ++endIt)
    {
        static_cast<AFossilHuntDigSite*>(endIt.Get())->EndAssignContent();
    }
}
