// AInteriorPathData::Create: reads a path of a building's interior network from the unit's properties.
// Apart from the functions it calls out of line (TU-split rule, MATCHING_NOTES).
// This file calls the TPCString assignment out of line
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AInteriorPath.h"
#include "ABuildingAnimation.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"
#include "TCString.h"
#include "TPString.h"
#include "TSystem.h"

void AInteriorPathData::Create(AUnitBuilding& building, const PProperties* properties, int network, AInteriorNetworkNames::NetworkTypes type,
                               int path, int count)
{
    static AInteriorNetworkNames s_oNetworkNames;
    m_cNetworkIndex = network;
    m_iPathIndex = path;

    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static const Toshi::TPCString s_oName = pool->Get("Name");
    static const Toshi::TPCString s_oPathHookName = pool->Get("PathHookName");
    static const Toshi::TPCString s_oPathHookNum = pool->Get("PathHookNum");
    static const Toshi::TPCString s_oPathHook = pool->Get("PathHook");
    static const Toshi::TPCString s_aPathHooks[NUM_PATH_HOOKS] = { pool->Get("PathHook1"),
                                                               pool->Get("PathHook2"),
                                                               pool->Get("PathHook3"),
                                                               pool->Get("PathHook4"),
                                                               pool->Get("PathHook5"),
                                                               pool->Get("PathHook6"),
                                                               pool->Get("PathHook7"),
                                                               pool->Get("PathHook8") };
    static const Toshi::TPCString s_oMaxUsers = pool->Get("MaxUsers");
    static const Toshi::TPCString s_oFromExit = pool->Get("FromExit");
    static const Toshi::TPCString s_oToExit = pool->Get("ToExit");
    static const Toshi::TPCString s_oAnim = pool->Get("Anim");
    static const Toshi::TPCString s_oFlags = pool->Get("Flags");
    static const Toshi::TPCString s_oToPath = pool->Get("ToPath");
    static const Toshi::TPCString s_oToLinkedBuildingPath = pool->Get("ToLinkedBuildingPath");
    static const Toshi::TPCString s_oAnimCode = pool->Get("AnimCode");
    static const Toshi::TPCString s_oCountRefPath = pool->Get("CountRefPath");
    static const Toshi::TPCString s_oSpacedDelta = pool->Get("SpacedDelta");
    static Toshi::TPCString s_aFlagNames[NUM_PATH_FLAGS];
    static bool s_bFlagNamesSet = false;
    if (!s_bFlagNamesSet)
    {
        for (int name = 0; name < NUM_PATH_FLAGS; name++)
        {
            s_aFlagNames[name] = pool->Get(sm_szInteriorFlagNames[name]);
        }
        s_bFlagNamesSet = true;
    }

    // The animation has a name of its own, or one made of the kind of the network and the number of the path
    Toshi::TPCString value;
    Toshi::TCString animationName;
    if (AUnitFactoryUnitType::GetUnitAttribute(value, s_oName, properties) == true)
    {
        animationName = static_cast<const char*>(value.GetCString());
    }
    else if (type != 0)
    {
        if (count == 1)
        {
            animationName.Format("Path_%s", s_oNetworkNames.GetName(type));
        }
        else
        {
            animationName.Format("Path_%s%i", s_oNetworkNames.GetName(type), path + 1);
        }
    }
    if (!animationName.IsEmpty())
    {
        value = Toshi::TPCString();
        if (!AUnitFactoryUnitType::GetUnitAttribute(value, s_oPathHookName, properties))
        {
            int hook = 0;
            AUnitFactoryUnitType::GetUnitAttribute(hook, s_oPathHookNum, properties);
            if (hook == 0)
            {
                value = s_oPathHook;
            }
            else
            {
                value = s_aPathHooks[hook - 1];
            }
        }
        SetAnimation(building, animationName, value.GetCString());
    }

    int number;
    if (AUnitFactoryUnitType::GetUnitAttribute(number, s_oMaxUsers, properties))
    {
        m_ucMaxUsers = number;
    }
    if (AUnitFactoryUnitType::GetUnitAttribute(number, s_oFlags, properties))
    {
        m_usFlags = number;
    }
    for (int flag = 0; flag < NUM_PATH_FLAGS; flag++)
    {
        number = 0;
        if (AUnitFactoryUnitType::GetUnitAttribute(number, s_aFlagNames[flag], properties) && number > 0)
        {
            m_usFlags |= 1 << flag;
        }
    }

    // One path that follows, or a list of them
    value = Toshi::TPCString();
    int nextPath = -1;
    AUnitFactoryUnitType::GetUnitAttribute(nextPath, s_oToPath, properties);
    AUnitFactoryUnitType::GetUnitAttribute(value, s_oToPath, properties);
    if (value.GetCString().IsEmpty())
    {
        if (nextPath >= 0)
        {
            m_acNextPaths[m_cNumNextPaths] = nextPath;
            m_cNumNextPaths++;
        }
    }
    else
    {
        char pathList[128];
        pathList[0] = 0;
        Toshi::TSystem::StringCopy(pathList, value.GetCString().GetString(0), -1);
        SetNextPathList(pathList);
    }

    AUnitFactoryUnitType::GetUnitAttribute(m_iStartExitIndex, s_oFromExit, properties);
    number = -1;
    AUnitFactoryUnitType::GetUnitAttribute(number, s_oToExit, properties);
    m_cEndExitIndex = number;
    int linkedBuildingPath = -1;
    AUnitFactoryUnitType::GetUnitAttribute(linkedBuildingPath, s_oToLinkedBuildingPath, properties);
    if (linkedBuildingPath != -1)
    {
        m_cEndExitIndex = linkedBuildingPath;
        m_usFlags |= 0x10;
    }

    // A building animation, such as a door, can stop the units on the path
    number = -1;
    AUnitFactoryUnitType::GetUnitAttribute(number, s_oAnim, properties);
    if (number >= 0)
    {
        ABuildingAnimation& animation = building.GetBuildingAnimation(number);
        int pathCode = 0;
        AUnitFactoryUnitType::GetUnitAttribute(pathCode, s_oAnimCode, properties);
        Toshi::TPCString pathCodeName;
        if (AUnitFactoryUnitType::GetUnitAttribute(pathCodeName, s_oAnimCode, properties))
        {
            pathCode = animation.GetPathCodeForName(pathCodeName);
        }
        m_cAnimationIndex = number;
        m_cAnimationPathCode = pathCode;
    }
    number = -1;
    AUnitFactoryUnitType::GetUnitAttribute(number, s_oCountRefPath, properties);
    if (number >= 0)
    {
        m_cSharedPathIndex = number;
    }
    AUnitFactoryUnitType::GetUnitAttribute(m_fUserSpacing, s_oSpacedDelta, properties);
}
