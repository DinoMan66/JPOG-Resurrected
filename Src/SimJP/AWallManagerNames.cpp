// AWallManager: the names that the unit files give to walls.
#include "AWallManager.h"
#include "TSystem.h"

AWallManager::WALLADDON_TYPE AWallManager::GetWallAddonType(const Toshi::TPCString& name)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_sGate = pool->Get("gate");
    static Toshi::TPCString s_sVent = pool->Get("vent");
    static Toshi::TPCString s_sSafari = pool->Get("safari");
    if (name == s_sGate)
    {
        return static_cast<WALLADDON_TYPE>(0);
    }
    if (name == s_sVent)
    {
        return static_cast<WALLADDON_TYPE>(1);
    }
    if (name == s_sSafari)
    {
        return static_cast<WALLADDON_TYPE>(3);
    }
    return static_cast<WALLADDON_TYPE>(4);
}

AWallManager::WALLSIZE AWallManager::GetWallSectionSize(const Toshi::TPCString& name)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_sSmall = pool->Get("wt1sct90");
    static Toshi::TPCString s_sMedium = pool->Get("wt2sct90");
    static Toshi::TPCString s_sLarge = pool->Get("wt3sct90");
    if (name == s_sSmall)
    {
        return static_cast<WALLSIZE>(0);
    }
    if (name == s_sMedium)
    {
        return static_cast<WALLSIZE>(1);
    }
    if (name == s_sLarge)
    {
        return static_cast<WALLSIZE>(2);
    }
    return static_cast<WALLSIZE>(3);
}
