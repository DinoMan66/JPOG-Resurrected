// AActiveUnit: loading the behaviours of the dinosaurs.
#include "AActiveUnit.h"
#include "AUnitBehaviourMgr.h"
#include "AUnitManager.h"

// Type 0 are the carnivores, the others the herbivores.
void __stdcall AActiveUnit::LoadGenericBehaviours(EGENERIC_BEHAVIOUR_TYPES type, const Toshi::TCString& unitName)
{
    AUnitBehaviourMgr* behaviours = AUnitManager::GetUnitManager()->GetBehaviourManager();
    if (type == 0)
    {
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/FallOvr.fsm", "FallOver");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/ThrowOff.fsm", "ThrowOff");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/KnockOvr.fsm", "KnockOver");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/SpitRecl.fsm", "SpitRecoil");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/Ram.fsm", "Ram");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/AtkVehcl.fsm", "AttackVehicle");
        behaviours->LoadBehaviourCallable("Data/Units/Win/JoinFlck.fsm", "JoinFlock");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/Recoil.fsm", "Recoil");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/DefTerr.fsm", "GenDefendTerritory");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/EstTerr.fsm", "GenUpdateTerritory");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/Nuzzle.fsm", "Nuzzle");
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Idle.fsm", "CGenIdle", 1);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Defc.fsm", "CGenDefecate", 7);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Defd.fsm", "CGenDefend", 12);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Exhn.fsm", "CGenExhaustion", 9);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Flee.fsm", "CGenFlee", 11);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Hngr.fsm", "CGenHunger", 5);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Mate.fsm", "CGenMate", 15);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Idle.fsm", "CGenPlay", 13);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Slp.fsm", "CGenSleep", 8);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Trty.fsm", "CGenTerritory", 10);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Thrs.fsm", "CGenThirst", 6);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Drct.fsm", "CGenCommand", 19);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Dead.fsm", "CGenDead", 2);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Idle.fsm", "CGenIdle", 20);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Sed.fsm", "CGenSedate", 4);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_Strs.fsm", "CGenStress", 16);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Sick.fsm", "CGenSick", 17);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Lure.fsm", "CGenLure", 21);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Hurt.fsm", "CGenHurt", 22);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/C_DefTer.fsm", "CGenDefTerritory", 23);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/GenFSM/Muster.fsm", "Muster", 24);
    }
    else
    {
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/FallOvr.fsm", "FallOver");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/ThrowOff.fsm", "ThrowOff");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/KnockOvr.fsm", "KnockOver");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/Ram.fsm", "Ram");
        behaviours->LoadBehaviourCallable("Data/Units/Win/JoinFlck.fsm", "JoinFlock");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/Recoil.fsm", "Recoil");
        behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/Nuzzle.fsm", "Nuzzle");
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Idle.fsm", "HGenIdle", 1);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Defc.fsm", "HGenDefecate", 7);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Defd.fsm", "HGenDefend", 12);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Exhn.fsm", "HGenExhaustion", 9);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Flee.fsm", "HGenFlee", 11);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Hngr.fsm", "HGenHunger", 5);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Mate.fsm", "HGenMate", 15);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_PlayW.fsm", "HGenPlayW", 13);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Slp.fsm", "HGenSleep", 8);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Trty.fsm", "HGenTerritory", 10);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Thrs.fsm", "HGenThirst", 6);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Drct.fsm", "HGenCommand", 19);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Dead.fsm", "HGenDead", 2);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Sick.fsm", "HGenSick", 17);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Idle.fsm", "HGenIdle", 20);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Sed.fsm", "HGenSedate", 4);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Strs.fsm", "HGenStress", 16);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Lure.fsm", "HGenLure", 21);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/DinoFSM/H_Hurt.fsm", "HGenHurt", 22);
        behaviours->LoadBehaviour(unitName, "Data/Units/Win/GenFSM/Muster.fsm", "Muster", 24);
    }
}

// The behaviours that only some species have
void __stdcall AActiveUnit::PreCacheSpecificBehaviours()
{
    Toshi::TCString noName("");
    AUnitBehaviourMgr* behaviours = AUnitManager::GetUnitManager()->GetBehaviourManager();
    behaviours->LoadBehaviourCallable("Data/Units/Win/JoinFlck.fsm", "JoinFlock");
    behaviours->LoadBehaviour(noName, "Data/Units/Win/GaliPlay.fsm", "GalliPlay", 13);
    behaviours->LoadBehaviourCallable("Data/Units/Win/EdThrow.fsm", "EdmontThrowOff");
    behaviours->LoadBehaviour(noName, "Data/Units/Win/EdDfnd.fsm", "EdmontFlee", 11);
    behaviours->LoadBehaviour(noName, "Data/Units/Win/EdGraze.fsm", "EdmontGraze", 5);
    behaviours->LoadBehaviourCallable("Data/Units/Win/TricVhcl.fsm", "TriceraAttackVehicle");
    behaviours->LoadBehaviour(noName, "Data/Units/Win/TricDfnd.fsm", "TriceraFlee", 11);
    behaviours->LoadBehaviourCallable("Data/Units/Win/RaptFenc.fsm", "RaptorFence");
    behaviours->LoadBehaviourCallable("Data/Units/Win/RaptBld.fsm", "RaptorBuilding");
    behaviours->LoadBehaviourCallable("Data/Units/Win/RaptVis.fsm", "RaptorVistorAttack");
    behaviours->LoadBehaviourCallable("Data/Units/Win/RaptHunt.fsm", "RaptorHunt");
    behaviours->LoadBehaviourCallable("Data/Units/Win/RaptEat.fsm", "RaptorEat");
    behaviours->LoadBehaviourCallable("Data/Units/Win/RaptAtk.fsm", "RaptorAttack");
    behaviours->LoadBehaviour(noName, "Data/Units/Win/RaptHngr.fsm", "RaptorHunger", 5);
    behaviours->LoadBehaviour(noName, "Data/Units/Win/RaptStrs.fsm", "RaptorStress", 16);
    behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/CarnGrab.fsm", "CarnGrab");
    behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/GrabPpl.fsm", "CarnGrabHuman");
    behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/ChasePpl.fsm", "CarnChaseHuman");
    behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/AtkVehcl.fsm", "AttackVehicle");
    behaviours->LoadBehaviourCallable("Data/Units/Win/GrabOnly.fsm", "GrabOnly");
    behaviours->LoadBehaviourCallable("Data/Units/Win/GenFSM/SpecAttk.fsm", "SpecialAttack");
    behaviours->LoadBehaviourCallable("Data/Units/Win/SpnAmbsh.fsm", "SpinoAmbush");
    behaviours->LoadBehaviourCallable("Data/Units/Win/SpnoEat.fsm", "SpinoEat");
    behaviours->LoadBehaviour(noName, "Data/Units/Win/SpnoHngr.fsm", "SpinoHunger", 5);
    behaviours->LoadBehaviour(noName, "Data/Units/Win/SpnoTrty.fsm", "SpinoTerritory", 10);
    behaviours->LoadBehaviour(noName, "Data/Units/Win/SpnoStrs.fsm", "SpinoStress", 16);
    behaviours->LoadBehaviour(noName, "Data/Units/Win/SpnoFlee.fsm", "SpinoFlee", 11);
    behaviours->LoadBehaviour(noName, "Data/Units/Win/PchyTrty.fsm", "PachyTerritory", 10);
}
