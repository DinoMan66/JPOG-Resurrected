// AParkInfo::Create: the start values and the accessors that the dialogs read the park's figures with.
#include "AParkInfo.h"
#include "AApplication.h"
#include "ABaseAccessor.h"
#include "AGameController.h"
#include "ARootTask.h"
#include "TCString.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;
extern float g_8c4a1c[4];                   // the final weights of the visitor types
extern float g_8c4a2c[4];                   // the weights they start with

void AParkInfo::Create()
{
    m_oMovieFinishedListener.Connect(&g_oTheApp.GetRootTask()->GetGameController()->GetMovieFinishedEmitter(), this, OnMovieFinished, 0);
    for (int i = 0; i < NUM_VISITOR_TYPES; i++)
    {
        m_afVDistWeights[i] = g_8c4a2c[i];
        m_afVDistWeightsFinal[i] = g_8c4a1c[i];
    }
    UpdateVDistFinalWeights();
    ChangeESAT(m_fESAT, false);
    AAccessorTable& table = m_oAccessorTable;
    table.Initialise(0);
    table.AddAccessor(new AAccessor("ParkFee", static_cast<AAccessor::GetFunction>(&AParkInfo::GetParkEntryFee), 0,
                                    static_cast<AAccessor::CanModifyFunction>(&AParkInfo::CanModifyParkEntryFee),
                                    static_cast<AAccessor::SetFunction>(&AParkInfo::ModifyParkEntryFee)));
    table.AddAccessor(new AAccessor("ParkStatus", static_cast<AAccessor::GetFunction>(&AParkInfo::GetParkStatus), 0,
                                    static_cast<AAccessor::CanModifyFunction>(&AParkInfo::CanModifyParkStatus),
                                    static_cast<AAccessor::SetFunction>(&AParkInfo::ModifyParkStatus)));
    table.AddAccessor(new AAccessor("ParkPopulation", static_cast<AAccessor::GetFunction>(&AParkInfo::GetParkPopulation), 0, 0, 0));
    table.AddAccessor(new AAccessor("ParkCapacity", static_cast<AAccessor::GetFunction>(&AParkInfo::GetParkCapacity), 0, 0, 0));
    table.AddAccessor(new AAccessor("ParkDensity", static_cast<AAccessor::GetFunction>(&AParkInfo::GetParkDensity), 0, 0, 0));
    table.AddAccessor(new AAccessor("BreakoutsTotal", static_cast<AAccessor::GetFunction>(&AParkInfo::GetBreakoutsTotal), 0, 0, 0));
    table.AddAccessor(new AAccessor("BreakoutsRecent", static_cast<AAccessor::GetFunction>(&AParkInfo::GetBreakoutsRecent), 0, 0, 0));
    table.AddAccessor(new AAccessor("VisFatalityTotal", static_cast<AAccessor::GetFunction>(&AParkInfo::GetVisFatalityTotal), 0, 0, 0));
    table.AddAccessor(new AAccessor("VisFatalityRecent", static_cast<AAccessor::GetFunction>(&AParkInfo::GetVisFatalityRecent), 0, 0, 0));
    table.AddAccessor(new AAccessor("StaffFatalityTotal", static_cast<AAccessor::GetFunction>(&AParkInfo::GetStaffFatalityTotal), 0, 0, 0));
    table.AddAccessor(new AAccessor("StaffFatalityRecent", static_cast<AAccessor::GetFunction>(&AParkInfo::GetStaffFatalityRecent), 0, 0, 0));
    table.AddAccessor(new AAccessor("SecurityRating", static_cast<AAccessor::GetFunction>(&AParkInfo::GetParkSecurityRating), 0, 0, 0));
    table.AddAccessor(new AIntAccessor("NumWaitingTasksCleaner", static_cast<AIntAccessor::GetFunction>(&AParkInfo::GetNumWaitingTasksCleaner)));
    table.AddAccessor(new AIntAccessor("NumWaitingTasksRanger", static_cast<AIntAccessor::GetFunction>(&AParkInfo::GetNumWaitingTasksRanger)));
    for (int j = 0; j < 3; j++)
    {
        char number[4];
        Toshi::TSystem::StringIntToString(j, number, 10);
        Toshi::TCString name("VisitorThoughtDesc");
        name += number;
        table.AddAccessor(new AIndexedAccessor(name.GetString(0), j, static_cast<AIndexedAccessor::GetFunction>(&AParkInfo::GetTopVisitorThought),
                                               0, 0, 0));
    }
    table.AddAccessor(new AIntAccessor("VisitorNeutralPopulation", static_cast<AIntAccessor::GetFunction>(&AParkInfo::GetVisitorNeutralPopulation)));
    table.AddAccessor(new AAccessor("VisitorNeutralThoughtDesc", static_cast<AAccessor::GetFunction>(&AParkInfo::GetVisitorNeutralThoughtDesc), 0, 0, 0));
    table.AddAccessor(new AFloatAccessor("VisitorNeutralSat", static_cast<AFloatAccessor::GetFunction>(&AParkInfo::GetVisitorNeutralSat)));
    table.AddAccessor(new AFloatAccessor("VisitorNeutralSec", static_cast<AFloatAccessor::GetFunction>(&AParkInfo::GetVisitorNeutralSec)));
    table.AddAccessor(new AFloatAccessor("VisitorNeutralDExp", static_cast<AFloatAccessor::GetFunction>(&AParkInfo::GetVisitorNeutralDExp)));
    table.AddAccessor(new AIntAccessor("VisitorViolentPopulation", static_cast<AIntAccessor::GetFunction>(&AParkInfo::GetVisitorViolentPopulation)));
    table.AddAccessor(new AAccessor("VisitorViolentThoughtDesc", static_cast<AAccessor::GetFunction>(&AParkInfo::GetVisitorViolentThoughtDesc), 0, 0, 0));
    table.AddAccessor(new AFloatAccessor("VisitorViolentSat", static_cast<AFloatAccessor::GetFunction>(&AParkInfo::GetVisitorViolentSat)));
    table.AddAccessor(new AFloatAccessor("VisitorViolentSec", static_cast<AFloatAccessor::GetFunction>(&AParkInfo::GetVisitorViolentSec)));
    table.AddAccessor(new AFloatAccessor("VisitorViolentDExp", static_cast<AFloatAccessor::GetFunction>(&AParkInfo::GetVisitorViolentDExp)));
    table.AddAccessor(new AIntAccessor("VisitorNonViolentPopulation", static_cast<AIntAccessor::GetFunction>(&AParkInfo::GetVisitorNonViolentPopulation)));
    table.AddAccessor(new AAccessor("VisitorNonViolentThoughtDesc", static_cast<AAccessor::GetFunction>(&AParkInfo::GetVisitorNonViolentThoughtDesc), 0, 0, 0));
    table.AddAccessor(new AFloatAccessor("VisitorNonViolentSat", static_cast<AFloatAccessor::GetFunction>(&AParkInfo::GetVisitorNonViolentSat)));
    table.AddAccessor(new AFloatAccessor("VisitorNonViolentSec", static_cast<AFloatAccessor::GetFunction>(&AParkInfo::GetVisitorNonViolentSec)));
    table.AddAccessor(new AFloatAccessor("VisitorNonViolentDExp", static_cast<AFloatAccessor::GetFunction>(&AParkInfo::GetVisitorNonViolentDExp)));
    table.AddAccessor(new AIntAccessor("VisitorEnvironmentalPopulation", static_cast<AIntAccessor::GetFunction>(&AParkInfo::GetVisitorEnvironmentalPopulation)));
    table.AddAccessor(new AAccessor("VisitorEnvironmentalThoughtDesc", static_cast<AAccessor::GetFunction>(&AParkInfo::GetVisitorEnvironmentalThoughtDesc), 0, 0, 0));
    table.AddAccessor(new AFloatAccessor("VisitorEnvironmentalSat", static_cast<AFloatAccessor::GetFunction>(&AParkInfo::GetVisitorEnvironmentalSat)));
    table.AddAccessor(new AFloatAccessor("VisitorEnvironmentalSec", static_cast<AFloatAccessor::GetFunction>(&AParkInfo::GetVisitorEnvironmentalSec)));
    table.AddAccessor(new AFloatAccessor("VisitorEnvironmentalDExp", static_cast<AFloatAccessor::GetFunction>(&AParkInfo::GetVisitorEnvironmentalDExp)));
}
