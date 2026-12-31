# Mismatch groups

Written by Tools/mismatch.py groups. Functions in one group have the same diagnosis (explained at the top of the
tool): usually ONE source-level cause. Structure = instructions that differ when all registers have one
name; 0 = only registers. -Op? = signs of the deferred option. Fix the representative (smallest, first in the
list), then apply the same change to the others and score them in one build. Record the result in the
group's line in Notes/MATCHING_NOTES.md when it works for the group.

1694 mismatching functions in 782 groups.

## Group 1: 95 functions - stack

`stack | prologue | sub R,N  <>  sub R,N | ours shorter`  
different stack frame size - a local too many/few, or a temporary the original keeps

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASafariLayingState::ComputePathLength` | 42 | 5 | 1 | open | SimJP/SimJP.ASafariLayingStateMisc.txt |
| 2 | `AQualities::GetValueCapped` | 64 | 8 | 1 | open | SimJP/SimJP.AActionValues.txt |
| 3 | `AQualities::GetValueCapped` | 64 | 8 | 1 | open | SimJP/SimJP.AActionValues.txt |
| 4 | `AActiveUnit::SetVisibility` | 66 | 6 -Op? | 2 | limited | SimJP/SimJP.AActiveUnit.txt |
| 5 | `AActiveUnit::IsAwayFromFlock` | 68 | 6 -Op? | 2 | limited | SimJP/SimJP.AActiveUnit.txt |
| 6 | `AActiveUnit::IsUnitInsideTerritory` | 68 | 6 -Op? | 2 | limited | SimJP/SimJP.AActiveUnit.txt |
| 7 | `AActiveUnit::SeekRandomPointInsideTerritory` | 68 | 6 -Op? | 2 | limited | SimJP/SimJP.AActiveUnit.txt |
| 8 | `AActiveUnit::SetSpeedModifier` | 68 | 6 -Op? | 2 | limited | SimJP/SimJP.AActiveUnit.txt |
| 9 | `AActiveUnit::SetSpeedModifierWalk` | 68 | 6 -Op? | 2 | limited | SimJP/SimJP.AActiveUnit.txt |
| 10 | `AVisViewingComponent::GetDinoQuality` | 70 | 8 | 1 | open | SimJP/SimJP.AVisViewingComponentVisitors.txt |
| 11 | `AActiveUnit::SetLookSpeed` | 71 | 6 -Op? | 3 | limited | SimJP/SimJP.AActiveUnit.txt |
| 12 | `AActiveUnit::SetMass` | 72 | 6 -Op? | 6 | limited | SimJP/SimJP.AActiveUnit.txt |
| | ... 83 more in Notes/mismatch_groups.csv | | | | | |

## Group 2: 82 functions - branch

`branch | body | je label  <>  jne label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitStaff::JumpToDepot` | 34 | 2 | 1 | open | SimJP/SimJP.AUnitStaff.txt |
| 2 | `ATarget::OnUpdate` | 41 | 2 | 2 | limited | SimJP/SimJP.ATarget.txt |
| 3 | `TimeScaleTransition::Set` | 46 | 2 | 1 | open | SimJP/SimJP.ACameraMoveChild.txt |
| 4 | `AWeatherForecastPopup::OnUpdate` | 48 | 2 | 1 | open | SimJP/SimJP.AWeatherForecastPopupMisc.txt |
| 5 | `AFollowCamera::InputPushLeft` | 49 | 4 | 4 | limited | SimJP/SimJP.AFollowCamera.txt |
| 6 | `ATacMapCamera::InputRotateDown` | 49 | 2 | 5 | limited | SimJP/SimJP.ATacMapCamera.txt |
| 7 | `ATacMapCamera::InputRotateLeft` | 49 | 2 | 5 | limited | SimJP/SimJP.ATacMapCamera.txt |
| 8 | `AFollowCamera::InputRotateRight` | 49 | 4 | 4 | limited | SimJP/SimJP.AFollowCamera.txt |
| 9 | `ATacMapCamera::InputRotateRight` | 49 | 2 | 6 | limited | SimJP/SimJP.ATacMapCamera.txt |
| 10 | `ATacMapCamera::InputRotateUp` | 49 | 2 | 6 | limited | SimJP/SimJP.ATacMapCamera.txt |
| 11 | `AHeadOfficePerformanceDialog::OnUpdate` | 53 | 2 | 1 | open | SimJP/SimJP.AHeadOfficePerformanceDialogUpdate.txt |
| 12 | `AUnitSelection::OnUpdate` | 53 | 2 | 1 | open | SimJP/SimJP.AUnitSelectionColours.txt |
| | ... 70 more in Notes/mismatch_groups.csv | | | | | |

## Group 3: 47 functions - stack

`stack | prologue | sub R,N  <>  sub R,N | ours longer`  
different stack frame size - a local too many/few, or a temporary the original keeps

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitDinosaur::GetBoundingSphere` | 101 | 14 | 1 | open | SimJP/SimJP.AUnitDinosaurSpecies.txt |
| 2 | `TGUIInterface::FindTopLevelInstance` | 131 | 71 | 2 | open | TGuiInterface/TGuiInterface.TGUIInterfaceInstances.txt |
| 3 | `ABalloonWaypointState::ctor` | 147 | 26 -Op? | 1 | open | SimJP/SimJP.ABalloonWaypointStateWaypoints.txt |
| 4 | `AMission::IsCurrentHunt` | 147 | 14 | 2 | limited | SimJP/SimJP.AMission.txt |
| 5 | `AMission::SetDinoDNA` | 149 | 24 -Op? | 1 | open | SimJP/SimJP.AMission.txt |
| 6 | `TGUIInterface::DeleteSku` | 155 | 23 | 2 | open | TGuiInterface/TGuiInterface.TGUIInterfaceInstances.txt |
| 7 | `AVisRideComponent::RemoveStrandedVisitor` | 160 | 22 | 3 | open | SimJP/SimJP.AVisRideComponentVisitors.txt |
| 8 | `TGUIStyle::IsReferencingFont` | 177 | 14 | 1 | open | TGuiInterface/TGuiInterface.TGUIStyleComponents.txt |
| 9 | `TGUIStyle::IsReferencingTextureSection` | 177 | 14 | 1 | open | TGuiInterface/TGuiInterface.TGUIStyleComponents.txt |
| 10 | `AMission::StartMiniGame` | 178 | 24 -Op? | 1 | open | SimJP/SimJP.AMission.txt |
| 11 | `AVisRideComponent::RemoveVisitor` | 180 | 21 | 3 | open | SimJP/SimJP.AVisRideComponentVisitors.txt |
| 12 | `AMission::SetMessageLocale` | 195 | 19 | 2 | open | SimJP/SimJP.AMission.txt |
| | ... 35 more in Notes/mismatch_groups.csv | | | | | |

## Group 4: 37 functions - branch

`branch | body | je label  <>  jne label | ours longer`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AServoMotor::CreateSound` | 59 | 5 | 1 | open | SimJP/SimJP.AServoMotor.txt |
| 2 | `ASafariNetwork::CompareAxis` | 60 | 4 | 1 | open | SimJP/SimJP.ASafariNetworkSegments.txt |
| 3 | `ARoadNetwork::GetBenchRoadAddonIndex` | 62 | 5 | 1 | open | SimJP/SimJP.ARoadNetworkAddons.txt |
| 4 | `ARoadNetwork::GetBinRoadAddonIndex` | 62 | 5 | 1 | open | SimJP/SimJP.ARoadNetworkAddons.txt |
| 5 | `AAttachedTransform::SetTransformObject` | 67 | 9 | 1 | open | SimJP/SimJP.AActionPoint.txt |
| 6 | `AInteriorAnimatingPath::UnitExitedPath` | 90 | 5 | 2 | limited | SimJP/SimJP.AInteriorAnimatingPathUsers.txt |
| 7 | `AUnitHelicopterCommon::Imp_IsOrderAllowed_FlyControlOrder` | 101 | 14 | 2 | limited | SimJP/SimJP.AUnitHelicopterCommonOrders.txt |
| 8 | `AOptionLogic::GetCurrentOptionMax` | 103 | 5 | 1 | open | SimJP/SimJP.AOptionLogic.txt |
| 9 | `AToshiAnimationSystem::SetAnimationParam` | 134 | 28 | 1 | open | SimJP/SimJP.AToshiAnimationSystemAnimations.txt |
| 10 | `AUnitVehicle::PostDeserialiseLink` | 145 | 7 | 2 | open | SimJP/SimJP.AUnitVehicleEngine.txt |
| 11 | `AUnitDinosaur::OnRetireConfirmMsgBoxHandler` | 147 | 18 | 1 | open | SimJP/SimJP.AUnitDinosaurRangerOrders.txt |
| 12 | `AVisSafariComponent::CommenceRide` | 155 | 9 | 1 | open | SimJP/SimJP.AVisSafariComponentJeep.txt |
| | ... 25 more in Notes/mismatch_groups.csv | | | | | |

## Group 5: 32 functions - branch

`branch | body | je label  <>  jne label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAutoLoadingData::FindVariableType` | 32 | 4 | 2 | limited | SimJP/SimJP.AAutoLoadingData.txt |
| 2 | `AResearchDialog::OnRowChange` | 43 | 3 | 1 | open | SimJP/SimJP.AResearchDialogCategory.txt |
| 3 | `AMenuState::OnActionEvent` | 59 | 6 | 2 | open | SimJP/SimJP.AMenuStateMisc.txt |
| 4 | `ABuildingSteer::AssignSteerInteraction` | 74 | 6 | 1 | open | SimJP/SimJP.ABuildingSteer.txt |
| 5 | `ADriveVehicleState::ProcessCommand` | 75 | 8 | 2 | limited | SimJP/SimJP.ADriveVehicleState.txt |
| 6 | `AAttachedTransform::Assign` | 96 | 6 | 3 | limited | SimJP/SimJP.AAttachedTransform.txt |
| 7 | `ALODRoadSteer::Imp_SetPosition` | 114 | 9 | 1 | open | SimJP/SimJP.ALODRoadSteerFollow.txt |
| 8 | `AScriptMoveState::ProcessInput` | 114 | 8 | 2 | limited | SimJP/SimJP.AScriptMoveStateConstructor.txt |
| 9 | `AFossilHuntManager::OnUpdate` | 120 | 2 | 1 | open | SimJP/SimJP.AFossilHuntManagerGrounds.txt |
| 10 | `AVisShopComponent::ModifySouvenirType` | 123 | 4 | 1 | open | SimJP/SimJP.AVisShopComponent.txt |
| 11 | `AUnitManager::UpdateTerritoryDecals` | 151 | 2 | 1 | open | SimJP/SimJP.AUnitManagerTerritory.txt |
| 12 | `??MAParam@@QAE_NABV0@@Z` | 153 | 17 | 2 | open | SimJP/SimJP.AParam.txt |
| | ... 20 more in Notes/mismatch_groups.csv | | | | | |

## Group 6: 29 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  sub esp,N | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AStaffController::GetWagesPerMonth` | 47 | 24 -Op? | 2 | limited | SimJP/SimJP.AStaffController.txt |
| 2 | `ADNAItem::GetBuyValue` | 50 | 24 -Op? | 1 | open | SimJP/SimJP.ACreditsStateSlides.txt |
| 3 | `AParam::GetInt32` | 56 | 26 -Op? | 3 | limited | SimJP/SimJP.AActiveUnit.txt |
| 4 | `AQualities::GetBestDinoSeenWorth` | 94 | 11 | 1 | open | SimJP/SimJP.AQualities.txt |
| 5 | `TGUIFrameComponent::GetPreferredSize` | 97 | 18 | 3 | limited | TGuiInterface/TGuiInterface.TGUIFrameComponent.txt |
| 6 | `ConvertWhitespacedStringToVector3` | 113 | 8 | 1 | open | SimJP/SimJP.GetQuotedString.txt |
| 7 | `AMission::SysInternalSystemActiveFn` | 138 | 26 -Op? | 2 | limited | SimJP/SimJP.AMission.txt |
| 8 | `AUnitSelectionHudElement::OnGuiPaint` | 161 | 30 | 3 | limited | SimJP/SimJP.AUnitSelectionHudElementEvents.txt |
| 9 | `ADNAItem::GetQuality` | 166 | 43 -Op? | 1 | open | SimJP/SimJP.ADNAItemValue.txt |
| 10 | `PGUITRDisplayContext::PushAdditiveColour` | 167 | 8 | 1 | open | PGUIRenderer/PGUIRenderer.PGUITRDisplayContextDraw.txt |
| 11 | `PGUITRDisplayContext::PushModulateColour` | 167 | 8 | 1 | open | PGUIRenderer/PGUIRenderer.PGUITRDisplayContextDraw.txt |
| 12 | `AMission::GetDinoTypeCountInArea` | 169 | 26 -Op? | 2 | limited | SimJP/SimJP.AMission.txt |
| | ... 17 more in Notes/mismatch_groups.csv | | | | | |

## Group 7: 27 functions - shrink-wrap

`shrink-wrap | prologue | push esi  <>  sub esp,N | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIStyle::CreateComponent` | 53 | 16 | 1 | open | TGuiInterface/TGuiInterface.TGUIStyleCalls.txt |
| 2 | `AHatcheryComponent::NumPopControlDinosRequired` | 55 | 11 | 2 | limited | SimJP/SimJP.AHatcheryComponentTypes.txt |
| 3 | `ADialogFieldManager::TranslateFloatToInt` | 68 | 30 -Op? | 1 | open | SimJP/SimJP.ADialogClasses.txt |
| 4 | `AParkInfo::GetVisFatalityTotal` | 72 | 29 -Op? | 1 | open | SimJP/SimJP.AParkInfoFatalities.txt |
| 5 | `AParkInfo::GetVisFatalityRecent` | 74 | 29 -Op? | 1 | open | SimJP/SimJP.AParkInfoFatalities.txt |
| 6 | `AParkInfo::GetBreakoutsTotal` | 75 | 29 -Op? | 1 | open | SimJP/SimJP.AParkInfoFatalities.txt |
| 7 | `AParkInfo::GetStaffFatalityTotal` | 75 | 29 -Op? | 1 | open | SimJP/SimJP.AParkInfoFatalities.txt |
| 8 | `AParkInfo::GetBreakoutsRecent` | 77 | 29 -Op? | 1 | open | SimJP/SimJP.AParkInfoFatalities.txt |
| 9 | `AParkInfo::GetStaffFatalityRecent` | 77 | 29 -Op? | 1 | open | SimJP/SimJP.AParkInfoFatalities.txt |
| 10 | `AMission::SetHintFlag` | 84 | 29 -Op? | 2 | limited | SimJP/SimJP.AMission.txt |
| 11 | `ASafariLayingState::OnRemoval` | 89 | 15 | 1 | open | SimJP/SimJP.ASafariLayingStateRoute.txt |
| 12 | `AMission::SetCurrentMiniGameParamList` | 89 | 29 -Op? | 2 | limited | SimJP/SimJP.AMission.txt |
| | ... 15 more in Notes/mismatch_groups.csv | | | | | |

## Group 8: 24 functions - branch

`branch | body | jne label  <>  je label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBuildingDialog::OnUpdate` | 50 | 2 | 1 | open | SimJP/SimJP.AUnitBuildingDialogMaintenance.txt |
| 2 | `TVertexBlockResource::CanFit` | 88 | 23 | 1 | open | TRenderD3DInterface/TRenderD3DInterface.TD3DVertexBlockResourceCalls.txt |
| 3 | `ACameraManager::RequestTargetPosition` | 115 | 4 | 1 | open | SimJP/SimJP.ACameraManagerDefault.txt |
| 4 | `AGUICommands::FindCommand` | 117 | 3 | 1 | open | SimJP/SimJP.AGUICommands.txt |
| 5 | `ADoorAnimation::Update` | 128 | 26 | 1 | open | SimJP/SimJP.ADoorAnimationMatchName.txt |
| 6 | `ASafariPath::MoveToFenceValid` | 143 | 8 | 1 | open | SimJP/SimJP.ASafariPath.txt |
| 7 | `TGUIElement::Assign` | 170 | 10 | 4 | limited | TGuiInterface/TGuiInterface.TGUIElement.txt |
| 8 | `TWString::FindReverse` | 171 | 4 | 4 | limited | TKernelInterface/TKernelInterface.TCString.txt |
| 9 | `AFoodDispComp::StartReleaseFood` | 174 | 11 | 2 | limited | SimJP/SimJP.AFoodDispCompRelease.txt |
| 10 | `ARenderer::CheckScreenCapture` | 189 | 23 | 1 | open | SimJP/SimJP.ARendererCapture.txt |
| 11 | `AParticleSystem::FreeExclusiveAnimatableMeshList` | 204 | 3 | 2 | open | SimJP/SimJP.AParticleSystemMeshes.txt |
| 12 | `AUnitHelicopterCommon::OnWeatherChanged` | 208 | 32 | 2 | limited | SimJP/SimJP.AUnitHelicopterCommonOrders.txt |
| | ... 12 more in Notes/mismatch_groups.csv | | | | | |

## Group 9: 23 functions - shrink-wrap

`shrink-wrap | prologue | push esi  <>  sub esp,N | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAutoLoadingData::GetVariableAsFloat` | 44 | 6 -Op? | 2 | limited | SimJP/SimJP.AAutoLoadingDataCalls.txt |
| 2 | `AHelicopterSteer::OverWaypoint` | 45 | 5 -Op? | 5 | limited | SimJP/SimJP.AHelicopterSteer.txt |
| 3 | `ADynamicsSteer::SetVelocity` | 59 | 7 -Op? | 1 | open | SimJP/SimJP.ADynamicsSteer.txt |
| 4 | `AFreeCamera::InputPushBackwards` | 65 | 6 -Op? | 1 | open | SimJP/SimJP.AFreeCamera.txt |
| 5 | `AWorldCamera::SetRotationFromDirection` | 73 | 14 | 1 | open | SimJP/SimJP.AWorldCamera.txt |
| 6 | `TRenderInterface::FlushShadersRecurse` | 94 | 9 | 1 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |
| 7 | `TTerrainInterface::DiscardSectionList` | 100 | 8 | 3 | limited | TTerrainInterface/TTerrainInterface.TTerrainInterface.txt |
| 8 | `AGeom::Imp_FindRayIntersect` | 105 | 12 | 1 | open | SimJP/SimJP.AGeom.txt |
| 9 | `AVisViewingComponent::FindUserInList` | 107 | 10 | 1 | open | SimJP/SimJP.AVisViewingComponentVisitors.txt |
| 10 | `TTerrainDecal::ClearPolyList` | 121 | 6 | 1 | open | TTerrainInterface/TTerrainInterface.TTerrainDecalPolys.txt |
| 11 | `AAirSteer::CalcAirResistance` | 150 | 13 | 1 | open | SimJP/SimJP.AAirSteer.txt |
| 12 | `AHelicopterSteer::SetState_FlyToFlightHeight` | 180 | 9 -Op? | 2 | limited | SimJP/SimJP.AHelicopterSteerStates.txt |
| | ... 11 more in Notes/mismatch_groups.csv | | | | | |

## Group 10: 23 functions - branch

`branch | body | jne label  <>  je label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::SetInterpolation` | 90 | 6 | 2 | limited | SimJP/SimJP.AActiveUnit.txt |
| 2 | `AToshiAnimationSystem::IsAnimationPlaying` | 92 | 6 | 2 | limited | SimJP/SimJP.AToshiAnimationSystemAnimations.txt |
| 3 | `AAmbientSoundManager::Update2DSound` | 93 | 5 | 3 | open | SimJP/SimJP.AAmbientSoundManagerSounds.txt |
| 4 | `AUnitBuilding::IsBuildingFull` | 98 | 6 | 2 | limited | SimJP/SimJP.AUnitBuildingInside.txt |
| 5 | `AUnitBuilding::UnitEnterBuildingNetwork` | 116 | 11 | 1 | open | SimJP/SimJP.AUnitBuildingInside.txt |
| 6 | `AUnitBuilding::UnitEnterBuildingNetworkPath` | 116 | 11 | 1 | open | SimJP/SimJP.AUnitBuildingInside.txt |
| 7 | `AGatePlacementState::CanPlace` | 121 | 11 | 2 | limited | SimJP/SimJP.AGatePlacementStateMisc.txt |
| 8 | `AParkInfo::UpdateFinancialQuarter` | 126 | 7 | 3 | limited | SimJP/SimJP.AParkInfoVisitors.txt |
| 9 | `AActiveUnit::IsAnimPlayingTarget` | 153 | 13 | 1 | open | SimJP/SimJP.AActiveUnitScript.txt |
| 10 | `ADNAItem::CalculateMoneyValue` | 154 | 12 | 2 | limited | SimJP/SimJP.ADNAItemValue.txt |
| 11 | `AActiveUnit::AddTerritoryFactor` | 164 | 21 | 1 | open | SimJP/SimJP.AActiveUnitScript.txt |
| 12 | `AActiveUnit::StopAnimLinkedTarget` | 170 | 12 | 1 | open | SimJP/SimJP.AActiveUnitScript.txt |
| | ... 11 more in Notes/mismatch_groups.csv | | | | | |

## Group 11: 20 functions - branch

`branch | body | jne label  <>  je label | ours longer`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADNAManager::ChooseNextSequencingItem` | 73 | 6 | 2 | open | SimJP/SimJP.ADNAManagerItems.txt |
| 2 | `TIndexBlockResource::CanFit` | 103 | 23 | 3 | limited | TRenderD3DInterface/TRenderD3DInterface.TD3DIndexBlockResource.txt |
| 3 | `AVisWasteComponent::IsPathAllowed` | 103 | 12 | 2 | open | SimJP/SimJP.AVisWasteComponentMisc.txt |
| 4 | `AEnvironmentManager::RemoveExcretement` | 128 | 3 | 1 | open | SimJP/SimJP.AEnvironmentManager.txt |
| 5 | `ACreatureSteer::Imp_Command_SetTargetPoint` | 131 | 6 | 2 | limited | SimJP/SimJP.ACreatureSteerTargets.txt |
| 6 | `TGrassShaderHAL::IsCapableGrass` | 157 | 10 | 2 | limited | TTerrainShaderD3D/TTerrainShaderD3D.TGrassShaderHALDevice.txt |
| 7 | `AGUISystem::UpdateHUDComponents` | 165 | 5 | 2 | open | SimJP/SimJP.AGUISystemShow.txt |
| 8 | `ARoadAddonInteraction::Update` | 174 | 17 | 2 | limited | SimJP/SimJP.ARoadAddonInteraction.txt |
| 9 | `PGUITableBox::SelectItemImpl` | 184 | 7 | 2 | open | PGUICore/PGUICore.PGUITableBoxRows.txt |
| 10 | `TGUIStyle::IsCompatibleWith` | 185 | 8 | 3 | limited | TGuiInterface/TGuiInterface.TGUIStyleCalls.txt |
| 11 | `TMaterialLibrary::LoadMaterial` | 194 | 7 | 1 | limited | TRenderInterface/TRenderInterface.TMaterialLibraryCalls.txt |
| 12 | `ATriggerPlaceState::ProcessInput` | 236 | 26 | 1 | open | SimJP/SimJP.ATriggerPlaceStateView.txt |
| | ... 8 more in Notes/mismatch_groups.csv | | | | | |

## Group 12: 19 functions - shrink-wrap

`shrink-wrap | prologue | push ebp  <>  sub esp,N | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMission::GetCurrentProfit` | 74 | 27 -Op? | 1 | open | SimJP/SimJP.AMission.txt |
| 2 | `AMission::SetDefaultMiniGameParamList` | 94 | 26 -Op? | 2 | limited | SimJP/SimJP.AMission.txt |
| 3 | `AMission::SetAreaTriggerColour` | 109 | 26 -Op? | 2 | limited | SimJP/SimJP.AMission.txt |
| 4 | `AMission::StartTimer` | 116 | 29 -Op? | 4 | limited | SimJP/SimJP.AMission.txt |
| 5 | `AMission::TriggerConditionMet` | 121 | 26 -Op? | 2 | limited | SimJP/SimJP.AMission.txt |
| 6 | `AVisRideComponent::DeleteAllContainedVisitors` | 128 | 11 | 4 | limited | SimJP/SimJP.AVisRideComponentVisitors.txt |
| 7 | `AWallUnitNode::SetPosition` | 131 | 48 -Op? | 1 | open | SimJP/SimJP.AWallUnitNodePlacement.txt |
| 8 | `AMission::AccumulateStatistic` | 133 | 27 -Op? | 1 | open | SimJP/SimJP.AMission.txt |
| 9 | `AFloraPlacementState::PayForTree` | 151 | 9 | 2 | limited | SimJP/SimJP.AFloraPlacementStateCursor.txt |
| 10 | `ADNAManager::Purchase` | 167 | 34 -Op? | 1 | open | SimJP/SimJP.ADNAManagerItems.txt |
| 11 | `AMission::SetObjectiveScore` | 173 | 50 -Op? | 1 | open | SimJP/SimJP.AMission.txt |
| 12 | `AMission::ParamToString` | 178 | 30 -Op? | 1 | open | SimJP/SimJP.AMission.txt |
| | ... 7 more in Notes/mismatch_groups.csv | | | | | |

## Group 13: 15 functions - sched

`sched | body | mov dword [R],R  <>  mov dword [R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUITRTextureFactory::ResolveMaterials` | 104 | 1 | 3 | limited | PGUIRenderer/PGUIRenderer.PGUITRTextureFactory.txt |
| 2 | `PGUITRFontFactory::FindFontID` | 124 | 2 | 1 | open | PGUIRenderer/PGUIRenderer.PGUITRFontFactory.txt |
| 3 | `PGUITRTextureFactory::FindTextureID` | 129 | 1 | 1 | open | PGUIRenderer/PGUIRenderer.PGUITRTextureFactory.txt |
| 4 | `AInputMap::FindDisplayDoodad` | 132 | 1 | 1 | open | SimJP/SimJP.AInputMapLookup.txt |
| 5 | `TLocale::FindTemporary` | 136 | 1 | 1 | open | TKernelInterface/TKernelInterface.TLocaleCalls.txt |
| 6 | `TFileLexerUTF16::IfDef` | 156 | 1 | 1 | open | TKernelInterface/TKernelInterface.TFileLexerTokens.txt |
| 7 | `TFileLexerUTF8::IfDef` | 156 | 1 | 1 | open | TKernelInterface/TKernelInterface.TFileLexerTokens.txt |
| 8 | `AVisRideComponent::FindUserInList` | 160 | 1 | 4 | limited | SimJP/SimJP.AVisRideComponentVisitors.txt |
| 9 | `AVisRideComponent::RemoveRescuedUnits` | 161 | 1 | 4 | limited | SimJP/SimJP.AVisRideComponentVisitors.txt |
| 10 | `AVisBalloonComponent::DetachVisitorsFromRide` | 162 | 1 | 4 | limited | SimJP/SimJP.AVisBalloonComponentRide.txt |
| 11 | `AVisRideComponent::IsUnitRescued` | 162 | 1 | 4 | limited | SimJP/SimJP.AVisRideComponentVisitors.txt |
| 12 | `AVisSafariComponent::DetachVisitorsFromRide` | 192 | 1 | 3 | limited | SimJP/SimJP.AVisSafariComponentJeep.txt |
| | ... 3 more in Notes/mismatch_groups.csv | | | | | |

## Group 14: 12 functions - shrink-wrap

`shrink-wrap | prologue | sub esp,N  <>  push ebp | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMission::HasMissionTimerElapsed` | 59 | 11 | 3 | limited | SimJP/SimJP.AMission.txt |
| 2 | `TMath::ACos` | 67 | 19 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 3 | `TMath::ASin` | 67 | 19 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 4 | `TMath::ATan` | 67 | 19 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 5 | `TMath::Exp` | 67 | 19 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 6 | `TMath::Log` | 67 | 19 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 7 | `TMath::Pow` | 74 | 20 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 8 | `AAirSteer::AttachRotationArrival` | 91 | 14 | 1 | open | SimJP/SimJP.AAirSteer.txt |
| 9 | `AResearchParkHasOpenedRequirement::IsSatisfied` | 91 | 8 | 2 | limited | SimJP/SimJP.AResearchParkHasOpenedRequirement.txt |
| 10 | `AMiniGameState::PrevVisibleTarget` | 145 | 15 | 2 | limited | SimJP/SimJP.AMiniGameStateTargets.txt |
| 11 | `AParticleSystem::StopParticles` | 328 | 12 | 2 | limited | SimJP/SimJP.AParticleSystemStop.txt |
| 12 | `AVisibleUnit::AddAnimBreakPoint` | 338 | 13 | 1 | open | SimJP/SimJP.AVisibleUnitBreakpoint.txt |

## Group 15: 12 functions - sched

`sched | body | mov dword [R+N],R  <>  mov dword [R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADialogVisibleDinosField::ctor` | 68 | 4 | 2 | limited | SimJP/SimJP.ADialogVisibleDinosFieldConstructor.txt |
| 2 | `AAnimatableObject::RemoveMoveAnims` | 76 | 2 | 1 | open | SimJP/SimJP.AAnimatableObjectAnimations.txt |
| 3 | `AMissionFSM::ctor` | 93 | 1 | 2 | limited | SimJP/SimJP.AMissionFSM.txt |
| 4 | `AKinematicsObstructionArray::DeleteAll` | 130 | 3 | 1 | open | SimJP/SimJP.AKinematicsObstructionArrayDelete.txt |
| 5 | `ACRIMoviePlayer::ConvertARGBToRGBA` | 147 | 2 | 1 | open | SimJP/SimJP.ACRIMoviePlayerPlayback.txt |
| 6 | `ASoundManager::UnPause` | 161 | 3 | 1 | open | SimJP/SimJP.ASoundManagerSamples.txt |
| 7 | `AUnitHelicopter::UpdatePassengers` | 204 | 1 | 2 | limited | SimJP/SimJP.AUnitHelicopterPassengers.txt |
| 8 | `TTextureResourceHAL::CreateFromMemory888` | 268 | 5 | 1 | open | TRenderD3DInterface/TRenderD3DInterface.TTextureResourceHALCreate.txt |
| 9 | `TGUIWidgetInfo::AddStateVars` | 269 | 1 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetInfo.txt |
| 10 | `TWStringPool::Dump` | 279 | 1 | 2 | limited | TKernelInterface/TKernelInterface.TWStringPool.txt |
| 11 | `AUnitManager::ctor` | 366 | 1 | 2 | limited | SimJP/SimJP.AUnitManagerCreate.txt |
| 12 | `TLocale::Reset` | 375 | 3 | 2 | limited | TKernelInterface/TKernelInterface.TLocale.txt |

## Group 16: 12 functions - shrink-wrap

`shrink-wrap | prologue | sub esp,N  <>  push ebx | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainSection::GetDecalWithMaterial` | 71 | 6 | 3 | limited | TTerrainInterface/TTerrainInterface.TTerrainSection.txt |
| 2 | `TGUIWidget::TransformDeviceToWidget` | 80 | 7 | 3 | limited | TGuiInterface/TGuiInterface.TGUIWidget.txt |
| 3 | `TGUIWidget::TransformWidgetToDevice` | 80 | 7 | 3 | limited | TGuiInterface/TGuiInterface.TGUIWidget.txt |
| 4 | `AAccessorTable::dtor` | 117 | 6 | 1 | open | SimJP/SimJP.ABaseClassDestructors.txt |
| 5 | `ABalloonWaypointState::SetAllWaypointsVisible` | 126 | 7 | 2 | limited | SimJP/SimJP.ABalloonWaypointStateVisible.txt |
| 6 | `AMission::SetAllSpeciesDinoDNA` | 175 | 32 -Op? | 1 | open | SimJP/SimJP.AMission.txt |
| 7 | `AMission::SetupRequiredSpecies` | 207 | 34 -Op? | 1 | open | SimJP/SimJP.AMission.txt |
| 8 | `TTerrainSection::SectionFrustumCheck` | 223 | 32 | 2 | limited | TTerrainInterface/TTerrainInterface.TTerrainSectionCalls.txt |
| 9 | `TTerrainInterface::OnLostDevice` | 276 | 7 | 2 | limited | TTerrainInterface/TTerrainInterface.TTerrainInterfaceDevice.txt |
| 10 | `MiniGameParamListNode::Serialise` | 276 | 23 | 1 | open | SimJP/SimJP.MiniGameParamListNodeSave.txt |
| 11 | `TFileManager::ValidateSystemPath` | 343 | 18 | 2 | limited | TKernelInterface/TKernelInterface.TFileManagerLookup.txt |
| 12 | `AMission::IsSpeciesInSet` | 612 | 57 | 1 | open | SimJP/SimJP.AMissionSpeciesSet.txt |

## Group 17: 11 functions - sched

`sched | body | mov R,dword [R+N]  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActualStaffController::Serialise` | 74 | 1 | 3 | limited | SimJP/SimJP.AActualStaffControllerSave.txt |
| 2 | `AUnitBalloon::OnCreate` | 91 | 1 | 1 | open | Units/Units.AUnitStaffUnits.txt |
| 3 | `AParkStatusHudElement::OnStateChange` | 93 | 1 | 1 | open | SimJP/SimJP.AParkStatusHudElement.txt |
| 4 | `TMemFile::Seek` | 93 | 1 | 3 | limited | TKernelInterface/TKernelInterface.TKernelFiles.txt |
| 5 | `TGUIHorizontalTripletComponent::GetPreferredSize` | 122 | 4 | 3 | limited | TGuiInterface/TGuiInterface.TGUIHorizontalTripletComponent.txt |
| 6 | `AGUISystem::GetCachedGameDialog` | 158 | 2 | 1 | open | SimJP/SimJP.AGUISystemDialogCaches.txt |
| 7 | `AGUISystem::GetCachedUnitDialog` | 186 | 2 | 1 | open | SimJP/SimJP.AGUISystemDialogCaches.txt |
| 8 | `AGUISystem::GetCachedBuildingDialog` | 187 | 2 | 1 | open | SimJP/SimJP.AGUISystemDialogCaches.txt |
| 9 | `TGUIWidget::SetState` | 255 | 2 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetTree.txt |
| 10 | `TSpriteMaterialHAL::PreRender` | 355 | 1 | 2 | limited | TSpriteShaderD3D/TSpriteShaderD3D.TSpriteShaderHAL.txt |
| 11 | `AUnitComponent::Initialise` | 444 | 1 | 1 | open | SimJP/SimJP.AUnitComponentMisc.txt |

## Group 18: 10 functions - sched

`sched | body | lea R,[R+N]  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisitorInterface::GetVisitorType` | 121 | 2 | 2 | limited | SimJP/SimJP.AVisitorInterfaceNeeds.txt |
| 2 | `AWallLayingState::UpdateStatus` | 144 | 1 | 1 | open | SimJP/SimJP.AWallLayingState.txt |
| 3 | `ADinopediaSpeciesListDialog::OnDeactivate` | 145 | 1 | 1 | open | SimJP/SimJP.ADinopediaSpeciesListDialogActivate.txt |
| 4 | `APhotoAnalyserDialog::OnActivate` | 163 | 2 | 2 | limited | SimJP/SimJP.APhotoAnalyserDialogMisc.txt |
| 5 | `ADinopediaSpeciesListDialog::dtor` | 187 | 1 | 1 | open | SimJP/SimJP.ADinopediaSpeciesListDialogActivate.txt |
| 6 | `PGUIMenuBar::dtor` | 212 | 1 | 10 | limited | PGUICore/PGUICore.PGUIMenuBarCalls.txt |
| 7 | `PGUIMenuDialog::dtor` | 212 | 1 | 10 | limited | PGUICore/PGUICore.PGUIMenuDialog.txt |
| 8 | `AUnitBuilding::SendBuildingEvent` | 246 | 1 | 1 | open | SimJP/SimJP.AUnitBuildingParts.txt |
| 9 | `ADNAInventoryDialog::OnDeactivate` | 249 | 1 | 1 | open | SimJP/SimJP.ADNAInventoryDialogDeactivate.txt |
| 10 | `AWindowsVideoOptionsDialog::dtor` | 258 | 3 | 1 | open | SimJP/SimJP.AWindowsVideoOptionsDialogLists.txt |

## Group 19: 9 functions - branch

`branch | body | je label  <>  je label | same size`  
the same instructions, but this jump goes to another place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniGameState::FindNextTarget` | 55 | 0 | 1 | open | SimJP/SimJP.AMiniGameStateTargets.txt |
| 2 | `AMiniGameState::FindPrevTarget` | 55 | 0 | 1 | open | SimJP/SimJP.AMiniGameStateTargets.txt |
| 3 | `TGUIInterface::DeleteAllTopLevelInstances` | 137 | 0 | 3 | limited | TGuiInterface/TGuiInterface.TGUIInterfaceInstances.txt |
| 4 | `TGUIInterface::DeleteAllScreenInstances` | 164 | 0 | 3 | open | TGuiInterface/TGuiInterface.TGUIInterfaceInstances.txt |
| 5 | `ASafariLayingState::DestroyDecals` | 175 | 0 | 4 | limited | SimJP/SimJP.ASafariLayingStateRoute.txt |
| 6 | `TRenderD3DInterface::Destroy` | 200 | 0 | 1 | limited | TRenderD3DInterface/TRenderD3DInterface.TRenderD3DInterfaceCalls.txt |
| 7 | `TGUIDeserialisable::GetOptionalProperty` | 217 | 0 | 2 | open | TGuiInterface/TGuiInterface.TGUIDeserialisableProperties.txt |
| 8 | `AUnitManager::DestroyAllUnits` | 244 | 0 | 3 | limited | SimJP/SimJP.AUnitManagerUnits.txt |
| 9 | `ASky::dtor` | 282 | 0 | 2 | limited | SimJP/SimJP.ASky.txt |

## Group 20: 9 functions - shrink-wrap

`shrink-wrap | prologue | sub esp,N  <>  push ebx | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitHelicopter::GetTerrainHeight` | 64 | 11 -Op? | 1 | open | SimJP/SimJP.AUnitHelicopter.txt |
| 2 | `AUnitWaypoint::OnCreate` | 78 | 5 | 2 | limited | Units/Units.AUnitStaffUnits.txt |
| 3 | `AUnitWaypoint::Imp_UpdateAesthetics` | 80 | 8 | 1 | open | Units/Units.AUnitStaffUnits.txt |
| 4 | `AMiniGameState::FindTarget` | 102 | 8 | 2 | limited | SimJP/SimJP.AMiniGameStateTargetList.txt |
| 5 | `AMiniGameState::AddAllProxTargets` | 138 | 15 | 3 | limited | SimJP/SimJP.AMiniGameStateTargetList.txt |
| 6 | `AVisRideComponent::JumpTo` | 163 | 6 | 1 | open | SimJP/SimJP.AVisRideComponent.txt |
| 7 | `ATerraformPreset::PayForTerraForm` | 216 | 16 | 1 | open | SimJP/SimJP.ATerraformPreset.txt |
| 8 | `PGUIDiscLayout::DoPack` | 1041 | 50 | 1 | open | PGUICore/PGUICore.PGUIDiscLayoutPack.txt |
| 9 | `AParkManager::CreateInitialDinosaurs` | 1888 | 52 | 1 | open | SimJP/SimJP.AParkManagerDinosaurs.txt |

## Group 21: 9 functions - stack

`stack | prologue | sub R,N  <>  sub R,N | same size`  
different stack frame size - a local too many/few, or a temporary the original keeps

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACamera::SetAltitude` | 67 | 7 | 1 | open | SimJP/SimJP.ACameraMovement.txt |
| 2 | `AFollowCamera::SetFollowDistance` | 107 | 4 | 1 | open | SimJP/SimJP.AFollowCameraMisc.txt |
| 3 | `AWorldCamera::operator=` | 111 | 5 | 1 | open | SimJP/SimJP.AWorldCameraPushUp.txt |
| 4 | `ACreatureSteer::Imp_Command_SetPushed` | 161 | 6 | 1 | open | SimJP/SimJP.ACreatureSteerCommand.txt |
| 5 | `TRenderD3DInterface::LoadAndAssembleShader` | 258 | 10 | 1 | open | TRenderD3DInterface/TRenderD3DInterface.TRenderD3DInterfaceShaders.txt |
| 6 | `AParkEventSystem::ApplyFilter` | 260 | 16 | 1 | open | SimJP/SimJP.AParkEventSystemFilters.txt |
| 7 | `PGUIGridLayout::DoLayout` | 841 | 73 | 1 | open | PGUICore/PGUICore.PGUIGridLayoutPack.txt |
| 8 | `ASimJPHeightField::FlattenRegion` | 1004 | 107 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldSections.txt |
| 9 | `ARoadPath::Initialise` | 1127 | 61 -Op? | 3 | open | SimJP/SimJP.ARoadPathInitialise.txt |

## Group 22: 9 functions - shrink-wrap

`shrink-wrap | prologue | sub esp,N  <>  push esi | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARandomAnimations::Update` | 68 | 13 | 1 | open | SimJP/SimJP.ARandomAnimationsList.txt |
| 2 | `AInteriorPath::GetNumUsers` | 78 | 14 | 1 | open | SimJP/SimJP.AInteriorPath.txt |
| 3 | `AInteriorPath::ModifyNumUsers` | 86 | 21 | 1 | open | SimJP/SimJP.AInteriorPath.txt |
| 4 | `AVisRideComponent::CloseRideStrandVisitors` | 90 | 6 | 2 | limited | SimJP/SimJP.AVisRideComponentVisitors.txt |
| 5 | `AUnitBuilding::UpdateBuildingTemptations` | 168 | 10 | 1 | open | SimJP/SimJP.AUnitBuildingInside.txt |
| 6 | `TRenderD3DInterface::Clear` | 181 | 59 | 2 | limited | TRenderD3DInterface/TRenderD3DInterface.TRenderD3DInterfaceCalls.txt |
| 7 | `ALoadSaveState::DeleteSaveHeader` | 239 | 21 | 2 | limited | SimJP/SimJP.ALoadSaveStateHeaders.txt |
| 8 | `AToshiAnimationSystem::InstantiateNewModel` | 418 | 10 | 2 | limited | SimJP/SimJP.AToshiAnimationSystemModels.txt |
| 9 | `AHatcheryComponent::UpdateDinoPopList` | 503 | 50 | 1 | open | SimJP/SimJP.AHatcheryComponentRelease.txt |

## Group 23: 8 functions - branch

`branch | body | jbe label  <>  ja label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASteerInteractionManager::Update` | 33 | 2 | 1 | open | SimJP/SimJP.ASteerInteractionManagerDestructor.txt |
| 2 | `ACorporateInfo::TimeUpdate` | 34 | 2 | 1 | open | SimJP/SimJP.ACorporateInfoDestructor.txt |
| 3 | `AUnitVehicle::IsJeepInactive` | 41 | 2 | 2 | open | SimJP/SimJP.AUnitVehicle.txt |
| 4 | `ASteerInteractionManager::CheckForNewInteraction` | 42 | 2 | 1 | open | SimJP/SimJP.ASteerInteractionManagerDestructor.txt |
| 5 | `AGUIGameHUD::OnActivate` | 132 | 4 | 1 | open | SimJP/SimJP.AGUIGameHUDMessages.txt |
| 6 | `ATurretComponent::DoGunEmergingState` | 141 | 13 | 1 | open | SimJP/SimJP.ATurretComponentStates.txt |
| 7 | `AActiveUnit::IsTargetOnLeft` | 237 | 2 | 3 | open | SimJP/SimJP.AActiveUnitScript.txt |
| 8 | `ADialogSliderField::Connect` | 317 | 4 | 2 | open | SimJP/SimJP.ADialogSliderFieldSlider.txt |

## Group 24: 8 functions - sched

`sched | body | mov R,dword [R+N]  <>  mov R,dword [R] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AToolbarHudElement::OnBackEvent` | 50 | 1 | 1 | open | SimJP/SimJP.AToolbarHudElementMenu.txt |
| 2 | `PGUITRDisplayContext::FollowRectIntoMesh` | 178 | 2 | 1 | open | PGUIRenderer/PGUIRenderer.PGUITRDisplayContextDraw.txt |
| 3 | `PGUITRDisplayContext::InsertRectIntoMesh` | 178 | 2 | 1 | open | PGUIRenderer/PGUIRenderer.PGUITRDisplayContextDraw.txt |
| 4 | `AFatalityHudElement::AddFatalityData` | 190 | 1 | 2 | limited | SimJP/SimJP.AFatalityHudElement.txt |
| 5 | `AResearchDialog::OnFocusChange` | 238 | 1 | 1 | open | SimJP/SimJP.AResearchDialogCategory.txt |
| 6 | `TGUIWidget::OnButtonPress` | 285 | 1 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetTree.txt |
| 7 | `AUnitSelectionHudElement::DrawSelectionBoxItem` | 360 | 15 | 1 | open | SimJP/SimJP.AUnitSelectionHudElementItems.txt |
| 8 | `ARoadPairInteraction::Create` | 402 | 2 | 1 | open | SimJP/SimJP.ARoadPairInteractionConstructor.txt |

## Group 25: 8 functions - sched

`sched | body | movsx R,word [R+N]  <>  xor R,R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIPanel::Pack` | 50 | 1 | 1 | limited | PGUICore/PGUICore.PGUIPanel.txt |
| 2 | `PGUILabel::Pack` | 66 | 2 | 3 | limited | PGUICore/PGUICore.PGUILabel.txt |
| 3 | `PGUIListItem::Pack` | 66 | 2 | 3 | limited | PGUICore/PGUICore.PGUIListItem.txt |
| 4 | `PGUIMenuDialog::Pack` | 73 | 2 | 2 | limited | PGUICore/PGUICore.PGUIMenuDialog.txt |
| 5 | `PGUIDialog::Pack` | 74 | 2 | 3 | limited | PGUICore/PGUICore.PGUIDialog.txt |
| 6 | `PGUIPushButton::Pack` | 90 | 3 | 3 | limited | PGUICore/PGUICore.PGUIPushButton.txt |
| 7 | `PGUITableBox::Pack` | 322 | 5 | 2 | limited | PGUICore/PGUICore.PGUITableBoxRows.txt |
| 8 | `PGUIListBox::Pack` | 335 | 6 | 2 | limited | PGUICore/PGUICore.PGUIListBoxItems.txt |

## Group 26: 8 functions - branch

`branch | body | jle label  <>  jg label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGUIRenderObject::OnRender` | 93 | 2 | 1 | open | SimJP/SimJP.AGUIRenderObjectScene.txt |
| 2 | `AGUIRenderObject::OnUpdate` | 94 | 2 | 1 | open | SimJP/SimJP.AGUIRenderObjectScene.txt |
| 3 | `AParticleSystem::CreateFireDisaster` | 222 | 2 | 2 | open | SimJP/SimJP.AParticleSystemCreate.txt |
| 4 | `AParticleSystem::CreateClouds` | 223 | 2 | 2 | open | SimJP/SimJP.AParticleSystemCreate.txt |
| 5 | `AParticleSystem::CreateMistParticles` | 235 | 2 | 1 | open | SimJP/SimJP.AParticleSystemCreate.txt |
| 6 | `AParticleSystem::CreatePuffCloudParticles` | 243 | 2 | 1 | open | SimJP/SimJP.AParticleSystemCreate.txt |
| 7 | `AParticleSystem::CreateDebris` | 255 | 2 | 1 | open | SimJP/SimJP.AParticleSystemCreate.txt |
| 8 | `TGUIWidget::OrderChildSetPosition` | 275 | 24 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetTree.txt |

## Group 27: 7 functions - source

`source | prologue | fld dword [R+N]  <>  sub R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitDinosaur::GetAgeInYears` | 27 | 4 -Op? | 1 | open | SimJP/SimJP.AUnitDinosaurMisc.txt |
| 2 | `ASoma::ComputeDeltaError` | 42 | 10 -Op? | 1 | open | SimJP/SimJP.ASoma.txt |
| 3 | `ASafariSteer::GetNormalisedFuelLeft` | 54 | 10 -Op? | 13 | limited | SimJP/SimJP.AActiveUnitScript.txt |
| 4 | `APhotoAnalyser::GetAccumlatedWeights` | 57 | 12 -Op? | 1 | open | SimJP/SimJP.APhotoAnalyser.txt |
| 5 | `AVisBalloonComponent::UpdateCrashProbability` | 60 | 7 -Op? | 3 | open | SimJP/SimJP.AVisBalloonComponent.txt |
| 6 | `AUnitDinosaur::DecreaseRampageTime` | 71 | 10 -Op? | 3 | limited | SimJP/SimJP.AUnitDinosaurRampage.txt |
| 7 | `AVisitorInterface::StaticUpdate` | 170 | 28 -Op? | 1 | open | SimJP/SimJP.AVisitorInterfaceNeeds.txt |

## Group 28: 7 functions - source

`source | body | mov dword [R+N],R  <>  mov R,dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `APrimBox::ctor` | 69 | 1 | 1 | open | SimJP/SimJP.APrimBox.txt |
| 2 | `ASteerKinematicsSimple2D::ctor` | 81 | 1 | 1 | open | SimJP/SimJP.ASteerKinematicsSimple2DConstructor.txt |
| 3 | `ABuildingExit::ctor` | 99 | 1 | 1 | open | SimJP/SimJP.ABuildingExitLinks.txt |
| 4 | `ATarget::ctor` | 101 | 1 | 1 | limited | SimJP/SimJP.ATargetConstructor.txt |
| 5 | `ADynamics::ctor` | 172 | 2 | 1 | open | SimJP/SimJP.ADynamicsConstructor.txt |
| 6 | `ASecurityCameraComponent::ctor` | 203 | 2 | 1 | open | SimJP/SimJP.ASecurityCameraComponentTargets.txt |
| 7 | `AUnitHash::UnitHashCompareExplicit` | 210 | 7 | 1 | open | SimJP/SimJP.AUnitHash.txt |

## Group 29: 7 functions - sched

`sched | body | mov R,dword [R+N]  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TInputInterface::dtor` | 132 | 1 | 2 | limited | TInputInterface/TInputInterface.TInputInterface.txt |
| 2 | `ABuildingSteer::dtor` | 147 | 1 | 1 | open | SimJP/SimJP.ABuildingSteerConstructor.txt |
| 3 | `AStructureSummaryDialog::Initialise` | 199 | 2 | 1 | open | SimJP/SimJP.AStructureSummaryDialog.txt |
| 4 | `TTerrainObject::Render` | 249 | 5 | 1 | limited | TRenderInterface/TRenderInterface.TTerrainObject.txt |
| 5 | `AFossilMarketDialog::OnActivate` | 438 | 1 | 2 | limited | SimJP/SimJP.AFossilMarketDialogActivate.txt |
| 6 | `ADinopediaSpeciesListDialog::OnActivate` | 588 | 1 | 1 | open | SimJP/SimJP.ADinopediaSpeciesListDialogActivate.txt |
| 7 | `ADNAInventoryDialog::OnActivate` | 698 | 1 | 1 | open | SimJP/SimJP.ADNAInventoryDialogDestructor.txt |

## Group 30: 7 functions - source

`source | body | mov R,dword [R+N]  <>  mov R,dword [R+N] | ours shorter`  
alike here, but 1 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniGameState::UpdateTarget` | 138 | 1 | 3 | open | SimJP/SimJP.AMiniGameStateTargetList.txt |
| 2 | `TISOFile::ReadUnbuffered` | 180 | 11 | 4 | limited | TKernelInterface/TKernelInterface.TKernelFiles.txt |
| 3 | `AMiniGameState::SetCurrentTarget` | 212 | 1 | 2 | limited | SimJP/SimJP.AMiniGameStateTargetList.txt |
| 4 | `ALoadTimeProfiler::ProfileBegin` | 226 | 4 | 3 | limited | SimJP/SimJP.ALoadTimeProfiler.txt |
| 5 | `TScheduler::DeleteTaskAtomic` | 248 | 14 | 2 | limited | TKernelInterface/TKernelInterface.TSchedulerDelete.txt |
| 6 | `AMiniGameState::UpdateArrow` | 300 | 1 | 2 | open | SimJP/SimJP.AMiniGameStateStates.txt |
| 7 | `PGUITableBox::DoButtonEvent` | 752 | 33 | 1 | open | PGUICore/PGUICore.PGUITableBoxInput.txt |

## Group 31: 6 functions - source

`source | prologue | mov R,dword [R+N]  <>  sub R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AServiceTarget::GetModifiedPriority` | 50 | 7 -Op? | 2 | open | SimJP/SimJP.AServiceTarget.txt |
| 2 | `AUnitTerritory::IsValidPosition` | 55 | 10 -Op? | 1 | open | SimJP/SimJP.AUnitTerritoryUpdate.txt |
| 3 | `AUnitVehicle::GetNormalisedFuelLeft` | 57 | 10 -Op? | 1 | open | SimJP/SimJP.AUnitVehicle.txt |
| 4 | `AEnclosureAnalyser::IsValidDirection` | 75 | 6 -Op? | 1 | open | SimJP/SimJP.AEnclosureAnalyser.txt |
| 5 | `AActiveUnit::IsCannibalFoodTargetCompare` | 80 | 9 -Op? | 3 | open | SimJP/SimJP.AActiveUnit.txt |
| 6 | `AWindowsSoundOptionsDialog::OnAmbientVolumeValueChange` | 111 | 8 | 1 | open | SimJP/SimJP.AWindowsSoundOptionsDialogVolume.txt |

## Group 32: 6 functions - source

`source | prologue | mov R,R  <>  sub R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABalloonWaypointState::BalloonRideTooFar` | 51 | 4 -Op? | 1 | open | SimJP/SimJP.ABalloonWaypointStateWaypoints.txt |
| 2 | `AVisViewingComponent::SetUpgradeBinoculars` | 55 | 7 -Op? | 1 | open | SimJP/SimJP.AVisViewingComponentValues.txt |
| 3 | `AWallUnitNode::DecrHealth` | 92 | 9 -Op? | 1 | open | SimJP/SimJP.AWallUnitNodePlacement.txt |
| 4 | `ASafariNetworkManager::CanPlaceGate` | 130 | 27 | 3 | limited | SimJP/SimJP.ASafariNetworkManagerGateOwners.txt |
| 5 | `AVisitorInterface::UnitHasExitedBuilding` | 140 | 23 -Op? | 1 | open | SimJP/SimJP.AVisitorInterfaceNeeds.txt |
| 6 | `AMissionController::SetMissionComplete` | 156 | 8 | 2 | limited | SimJP/SimJP.AMissionControllerMissions.txt |

## Group 33: 6 functions - sched

`sched | body | mov R,dword [R+N]  <>  mov dword [R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitHelicopter::InitialiseUnit` | 72 | 1 | 1 | open | SimJP/SimJP.AUnitHelicopterInitialise.txt |
| 2 | `TMath::PointVsPlane3D` | 86 | 1 | 6 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 3 | `APrimBox::ctor` | 90 | 3 | 1 | open | SimJP/SimJP.APrimBox.txt |
| 4 | `TMath::ClosestPointOnLine2D` | 98 | 1 | 6 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 5 | `TMath::DistancePointToLineSq` | 158 | 1 | 5 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 6 | `TMath::LineVsLine2D` | 176 | 1 | 7 | limited | TKernelInterface/TKernelInterface.TMath.txt |

## Group 34: 6 functions - regalloc

`regalloc | prologue | push esi  <>  push edi | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSpriteShaderHAL::Invalidate` | 76 | 0 | 2 | limited | TSpriteShaderD3D/TSpriteShaderD3D.TSpriteShaderHAL.txt |
| 2 | `TGUIWidget::ValidatePropertyInfo` | 83 | 0 | 3 | limited | TGuiInterface/TGuiInterface.TGUIWidgetValidate.txt |
| 3 | `TGUIInterface::DeleteScreenInstance` | 94 | 0 | 1 | open | TGuiInterface/TGuiInterface.TGUIInterface.txt |
| 4 | `TSysShaderHAL::Invalidate` | 139 | 0 | 1 | open | TSysShaderD3D/TSysShaderD3D.TSysShaderHAL.txt |
| 5 | `TRenderD3DInterface::TD3DAssert` | 139 | 0 | 1 | open | TRenderD3DInterface/TRenderD3DInterface.TRenderD3DInterfaceDevice.txt |
| 6 | `TKernelInterface::LoadInterface` | 144 | 0 | 2 | limited | TKernelInterface/TKernelInterface.TKernelInterfaceCalls.txt |

## Group 35: 6 functions - source

`source | body | call addr  <>  call dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMinimap::dtor` | 105 | 1 | 1 | open | SimJP/SimJP.AMinimapDestructor.txt |
| 2 | `AGraphHudElement::dtor` | 120 | 1 | 1 | open | SimJP/SimJP.AMinimapDestructor.txt |
| 3 | `ARootTask::UnloadMaterialLibrary` | 133 | 1 | 2 | open | SimJP/SimJP.ARootTaskLoading.txt |
| 4 | `ATacMapState::OnRemoval` | 171 | 1 | 2 | open | SimJP/SimJP.ATacMapStateActivate.txt |
| 5 | `AHatcheryComponent::SetCurrentDinoNumber` | 212 | 1 | 2 | open | SimJP/SimJP.AHatcheryComponentTypes.txt |
| 6 | `AGraphHudElement::CreateTexture` | 330 | 1 | 1 | open | SimJP/SimJP.AGraphHudElementCreateTexture.txt |

## Group 36: 6 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  sub esp,N | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniGameState::NearestTarget` | 108 | 20 | 2 | limited | SimJP/SimJP.AMiniGameStateTargetList.txt |
| 2 | `TTerrainSection::RenderDecals` | 122 | 16 | 1 | open | TTerrainInterface/TTerrainInterface.TTerrainSectionCalls.txt |
| 3 | `AUnitHelicopter::DestroyAllPassengers` | 130 | 9 | 1 | open | SimJP/SimJP.AUnitHelicopterPassengers.txt |
| 4 | `AFrontEndMainMenuState::ProcessInput` | 151 | 20 | 2 | limited | SimJP/SimJP.AFrontEndMainMenuStateButtons.txt |
| 5 | `TTerrainDecalSection::dtor` | 154 | 9 | 5 | limited | TTerrainInterface/TTerrainInterface.TTerrainDecalPolys.txt |
| 6 | `AEnvironmentManager::dtor` | 209 | 5 | 4 | limited | SimJP/SimJP.AEnvironmentManager.txt |

## Group 37: 6 functions - source

`source | body | mov R,word [R+N]  <>  movzx R,word [R+N] | ours shorter`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TResource::ctor` | 116 | 2 | 1 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |
| 2 | `TNullResource::ctor` | 122 | 2 | 1 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |
| 3 | `TShader::ctor` | 122 | 2 | 1 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |
| 4 | `TMesh::ctor` | 133 | 2 | 1 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |
| 5 | `TMaterial::ctor` | 145 | 2 | 1 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |
| 6 | `TBone::ctor` | 247 | 4 | 1 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 38: 6 functions - source

`source | body | mov R,dword [R+N]  <>  mov R,dword [R+N] | ours longer`  
alike here, but 5 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWidget::GetComponentInteriorBBox` | 120 | 5 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetTree.txt |
| 2 | `TTerrainInterface::ComputeStrataBuffer` | 137 | 12 | 2 | limited | TTerrainInterface/TTerrainInterface.TTerrainInterface.txt |
| 3 | `ASoundManager::OnUpdate` | 159 | 12 | 2 | limited | SimJP/SimJP.ASoundManagerSamples.txt |
| 4 | `ASaveData::TransferFile` | 164 | 5 | 1 | open | SimJP/SimJP.ASaveData.txt |
| 5 | `AActiveUnit::PlayAnimTarget` | 207 | 18 | 1 | open | SimJP/SimJP.AActiveUnitScript.txt |
| 6 | `TGUIFrameComponent::Paint` | 1774 | 136 | 1 | open | TGuiInterface/TGuiInterface.TGUIFrameComponent.txt |

## Group 39: 6 functions - source

`source | body | lea R,[R+N]  <>  lea R,[R+N] | ours longer`  
alike here, but 4 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMailReadingState::OnParkEventRemoval` | 125 | 4 | 2 | open | SimJP/SimJP.AMailReadingStateMessages.txt |
| 2 | `AModelInstanceData::ctor` | 186 | 8 | 1 | open | SimJP/SimJP.AActionPoint.txt |
| 3 | `AModelInstanceData::operator=` | 186 | 8 | 1 | open | SimJP/SimJP.AActionPoint.txt |
| 4 | `TFileManager::CreateFile` | 272 | 9 | 1 | open | TKernelInterface/TKernelInterface.TFileManagerLookup.txt |
| 5 | `ASaveData::GetValue` | 303 | 30 | 2 | limited | SimJP/SimJP.ASaveDataStrings.txt |
| 6 | `ACommonBuildingData::Initialise` | 830 | 4 | 1 | open | SimJP/SimJP.ACommonBuildingDataInitialise.txt |

## Group 40: 6 functions - source

`source | body | test R,R  <>  mov R,dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AServiceTarget::ctor` | 142 | 14 | 1 | open | SimJP/SimJP.AServiceTarget.txt |
| 2 | `AFlockManager::dtor` | 295 | 1 | 6 | limited | SimJP/SimJP.AFlockManagerConstructor.txt |
| 3 | `ATriggerManager::dtor` | 295 | 1 | 3 | limited | SimJP/SimJP.ATriggerManager.txt |
| 4 | `ARoadAddonType::Initialise` | 311 | 1 | 2 | open | SimJP/SimJP.ARoadAddonTypeInitialise.txt |
| 5 | `AMusterTrigger::dtor` | 327 | 1 | 3 | open | SimJP/SimJP.AMusterTrigger.txt |
| 6 | `ASteerInteractionManager::dtor` | 471 | 1 | 3 | limited | SimJP/SimJP.ASteerInteractionManagerDestructor.txt |

## Group 41: 6 functions - calls

`calls | only the original: PPropertyValue::GetTPCString`  
the original calls PPropertyValue::GetTPCString, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoList::LoadDinoList` | 394 | 19 | 1 | open | SimJP/SimJP.ADinoListLoad.txt |
| 2 | `AAwardRequirement::GetUnitList` | 887 | 9 | 1 | open | SimJP/SimJP.AAwardRequirementUnitList.txt |
| 3 | `AResearchItemRequirement::Create` | 899 | 30 | 1 | open | SimJP/SimJP.AResearchListRequirementsCreate.txt |
| 4 | `TGUIStyle::Deserialise` | 945 | 58 | 1 | open | TGuiInterface/TGuiInterface.TGUIStyleDeserialise.txt |
| 5 | `AFossilHuntGroundSet::Load` | 995 | 8 | 1 | open | SimJP/SimJP.AFossilHuntGroundSetLoad.txt |
| 6 | `AResearchUnitInParkRequirement::Create` | 1015 | 29 | 1 | open | SimJP/SimJP.AResearchListRequirementsCreate.txt |

## Group 42: 5 functions - branch

`branch | body | jae label  <>  jb label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWeatherManager::GetWindStrengthAsMag` | 35 | 2 | 3 | limited | SimJP/SimJP.AWeatherManager.txt |
| 2 | `AGameDialog::SetSliderField` | 121 | 2 | 1 | open | SimJP/SimJP.AGameDialogFields.txt |
| 3 | `AWallUnitNode::SetFacing` | 130 | 6 | 1 | open | SimJP/SimJP.AWallUnitNodePlacement.txt |
| 4 | `AParkEventSystem::AddEventToFolder` | 160 | 3 | 1 | open | SimJP/SimJP.AParkEventSystemEvents.txt |
| 5 | `AActiveUnit::FoodPreferredCompare` | 175 | 2 | 1 | open | SimJP/SimJP.AActiveUnitTargets.txt |

## Group 43: 5 functions - branch

`branch | body | jle label  <>  jg label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADemoState::ProcessCommand` | 38 | 4 | 1 | open | SimJP/SimJP.ADemoStateMisc.txt |
| 2 | `ADemoState::ProcessInput` | 38 | 4 | 1 | open | SimJP/SimJP.ADemoStateMisc.txt |
| 3 | `AModelRepos::GetBaseName` | 215 | 4 | 1 | open | SimJP/SimJP.AModelReposNames.txt |
| 4 | `AGUIRenderObject::AddLight` | 891 | 2 | 1 | open | SimJP/SimJP.AGUIRenderObjectLights.txt |
| 5 | `AGUIRenderObject::AddLight` | 989 | 2 | 1 | open | SimJP/SimJP.AGUIRenderObjectLights.txt |

## Group 44: 5 functions - calls

`calls | only the original: tfree`  
the original calls tfree, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitRoadBuilding::dtor` | 49 | 9 | 3 | limited | SimJP/SimJP.AUnitRoadBuildingDestructor.txt |
| 2 | `PGUITRTextureFactory::DestroyTexture` | 54 | 5 | 1 | open | PGUIRenderer/PGUIRenderer.PGUITRTextureFactoryCalls.txt |
| 3 | `TSkinMesh::dtor` | 94 | 5 | 6 | limited | TRenderInterface/TRenderInterface.TDImp.txt |
| 4 | `ATreeManager::Destroy` | 113 | 22 | 1 | open | SimJP/SimJP.ATreeManagerCreate.txt |
| 5 | `AUnitRoadBuilding::InitialiseUnitSpecific` | 426 | 3 | 1 | open | SimJP/SimJP.AUnitRoadBuildingInitialise.txt |

## Group 45: 5 functions - calls

`calls | only the original: 0x730f70`  
the original calls 0x730f70, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AHelicopterSteer::Command_Elevate` | 60 | 13 -Op? | 1 | open | SimJP/SimJP.AHelicopterSteerCommands.txt |
| 2 | `AHelicopterSteer::Command_Rotate` | 60 | 13 -Op? | 1 | open | SimJP/SimJP.AHelicopterSteerCommands.txt |
| 3 | `AMiniSafariState::IsJeepStationary` | 65 | 7 -Op? | 1 | open | SimJP/SimJP.AMiniSafariState.txt |
| 4 | `AHelicopterSteer::Command_Translate` | 103 | 22 -Op? | 1 | open | SimJP/SimJP.AHelicopterSteerCommands.txt |
| 5 | `ASafariNetwork::GetRoadPoint` | 175 | 35 -Op? | 2 | limited | SimJP/SimJP.ASafariNetworkPoints.txt |

## Group 46: 5 functions - regalloc

`regalloc | prologue | push edi  <>  push esi | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVector3::Normalise` | 94 | 0 | 1 | limited | TKernelInterface/TKernelInterface.TVector3.txt |
| 2 | `TVector4::Normalise` | 94 | 0 | 1 | limited | TKernelInterface/TKernelInterface.TVector4.txt |
| 3 | `AUnitHash::CreateHashUnitRef` | 114 | 0 | 2 | limited | SimJP/SimJP.AUnitHash.txt |
| 4 | `ADinoPerception::GetHighestUnit` | 165 | 0 | 1 | open | SimJP/SimJP.ADinoPerceptionCache.txt |
| 5 | `PPropertyWriter::Put` | 178 | 0 | 5 | limited | PPropertyParser/PPropertyParser.PPropertyWriter.txt |

## Group 47: 5 functions - sched

`sched | body | mov R,dword [R+N]  <>  mov dword [R],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::GetCapsuleZone` | 114 | 1 | 2 | limited | TKernelInterface/TKernelInterface.TMathCalls.txt |
| 2 | `TMath::ClosestPointOnLineOverTime2D` | 194 | 2 | 2 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 3 | `ARoadAddonInteraction::ctor` | 202 | 2 | 1 | open | SimJP/SimJP.ARoadAddonInteractionConstructor.txt |
| 4 | `TQuaternion::RotateVector` | 209 | 4 | 4 | limited | TKernelInterface/TKernelInterface.TQuaternion.txt |
| 5 | `HermiteTransition::QuatCalcInnerQuadPoint` | 226 | 2 | 1 | open | SimJP/SimJP.ACameraMoveHermiteQuat.txt |

## Group 48: 5 functions - source

`source | body | xor R,R  <>  mov R,dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFlock::GetAlphaUnit` | 125 | 16 | 2 | limited | SimJP/SimJP.AFlockUnits.txt |
| 2 | `PGUITableBox::SelectItemAtPoint` | 197 | 6 | 1 | open | PGUICore/PGUICore.PGUITableBoxRows.txt |
| 3 | `ARoadNetwork::dtor` | 252 | 7 | 4 | limited | SimJP/SimJP.ARoadNetworkConstructor.txt |
| 4 | `AUnitOrdersPopup::AttachUnit` | 475 | 7 | 1 | open | SimJP/SimJP.AUnitOrdersPopupAttach.txt |
| 5 | `AVisBalloonComponent::Deserialise` | 530 | 4 | 1 | open | SimJP/SimJP.AVisBalloonComponentSave.txt |

## Group 49: 5 functions - calls

`calls | only ours: Toshi::GetNextNode (no known address)`  
ours calls Toshi::GetNextNode (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMemory::MemRecurseR` | 201 | 14 | 1 | open | TKernelInterface/TKernelInterface.TMemory.txt |
| 2 | `TMemory::TestMemIntegrity` | 369 | 114 | 1 | open | TKernelInterface/TKernelInterface.TMemory.txt |
| 3 | `TMemory::GetMemInfo` | 371 | 55 | 2 | limited | TKernelInterface/TKernelInterface.TMemory.txt |
| 4 | `TMemory::Free` | 419 | 26 | 2 | open | TKernelInterface/TKernelInterface.TMemory.txt |
| 5 | `TMemory::Alloc` | 806 | 62 | 1 | open | TKernelInterface/TKernelInterface.TMemory.txt |

## Group 50: 5 functions - source

`source | body | push R  <>  test R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AModelRepos::dtor` | 245 | 4 | 8 | limited | SimJP/SimJP.AModelReposModels.txt |
| 2 | `AModelRepos::LoadModel` | 537 | 4 | 6 | limited | SimJP/SimJP.AModelReposModels.txt |
| 3 | `AModelRepos::UnloadModel` | 569 | 10 | 6 | limited | SimJP/SimJP.AModelReposModels.txt |
| 4 | `AModelRepos::DeInstantiateModel` | 594 | 22 | 2 | open | SimJP/SimJP.AModelReposModels.txt |
| 5 | `AModelRepos::UnloadAllModels` | 617 | 10 | 4 | limited | SimJP/SimJP.AModelReposModels.txt |

## Group 51: 4 functions - source

`source | body | fld dword [R+N]  <>  fld dword [R+N] | ours shorter`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ReverseTransition::GetFrameData` | 38 | 3 -Op? | 1 | open | SimJP/SimJP.ACameraMoveChild.txt |
| 2 | `ATacMapCamera::OnUpdate` | 98 | 2 | 1 | open | SimJP/SimJP.ATacMapCameraPushUp.txt |
| 3 | `TMatrix44::RotateX` | 151 | 33 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |
| 4 | `ALoadTimeProfiler::ProfileEnd` | 176 | 5 -Op? | 3 | limited | SimJP/SimJP.ALoadTimeProfiler.txt |

## Group 52: 4 functions - source

`source | epilogue | (end)  <>  xor R,R | ours shorter`  
one side ends early

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUITRTextureFactory::IsTextureIDValid` | 42 | 2 | 3 | open | PGUIRenderer/PGUIRenderer.PGUITRTextureFactory.txt |
| 2 | `ACommonBuildingComponent::CanHaveNormalVisitors` | 44 | 3 | 2 | limited | SimJP/SimJP.ACommonBuildingComponent.txt |
| 3 | `AGameMenuState::IsPreviewTypeItem` | 48 | 2 | 2 | open | SimJP/SimJP.AGameMenuState.txt |
| 4 | `ACommonBuildingComponent::CanHaveScaredVisitors` | 62 | 3 | 2 | limited | SimJP/SimJP.ACommonBuildingComponent.txt |

## Group 53: 4 functions - shrink-wrap

`shrink-wrap | prologue | push edi  <>  sub esp,N | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AEnvironmentManager::GetTerrainScore` | 50 | 6 | 1 | open | SimJP/SimJP.AEnvironmentManager.txt |
| 2 | `AStaffController::GetMonthlyCost` | 62 | 32 -Op? | 2 | limited | SimJP/SimJP.AStaffController.txt |
| 3 | `AAutoLoadingData::GetVariableAsInt` | 70 | 58 -Op? | 1 | open | SimJP/SimJP.AAutoLoadingDataCalls.txt |
| 4 | `AParkManager::CreateInitialEnclosure` | 96 | 23 | 1 | open | SimJP/SimJP.AParkManager.txt |

## Group 54: 4 functions - sched

`sched | body | mov dword [R+N],R  <>  jmp label | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParam::ctor` | 59 | 2 | 1 | open | SimJP/SimJP.AParam.txt |
| 2 | `AParam::operator=` | 66 | 2 | 1 | limited | SimJP/SimJP.AParam.txt |
| 3 | `AParam::ctor` | 71 | 2 | 1 | open | SimJP/SimJP.AParam.txt |
| 4 | `AParam::operator=` | 78 | 2 | 1 | limited | SimJP/SimJP.AParam.txt |

## Group 55: 4 functions - source

`source | body | mov R,dword [R+N]  <>  lea R,[R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniGameState::GetCurrentTarget` | 66 | 2 | 1 | open | SimJP/SimJP.AMiniGameState.txt |
| 2 | `AMiniGameState::AddValidTargetsToRadar` | 169 | 4 | 2 | open | SimJP/SimJP.AMiniGameStateTargetList.txt |
| 3 | `AToshiAnimationSystem::LoadAnimations` | 226 | 3 | 1 | open | SimJP/SimJP.AToshiAnimationSystemAnimations.txt |
| 4 | `AHeadOfficeGameEventDialog::SetupWinUIButtons` | 577 | 8 | 2 | limited | SimJP/SimJP.AHeadOfficeGameEventDialogButtons.txt |

## Group 56: 4 functions - sched

`sched | body | jne label  <>  je label | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AInputMap::GetMappedName` | 69 | 5 | 2 | open | SimJP/SimJP.AInputMapLookup.txt |
| 2 | `AActiveUnit::DiffNoAttackTypeUnitCompare` | 193 | 6 | 2 | open | SimJP/SimJP.AActiveUnitTargets.txt |
| 3 | `TMaterialLibrary::LoadTexture` | 221 | 11 | 4 | limited | TRenderInterface/TRenderInterface.TMaterialLibrary.txt |
| 4 | `TGUIWidget::Serialise` | 542 | 3 | 2 | open | TGuiInterface/TGuiInterface.TGUIWidget.txt |

## Group 57: 4 functions - sched

`sched | body | mov R,dword [R]  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisBalloonComponent::CreateWaypointUnit` | 72 | 1 | 2 | limited | SimJP/SimJP.AVisBalloonComponentRide.txt |
| 2 | `TProfiler::Stop` | 153 | 3 | 3 | limited | TKernelInterface/TKernelInterface.TProfiler.txt |
| 3 | `ASimJPTerrainPreview::RenderSky` | 158 | 2 | 1 | open | SimJP/SimJP.ASimJPTerrainPreview.txt |
| 4 | `AVisBalloonComponent::SpawnBalloon` | 252 | 1 | 4 | limited | SimJP/SimJP.AVisBalloonComponentRide.txt |

## Group 58: 4 functions - source

`source | body | fld dword [R+N]  <>  fld dword [R+N] | same size`  
alike here, but 7 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVector3::RotateX` | 75 | 7 | 3 | limited | TKernelInterface/TKernelInterface.TVector3.txt |
| 2 | `TVector4::RotateX` | 75 | 7 | 3 | limited | TKernelInterface/TKernelInterface.TVector4.txt |
| 3 | `TVector3::RotateZ` | 75 | 7 | 1 | open | TKernelInterface/TKernelInterface.TVector3.txt |
| 4 | `TVector4::RotateZ` | 75 | 7 | 1 | open | TKernelInterface/TKernelInterface.TVector4.txt |

## Group 59: 4 functions - calls

`calls | only the original: FUN_00730f7c`  
the original calls FUN_00730f7c, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AHelicopterSteer::AngleBetween` | 75 | 13 -Op? | 1 | open | SimJP/SimJP.AHelicopterSteerCommands.txt |
| 2 | `AToshiAnimationSystem::SetFacingDirect` | 98 | 17 -Op? | 1 | open | SimJP/SimJP.AToshiAnimationSystemModels.txt |
| 3 | `ACamera::GetOrientation` | 137 | 22 | 1 | open | SimJP/SimJP.ACameraFacing.txt |
| 4 | `ACamera::SetFacing` | 199 | 7 | 1 | open | SimJP/SimJP.ACameraFacing.txt |

## Group 60: 4 functions - sched

`sched | body | xor R,R  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGenericFifo::Create` | 89 | 1 | 1 | limited | TKernelInterface/TKernelInterface.TFifo.txt |
| 2 | `AEnclosureAnalyser::GetBestDinoScore` | 125 | 1 | 2 | limited | SimJP/SimJP.AEnclosureAnalyserPerception.txt |
| 3 | `ANeuralNetFile::Assume` | 444 | 1 | 2 | limited | SimJP/SimJP.ANeuralNetFileCreate.txt |
| 4 | `TISOFileSystem::GetSubISOFile` | 453 | 2 | 2 | limited | TKernelInterface/TKernelInterface.TISODirectoryRead.txt |

## Group 61: 4 functions - source

`source | body | mov dword [R+N],R  <>  xor R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASaveData::GetSubProperty` | 111 | 3 | 2 | limited | SimJP/SimJP.ASaveDataSections.txt |
| 2 | `ASaveData::GetSubProperty` | 114 | 3 | 2 | limited | SimJP/SimJP.ASaveDataSections.txt |
| 3 | `ASaveData::CreateSubProperty` | 206 | 3 | 2 | open | SimJP/SimJP.ASaveDataSections.txt |
| 4 | `ASaveData::CreateSubProperty` | 238 | 3 | 2 | open | SimJP/SimJP.ASaveDataSections.txt |

## Group 62: 4 functions - source

`source | body | mov dword [R+N],R  <>  mov R,dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TISOFile::LoadBuffer` | 152 | 2 | 2 | limited | TKernelInterface/TKernelInterface.TKernelFiles.txt |
| 2 | `AVisitorAllTypes::dtor` | 183 | 6 | 1 | open | SimJP/SimJP.AVisitorAllTypesConstructor.txt |
| 3 | `TGUIPropertySpec::operator=` | 352 | 15 | 4 | limited | TGuiInterface/TGuiInterface.TGUIPropertySpec.txt |
| 4 | `AMinimap::Refresh` | 687 | 5 | 2 | limited | SimJP/SimJP.AMinimapRefresh.txt |

## Group 63: 4 functions - source

`source | body | lea R,[R+N]  <>  inc R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisRideComponent::AddStrandedVisitor` | 156 | 6 | 2 | limited | SimJP/SimJP.AVisRideComponentVisitors.txt |
| 2 | `AVisRideComponent::AddVisitor` | 156 | 6 | 2 | limited | SimJP/SimJP.AVisRideComponentVisitors.txt |
| 3 | `AVisRideComponent::RescueUnit` | 175 | 6 | 2 | limited | SimJP/SimJP.AVisRideComponentVisitors.txt |
| 4 | `SequenceTransition::Add` | 313 | 4 | 2 | limited | SimJP/SimJP.ACameraMoveSequence.txt |

## Group 64: 4 functions - sched

`sched | body | mov dword [R+N],N  <>  mov dword [R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `SequenceTransition::dtor` | 185 | 3 | 3 | limited | SimJP/SimJP.ACameraMoveSequence.txt |
| 2 | `AVisBalloonComponent::AttachVisitorsToRide` | 186 | 3 | 4 | limited | SimJP/SimJP.AVisBalloonComponentRide.txt |
| 3 | `AUnitSelectionHudElement::ResetSelection` | 209 | 3 | 3 | limited | SimJP/SimJP.AUnitSelectionHudElementItems.txt |
| 4 | `AFeatureInfo::ClearAll` | 241 | 3 | 3 | limited | SimJP/SimJP.AFeatureInfo.txt |

## Group 65: 4 functions - source

`source | body | cmp R,R  <>  mov R,dword [R+N] | same size`  
alike here, but 1 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAnimatableObjectCreateData::dtor` | 192 | 1 | 3 | limited | SimJP/SimJP.AAnimatableObjectCreateDataNames.txt |
| 2 | `AUnitNNManager::dtor` | 214 | 1 | 3 | open | SimJP/SimJP.AUnitNNManagerNodes.txt |
| 3 | `ABlockPath::dtor` | 391 | 1 | 4 | limited | SimJP/SimJP.ABlockPathDestructor.txt |
| 4 | `APathLayingState::dtor` | 425 | 1 | 4 | limited | SimJP/SimJP.APathLayingStateDecals.txt |

## Group 66: 4 functions - source

`source | body | mov R,R  <>  mov dword [R+N],R | ours longer`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PProperties::dtor` | 210 | 2 | 5 | limited | PPropertyParser/PPropertyParser.PProperties.txt |
| 2 | `PGUIMenuDialog::UpdatePosition` | 443 | 30 | 1 | open | PGUICore/PGUICore.PGUIMenuDialog.txt |
| 3 | `ANeuralNetFile::Write` | 471 | 2 | 1 | open | SimJP/SimJP.ANeuralNetFileCreate.txt |
| 4 | `AUnitVisitorDialog::ctor` | 801 | 6 | 1 | open | Units/Units.AUnitVisitorDialog.txt |

## Group 67: 4 functions - source

`source | body | mov dword [R+N],R  <>  mov dword [R+N],R | same size`  
alike here, but 10 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisitorBehaviour::Update` | 266 | 10 | 2 | open | SimJP/SimJP.AVisitorBehaviour.txt |
| 2 | `AResearchManager::Serialise` | 284 | 8 | 2 | open | SimJP/SimJP.AResearchManagerSave.txt |
| 3 | `PGUITableBox::UpdateWidgets` | 288 | 6 | 2 | limited | PGUICore/PGUICore.PGUITableBoxRows.txt |
| 4 | `ADNAManager::UpdateFossilMarket` | 321 | 8 | 1 | open | SimJP/SimJP.ADNAManagerItems.txt |

## Group 68: 3 functions - fp

`fp | prologue | fmul dword [addr]  <>  fdiv dword [addr] | same size`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `APrimCapsule::GetLengthDiv2` | 10 | 1 | 2 | limited | SimJP/SimJP.APrimCapsule.txt |
| 2 | `ADebugCamera::ConstDefaultPitch` | 17 | 1 | 3 | limited | SimJP/SimJP.ADebugCamera.txt |
| 3 | `ACamera::SetFieldOfViewDegrees` | 26 | 1 | 4 | limited | SimJP/SimJP.ACamera.txt |

## Group 69: 3 functions - source

`source | prologue | fld dword [R+N]  <>  fld dword [R+N] | ours shorter`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AInteriorPath::GetTimeToEnd` | 21 | 3 -Op? | 2 | limited | SimJP/SimJP.AInteriorPath.txt |
| 2 | `AMiniGameState::TimePenalty` | 21 | 3 -Op? | 2 | limited | SimJP/SimJP.AMiniGameState.txt |
| 3 | `AHelicopterSteer::GetDistToWaypoint2d` | 47 | 6 -Op? | 1 | open | SimJP/SimJP.AHelicopterSteer.txt |

## Group 70: 3 functions - branch

`branch | prologue | je label  <>  jne label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadPoint::GetKinematicsObstructionArray` | 36 | 4 | 1 | open | SimJP/SimJP.ARoadIntersection.txt |
| 2 | `AFlockManager::Update` | 64 | 2 | 1 | open | SimJP/SimJP.AFlockManager.txt |
| 3 | `AUnitHelicopterCommon::SetUpgradeEnable` | 80 | 14 | 1 | open | SimJP/SimJP.AUnitHelicopterCommonOrders.txt |

## Group 71: 3 functions - sched

`sched | body | mov R,dword [addr]  <>  mov dword [R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACorporateInfo::ctor` | 46 | 1 | 1 | open | SimJP/SimJP.ACorporateInfo.txt |
| 2 | `AWeatherManager::GetLightAmbientDinosaurs` | 68 | 1 | 1 | open | SimJP/SimJP.AWeatherManagerTypes.txt |
| 3 | `AWeatherManager::GetLightAmbientStructures` | 68 | 1 | 1 | open | SimJP/SimJP.AWeatherManagerTypes.txt |

## Group 72: 3 functions - source

`source | prologue | fld dword [R+N]  <>  fld dword [R+N] | ours longer`  
alike here, but 4 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADNAManager::GetSequencingProgress` | 49 | 4 -Op? | 1 | open | SimJP/SimJP.ADNAManagerProgress.txt |
| 2 | `TRenderContextD3D::ComputeOrthographicProjection` | 215 | 18 | 2 | limited | TRenderD3DInterface/TRenderD3DInterface.TRenderContextD3DProjection.txt |
| 3 | `TRenderContextD3D::ComputePerspectiveProjection` | 221 | 19 | 1 | open | TRenderD3DInterface/TRenderD3DInterface.TRenderContextD3DProjection.txt |

## Group 73: 3 functions - regalloc

`regalloc | prologue | push ebp  <>  push edi | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TFileManager::FindFileSystem` | 49 | 0 | 1 | open | TKernelInterface/TKernelInterface.TFileManager.txt |
| 2 | `AServiceTarget::IsMatch` | 68 | 0 | 1 | open | SimJP/SimJP.AServiceTarget.txt |
| 3 | `PGUIListBox::EnsureVisibleImpl` | 118 | 0 | 2 | limited | PGUICore/PGUICore.PGUIListBoxCalls.txt |

## Group 74: 3 functions - fp

`fp | body | fmul dword [addr]  <>  fdiv dword [addr] | same size`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACamera::GetWideScreenMargin` | 50 | 1 | 1 | open | SimJP/SimJP.ACameraWideScreen.txt |
| 2 | `ACamera::GetWideScreenMarginInGuiCoords` | 50 | 1 | 1 | open | SimJP/SimJP.ACameraWideScreen.txt |
| 3 | `AMiniSafariState::SetState_Shoot` | 194 | 3 | 1 | open | SimJP/SimJP.AMiniSafariStateMisc.txt |

## Group 75: 3 functions - source

`source | prologue | mov R,dword [R+N]  <>  mov R,dword [addr] | ours shorter`  
alike here, but 5 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitDinosaur::IsCarnivore` | 54 | 5 | 3 | limited | SimJP/SimJP.AUnitDinosaur.txt |
| 2 | `ABuildingSteer::PostDeserialiseLink` | 96 | 4 | 1 | open | SimJP/SimJP.ABuildingSteer.txt |
| 3 | `ABuildPlacementState::DoRemoveState` | 290 | 5 | 2 | limited | SimJP/SimJP.ABuildPlacementStateRemove.txt |

## Group 76: 3 functions - branch

`branch | prologue | je label  <>  jne label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWallUnitNode::SetHealth` | 62 | 2 | 1 | open | SimJP/SimJP.AWallUnitNode.txt |
| 2 | `ADynamicsSteer::Imp_Update` | 70 | 2 | 1 | open | SimJP/SimJP.ADynamicsSteer.txt |
| 3 | `ALoadSaveStateWin::ProcessCommand` | 95 | 8 | 2 | open | SimJP/SimJP.ALoadSaveStateWinCommands.txt |

## Group 77: 3 functions - source

`source | body | mov R,R  <>  test R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMemFile::Read` | 63 | 2 | 2 | limited | TKernelInterface/TKernelInterface.TKernelFiles.txt |
| 2 | `TRenderInterface::FindResource` | 182 | 9 | 2 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |
| 3 | `TRenderInterface::SetAsLastChild` | 235 | 4 | 2 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 78: 3 functions - sched

`sched | body | mov dword [R+N],R  <>  jmp label | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParam::ctor` | 65 | 2 | 1 | open | SimJP/SimJP.AParam.txt |
| 2 | `AParam::operator=` | 72 | 2 | 1 | limited | SimJP/SimJP.AParam.txt |
| 3 | `AModelRepos::SetRootNodeOffset` | 77 | 2 | 1 | open | SimJP/SimJP.AModelReposModels.txt |

## Group 79: 3 functions - source

`source | body | fchs  <>  fxch st(N) | same size`  
alike here, but 5 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVector2::Rotate` | 75 | 5 | 3 | limited | TKernelInterface/TKernelInterface.TVector2.txt |
| 2 | `TVector3::RotateY` | 75 | 5 | 3 | limited | TKernelInterface/TKernelInterface.TVector3.txt |
| 3 | `TVector4::RotateY` | 75 | 5 | 3 | limited | TKernelInterface/TKernelInterface.TVector4.txt |

## Group 80: 3 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  mov esi,ecx | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadNetwork::RemoveRoadPoint` | 81 | 9 | 2 | limited | SimJP/SimJP.ARoadNetworkPoints.txt |
| 2 | `TIndexPoolResource::Unlock` | 192 | 8 | 1 | open | TRenderD3DInterface/TRenderD3DInterface.TIndexPoolResourceCalls.txt |
| 3 | `TVertexPoolResource::Unlock` | 192 | 8 | 1 | open | TRenderD3DInterface/TRenderD3DInterface.TVertexPoolResourceCalls.txt |

## Group 81: 3 functions - source

`source | body | mov dword [R+N],R  <>  lea R,[R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGeomIntersectResult::ctor` | 105 | 6 | 2 | limited | SimJP/SimJP.AGeom.txt |
| 2 | `ACameraManager::SetMRUCamera` | 120 | 10 | 2 | limited | SimJP/SimJP.ACameraManager.txt |
| 3 | `TRandom::Isaac` | 589 | 111 | 4 | limited | TKernelInterface/TKernelInterface.TRandom.txt |

## Group 82: 3 functions - fp

`fp | body | fstp qword [R+N]  <>  fstp xword [R+N] | same size`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisWasteComponent::UnitExitedPath` | 107 | 2 | 1 | open | SimJP/SimJP.AVisWasteComponentMisc.txt |
| 2 | `AShootingUnitComponent::SetWeapon` | 199 | 2 | 1 | open | SimJP/SimJP.AShootingUnitComponentWeapon.txt |
| 3 | `AParam::operator=` | 229 | 2 | 1 | limited | SimJP/SimJP.AParam.txt |

## Group 83: 3 functions - sched

`sched | body | mov R,dword [R+N]  <>  mov R,dword [addr] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::SetRageIcon` | 109 | 4 | 2 | limited | SimJP/SimJP.AActiveUnitScript.txt |
| 2 | `ASafariLayingState::Init` | 131 | 2 | 1 | open | SimJP/SimJP.ASafariLayingStateRoute.txt |
| 3 | `AUnitArtifact::RefreshObject` | 156 | 2 | 2 | limited | SimJP/SimJP.AUnitArtifact.txt |

## Group 84: 3 functions - sched

`sched | body | mov R,R  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAwardManager::SerialiseAwardList` | 112 | 1 | 2 | limited | SimJP/SimJP.AAwardManagerItems.txt |
| 2 | `TGUIWidget::Set_style_parameter` | 136 | 4 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetTree.txt |
| 3 | `TLightingNode::Render` | 585 | 3 | 1 | limited | TRenderInterface/TRenderInterface.TLightingNode.txt |

## Group 85: 3 functions - source

`source | body | lea R,[R+N]  <>  lea R,[R+N] | same size`  
alike here, but 1 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderContext::GetWorldPlanes` | 118 | 1 | 1 | limited | TRenderInterface/TRenderInterface.TRenderContext.txt |
| 2 | `TRenderContext::GetWorldGuardPlanes` | 121 | 1 | 1 | limited | TRenderInterface/TRenderInterface.TRenderContext.txt |
| 3 | `TGUIDeserialisable::Create` | 616 | 14 | 1 | open | TGuiInterface/TGuiInterface.TGUIDeserialisableCreate.txt |

## Group 86: 3 functions - source

`source | body | mov dword [R+N],R  <>  mov R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMusicManager::CreateAmbientLoop` | 118 | 5 | 2 | limited | SimJP/SimJP.AMusicManagerShuffle.txt |
| 2 | `AFlock::dtor` | 441 | 12 | 3 | open | SimJP/SimJP.AFlockDestructor.txt |
| 3 | `TRenderInterface::CreateSystemResources` | 724 | 6 | 1 | limited | TRenderInterface/TRenderInterface.TRenderInterfaceCalls.txt |

## Group 87: 3 functions - source

`source | body | mov R,dword [R+N]  <>  xor R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFossilHuntGroundSet::GiveInitialSite` | 121 | 1 | 1 | open | SimJP/SimJP.AFossilHuntGroundSet.txt |
| 2 | `AMiniGameState::ProcessInput_Shoot` | 328 | 8 | 2 | open | SimJP/SimJP.AMiniGameStateInput.txt |
| 3 | `ADinopediaPopularityDialog::ctor` | 1899 | 16 | 2 | limited | SimJP/SimJP.ADinopediaPopularityDialogConstructor.txt |

## Group 88: 3 functions - source

`source | body | mov R,R  <>  mov R,dword [R+N] | ours shorter`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkStatistics::FindStatisticType` | 123 | 2 | 1 | open | SimJP/SimJP.AParkStatisticsUpdate.txt |
| 2 | `AMiniGameState::AddProxUnitsToRadar` | 208 | 12 | 4 | limited | SimJP/SimJP.AMiniGameStateTargetList.txt |
| 3 | `ARoadIntersection::GetDecisionTemptations` | 340 | 2 | 2 | open | SimJP/SimJP.ARoadIntersectionTemptations.txt |

## Group 89: 3 functions - shrink-wrap

`shrink-wrap | prologue | sub esp,N  <>  push esi | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAnimationState::GetRandomBodyAnimation` | 125 | 16 | 1 | open | SimJP/SimJP.AAnimationState.txt |
| 2 | `ISO9660Directory::PrintDirs` | 144 | 13 | 1 | open | TKernelInterface/TKernelInterface.TISODirectory.txt |
| 3 | `TDImp::MarkMeshSet` | 1068 | 116 | 4 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 90: 3 functions - source

`source | body | cmp R,N  <>  cmp R,N | ours shorter`  
alike here, but 15 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AHelipadEntranceComponent::UpdateParkState` | 127 | 15 | 2 | limited | SimJP/SimJP.AHelipadEntranceComponentDoors.txt |
| 2 | `AHatcheryComponent::ForceOpenDoors` | 129 | 17 | 2 | limited | SimJP/SimJP.AHatcheryComponentRelease.txt |
| 3 | `AMiniRgrAttackState::ProcessInput` | 320 | 21 | 1 | limited | SimJP/SimJP.AMiniRgrAttackStateInput.txt |

## Group 91: 3 functions - source

`source | body | xor R,R  <>  test R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActualStaffController::dtor` | 143 | 2 | 2 | open | SimJP/SimJP.AUnitDestructors.txt |
| 2 | `AOptions::SaveOptions` | 273 | 5 | 1 | open | SimJP/SimJP.AOptionsSave.txt |
| 3 | `AWeatherManager::LoadAmbientAndDiffuse` | 768 | 20 | 1 | open | SimJP/SimJP.AWeatherManagerLightIni.txt |

## Group 92: 3 functions - sched

`sched | body | mov R,dword [R+N]  <>  mov R,R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAirSteer::UpdateVelocity` | 157 | 4 | 1 | open | SimJP/SimJP.AAirSteer.txt |
| 2 | `AVisitorAllTypes::AppendNameWithTypePostfix` | 232 | 2 | 1 | open | SimJP/SimJP.AVisitorAllTypesNames.txt |
| 3 | `AUnitSelectionHudElement::AddBoxSelectionUnit` | 434 | 1 | 2 | limited | SimJP/SimJP.AUnitSelectionHudElementInit.txt |

## Group 93: 3 functions - source

`source | body | mov dword [R+N],R  <>  xor R,R | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AResearchDiseaseFoundRequirement::Create` | 163 | 1 | 2 | limited | SimJP/SimJP.AResearchDiseaseFoundRequirementMisc.txt |
| 2 | `AResearchVaccineFoundEffect::Create` | 185 | 1 | 2 | limited | SimJP/SimJP.AResearchVaccineFoundEffectConstructor.txt |
| 3 | `ATerrainSelection::OnCreate` | 232 | 3 | 1 | open | SimJP/SimJP.ATerrainSelectionCreate.txt |

## Group 94: 3 functions - sched

`sched | body | test R,R  <>  jmp label | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActualStaffController::StaffFireAux` | 166 | 4 | 2 | open | SimJP/SimJP.AActualStaffControllerSave.txt |
| 2 | `ARoadIntersection::RemoveBuilding` | 192 | 4 | 2 | open | SimJP/SimJP.ARoadIntersectionRemoveOne.txt |
| 3 | `TInputDXDeviceKeyboard::EnumObjectCallback` | 212 | 2 | 1 | limited | TInputDXInterface/TInputDXInterface.TInputDXDeviceKeyboardCalls.txt |

## Group 95: 3 functions - source

`source | body | cmp R,N  <>  cmp R,N | same size`  
alike here, but 37 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::SetTargetPoint` | 170 | 37 | 3 | limited | SimJP/SimJP.AActiveUnitScript.txt |
| 2 | `AEnclosureAnalyser::Deserialise` | 303 | 2 | 2 | limited | SimJP/SimJP.AEnclosureAnalyserPerception.txt |
| 3 | `PGUIHorizontalSplit::Layout` | 455 | 10 | 2 | limited | PGUICore/PGUICore.PGUIHorizontalSplitLayout.txt |

## Group 96: 3 functions - shrink-wrap

`shrink-wrap | prologue | sub esp,N  <>  push ebp | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ALoadSaveState::FindSaveHeader` | 170 | 18 | 2 | limited | SimJP/SimJP.ALoadSaveStateHeaders.txt |
| 2 | `TLocale::Dump` | 503 | 8 | 1 | open | TKernelInterface/TKernelInterface.TLocaleDump.txt |
| 3 | `AScriptMoveManager::Deserialise` | 572 | 9 | 1 | open | SimJP/SimJP.AScriptMoveManagerClear.txt |

## Group 97: 3 functions - sched

`sched | body | test R,R  <>  jmp label | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TFileLexerUTF16::Define` | 172 | 2 | 1 | open | TKernelInterface/TKernelInterface.TFileLexerTokens.txt |
| 2 | `TFileLexerUTF8::Define` | 172 | 2 | 1 | open | TKernelInterface/TKernelInterface.TFileLexerTokens.txt |
| 3 | `TGUIPropertySpec::ctor` | 310 | 2 | 3 | limited | TGuiInterface/TGuiInterface.TGUIPropertySpec.txt |

## Group 98: 3 functions - stack

`stack | body | mov R,dword [R+N]  <>  mov R,dword [R+N] | ours longer`  
same instruction, other stack slot - try reordering local declarations (slots follow declaration order)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIElement::FormatText` | 228 | 23 | 1 | open | TGuiInterface/TGuiInterface.TGUIElement.txt |
| 2 | `TGUIElement::GetPreferredSize` | 328 | 22 | 1 | open | TGuiInterface/TGuiInterface.TGUIElement.txt |
| 3 | `TTerrainShaderHAL::CreateTextureRenderTargets` | 698 | 8 | 1 | open | TTerrainShaderD3D/TTerrainShaderD3D.TTerrainShaderHALTextures.txt |

## Group 99: 3 functions - source

`source | body | mov dword [R+N],R  <>  mov dword [R+N],R | ours shorter`  
alike here, but 14 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFossilMarketDialog::RegenerateInventory` | 251 | 14 | 2 | open | SimJP/SimJP.AFossilMarketDialogMarket.txt |
| 2 | `ARoadPairInteractionNode::CheckForNewInteraction` | 574 | 21 | 1 | open | SimJP/SimJP.ARoadPairInteractionNodeCheck.txt |
| 3 | `AResearchManager::SerialiseResearchList` | 583 | 11 | 1 | open | SimJP/SimJP.AResearchManagerSave.txt |

## Group 100: 3 functions - sched

`sched | body | test R,R  <>  jmp label | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TLocale::GetVolatile` | 262 | 2 | 1 | open | TKernelInterface/TKernelInterface.TLocale.txt |
| 2 | `AActualStaffController::StaffDestroyed` | 267 | 5 | 1 | open | SimJP/SimJP.AActualStaffController.txt |
| 3 | `TGUIActionMap::Create` | 2520 | 34 | 1 | open | TGuiInterface/TGuiInterface.TGUIActionMap.txt |

## Group 101: 3 functions - source

`source | body | mov dword [R+N],N  <>  test R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASafariPoint::RelinkGateAnimation` | 292 | 7 | 2 | open | SimJP/SimJP.ASafariPointRelink.txt |
| 2 | `PGUIListBox::dtor` | 295 | 8 | 8 | limited | PGUICore/PGUICore.PGUIListBox.txt |
| 3 | `PGUITableBox::dtor` | 311 | 7 | 10 | limited | PGUICore/PGUICore.PGUITableBoxCalls.txt |

## Group 102: 3 functions - sched

`sched | body | lea R,[R+N]  <>  lea R,[R] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIElement::DeserialiseTexture` | 295 | 4 | 1 | open | TGuiInterface/TGuiInterface.TGUIElementDeserialise.txt |
| 2 | `AUnitDinosaur::GetActivity` | 363 | 28 | 2 | limited | SimJP/SimJP.AUnitDinosaurDialogs.txt |
| 3 | `AParkManager::GetToggleParkEmergencyInfo` | 379 | 18 | 1 | open | SimJP/SimJP.AParkManagerStrings.txt |

## Group 103: 3 functions - shrink-wrap

`shrink-wrap | prologue | push ebp  <>  sub esp,N | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TKeySequence::GenerateKey` | 320 | 18 | 5 | limited | TRenderInterface/TRenderInterface.TDBase.txt |
| 2 | `TTextureFactory::Dump` | 390 | 33 | 2 | limited | TRenderInterface/TRenderInterface.TTextureFactory.txt |
| 3 | `AMission::FocusRequirementsMet` | 608 | 37 | 1 | open | SimJP/SimJP.AMissionFocusRequirements.txt |

## Group 104: 3 functions - calls

`calls | only the original: tfree, tmalloc | only ours: operator delete (no known address), operator new (no known address)`  
the original calls tfree, tmalloc, ours does not; ours calls operator delete (no known address), operator new (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitFactoryUnitType::AddUnitStaticData` | 328 | 31 | 2 | open | SimJP/SimJP.AUnitFactoryUnitType.txt |
| 2 | `ADinoList::ExpandDinoMask` | 504 | 55 | 1 | open | SimJP/SimJP.ADinoListFind.txt |
| 3 | `AFossilHuntGround::AssignOptionalDinosaur` | 720 | 101 | 1 | open | SimJP/SimJP.AFossilHuntGroundSites.txt |

## Group 105: 3 functions - sched

`sched | body | je label  <>  jne label | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTransformObject::GetLocalMatrix` | 376 | 27 | 1 | limited | TRenderInterface/TRenderInterface.TTransformObject.txt |
| 2 | `TTextureResourceHAL::Validate` | 438 | 54 | 1 | open | TRenderD3DInterface/TRenderD3DInterface.TTextureResourceHALCreate.txt |
| 3 | `TTransformObject::Push` | 488 | 17 | 1 | limited | TRenderInterface/TRenderInterface.TTransformObject.txt |

## Group 106: 2 functions - fp

`fp | prologue | fld dword [addr]  <>  fld dword [R] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADynamics::SetFriction` | 20 | 3 -Op? | 3 | limited | SimJP/SimJP.ADynamics.txt |
| 2 | `TMatrix44::SetFromQuaternion` | 239 | 40 | 4 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 107: 2 functions - fp

`fp | prologue | fadd st(N)  <>  fmul dword [addr] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFreeCamera::InputRotateRight` | 26 | 1 | 1 | limited | SimJP/SimJP.AFreeCamera.txt |
| 2 | `AFreeCamera::InputRotateUp` | 26 | 1 | 1 | limited | SimJP/SimJP.AFreeCamera.txt |

## Group 108: 2 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  fld dword [esp+N] | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::CeilToInt` | 31 | 35 | 1 | open | TKernelInterface/TKernelInterface.TMath.txt |
| 2 | `TMath::FloorToInt` | 31 | 36 | 1 | open | TKernelInterface/TKernelInterface.TMath.txt |

## Group 109: 2 functions - fp

`fp | prologue | fld dword [R+N]  <>  fld dword [addr] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACommonBuildingComponent::AddSatChange` | 31 | 4 -Op? | 3 | limited | SimJP/SimJP.ACommonBuildingComponent.txt |
| 2 | `AVisitorInterface::IsAnyDriveVeryHigh` | 80 | 12 | 1 | open | SimJP/SimJP.AVisitorInterfaceNeeds.txt |

## Group 110: 2 functions - branch

`branch | body | jb label  <>  jae label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkEntranceComponent::Imp_UpdateControl` | 31 | 2 | 1 | open | SimJP/SimJP.AParkEntranceComponentMisc.txt |
| 2 | `AVisitorInterface::GetDriveStateThought` | 296 | 18 | 1 | open | SimJP/SimJP.AVisitorInterfaceNeeds.txt |

## Group 111: 2 functions - sched

`sched | body | mov dword [R],R  <>  mov dword [R],R | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TCString::MakeLower` | 32 | 1 | 2 | limited | TKernelInterface/TKernelInterface.TCString.txt |
| 2 | `TCString::MakeUpper` | 32 | 1 | 2 | limited | TKernelInterface/TKernelInterface.TCString.txt |

## Group 112: 2 functions - branch

`branch | prologue | jbe label  <>  ja label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisitorInterface::CanCheckForSteerInteraction` | 35 | 2 | 2 | limited | SimJP/SimJP.AVisitorInterface.txt |
| 2 | `ATurretComponent::CanFireGun` | 38 | 2 | 3 | limited | SimJP/SimJP.ATurretComponent.txt |

## Group 113: 2 functions - regalloc

`regalloc | prologue | push ebp  <>  push esi | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRandom::RandRaw` | 41 | 0 | 2 | limited | TKernelInterface/TKernelInterface.TRandomCalls.txt |
| 2 | `ATreeManager::PlayTreeKnockSound` | 118 | 0 | 1 | open | SimJP/SimJP.ATreeManagerCache.txt |

## Group 114: 2 functions - source

`source | prologue | inc R  <>  lea R,[R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASteerManager::NewVisitID` | 53 | 16 | 1 | open | SimJP/SimJP.ASteerManager.txt |
| 2 | `TTerrainInterface::IncreaseVertexCacheTStamp` | 75 | 15 | 1 | limited | TTerrainInterface/TTerrainInterface.TTerrainInterface.txt |

## Group 115: 2 functions - source

`source | body | xor R,R  <>  fld dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBuilding::GetAestheticEffectMonthlyCost` | 55 | 4 | 2 | open | SimJP/SimJP.AUnitBuildingAccess.txt |
| 2 | `ASimJPTerrain::IsSafeToPlaceStructure` | 491 | 17 | 2 | open | SimJPTerrain/SimJPTerrain.ASimJPTerrainSafety.txt |

## Group 116: 2 functions - regalloc

`regalloc | prologue | lea ecx,[ecx+edx]  <>  lea ecx,[edx+ecx] | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUIDMap::RetrieveTempPtr` | 59 | 0 | 1 | open | SimJP/SimJP.AUIDMapBuckets.txt |
| 2 | `AUIDMap::Exists` | 68 | 0 | 2 | limited | SimJP/SimJP.AUIDMapBuckets.txt |

## Group 117: 2 functions - source

`source | body | mov R,R  <>  fchs | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitDinosaurDebugDialog::OnHungerValueChange` | 62 | 3 | 1 | open | SimJP/SimJP.AUnitDinosaurDebugDialogSliders.txt |
| 2 | `AUnitDinosaurDebugDialog::OnThirstValueChange` | 62 | 3 | 1 | open | SimJP/SimJP.AUnitDinosaurDebugDialogSliders.txt |

## Group 118: 2 functions - calls

`calls | only the original: FUN_00674130 | only ours: TLocalisedString::Delete`  
the original calls FUN_00674130, ours does not; ours calls TLocalisedString::Delete, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGUIInputContext::AddWidgetAction` | 63 | 10 | 1 | open | SimJP/SimJP.AGUIInputContext.txt |
| 2 | `AGUIInputContext::UpdateStatusDisplay` | 207 | 21 | 2 | limited | SimJP/SimJP.AGUIInputContext.txt |

## Group 119: 2 functions - source

`source | body | lea R,[R+R+N]  <>  lea R,[R+R+N] | same size`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TFileLexerUTF16::ComputePreprocessorAllow` | 68 | 3 | 2 | open | TKernelInterface/TKernelInterface.TFileLexerNames.txt |
| 2 | `TFileLexerUTF8::ComputePreprocessorAllow` | 68 | 3 | 2 | open | TKernelInterface/TKernelInterface.TFileLexerNames.txt |

## Group 120: 2 functions - fp

`fp | body | fld dword [R+N]  <>  fstp dword [R] | ours longer`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVector3::SetUnitVectorProjection` | 69 | 9 | 4 | limited | TKernelInterface/TKernelInterface.TVectorCalls.txt |
| 2 | `TVector3::SetVectorProjection` | 69 | 6 | 3 | limited | TKernelInterface/TKernelInterface.TVector3Calls.txt |

## Group 121: 2 functions - branch

`branch | prologue | jne label  <>  je label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAmbientSoundManager::SetNewWeather` | 70 | 2 | 2 | open | SimJP/SimJP.AAmbientSoundManagerSounds.txt |
| 2 | `ABINKMoviePlayer::Update` | 104 | 2 | 2 | open | SimJP/SimJP.ABINKMoviePlayerPlayback.txt |

## Group 122: 2 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  mov ebp,ecx | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIFont::RemoveGlyph` | 71 | 41 | 1 | open | TGuiInterface/TGuiInterface.TGUIFontGlyphs.txt |
| 2 | `AUnitBalloon::ctor` | 386 | 15 | 1 | open | Units/Units.AUnitStaffUnits.txt |

## Group 123: 2 functions - source

`source | body | mov R,dword [R+N]  <>  mov byte [R+N],R | ours shorter`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeDistribution::GetType1PointFromUISquare` | 71 | 3 | 2 | limited | SimJP/SimJP.ATreeDistributionRegion.txt |
| 2 | `ATreeDistribution::GetType2PointFromUISquare` | 71 | 3 | 2 | limited | SimJP/SimJP.ATreeDistributionRegion.txt |

## Group 124: 2 functions - fp

`fp | body | fld dword [addr]  <>  fld dword [R+N] | same size`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkTime::UpdateCalander` | 72 | 3 | 1 | open | SimJP/SimJP.AParkTime.txt |
| 2 | `AParkTime::Serialise` | 305 | 2 | 2 | limited | SimJP/SimJP.AParkTime.txt |

## Group 125: 2 functions - fp

`fp | body | fmul dword [addr]  <>  fld dword [addr] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoBehaviourLOD::UpdateExhaustion` | 78 | 2 | 1 | open | SimJP/SimJP.ADinoBehaviourLODVars.txt |
| 2 | `ADinoBehaviourLOD::UpdateGeneral` | 261 | 8 | 1 | open | SimJP/SimJP.ADinoBehaviourLODVars.txt |

## Group 126: 2 functions - shrink-wrap

`shrink-wrap | prologue | sub esp,N  <>  push edi | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TScheduler::dtor` | 79 | 35 | 2 | limited | TKernelInterface/TKernelInterface.TScheduler.txt |
| 2 | `AParkEventSystem::EventNameToId` | 92 | 40 | 2 | limited | SimJP/SimJP.AParkEventSystem.txt |

## Group 127: 2 functions - branch

`branch | prologue | jne label  <>  je label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ALiftAnimation::CanPathUserExit` | 80 | 10 | 1 | open | SimJP/SimJP.ALiftAnimationMisc.txt |
| 2 | `AShootingUnitComponent::ReloadWeapon` | 131 | 12 | 2 | limited | SimJP/SimJP.AShootingUnitComponentWeapon.txt |

## Group 128: 2 functions - sched

`sched | prologue | je label  <>  jne label | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitDinosaur::MatchIsLiveHerbivoreDinosaur` | 81 | 4 | 2 | open | SimJP/SimJP.AUnitDinosaur.txt |
| 2 | `AFossilHuntWorldMap::GetIconTypeForGround` | 87 | 8 | 1 | open | SimJP/SimJP.AFossilHuntWorldMapMisc.txt |

## Group 129: 2 functions - shrink-wrap

`shrink-wrap | prologue | movzx ebp,word [esp+N]  <>  push ebp | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::IsPlaymate` | 83 | 12 | 1 | open | SimJP/SimJP.AActiveUnit.txt |
| 2 | `AActiveUnit::IsPreferredPrey` | 83 | 12 | 1 | open | SimJP/SimJP.AActiveUnit.txt |

## Group 130: 2 functions - sched

`sched | body | xor R,R  <>  add R,N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFossilHuntManager::AreAllUnlockedSitesExhausted` | 83 | 1 | 2 | limited | SimJP/SimJP.AFossilHuntManagerGrounds.txt |
| 2 | `ADNAInventoryDialog::FindDNAItem` | 125 | 1 | 2 | limited | SimJP/SimJP.ADNAInventoryDialogLists.txt |

## Group 131: 2 functions - source

`source | body | add R,-N  <>  mov R,dword [R+N] | ours shorter`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniGameFollowCamera::OnUpdate` | 84 | 3 | 1 | open | SimJP/SimJP.AMiniGameFollowCamera.txt |
| 2 | `ASelectState::SetContextButtonOrder` | 191 | 10 | 2 | open | SimJP/SimJP.ASelectState.txt |

## Group 132: 2 functions - source

`source | body | mov R,R  <>  movsx R,R | ours longer`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUITRTextureFactory::GetTextureID` | 90 | 3 | 1 | open | PGUIRenderer/PGUIRenderer.PGUITRTextureFactoryCalls.txt |
| 2 | `PGUITRTextureFactory::ReserveTextureID` | 90 | 3 | 1 | open | PGUIRenderer/PGUIRenderer.PGUITRTextureFactoryCalls.txt |

## Group 133: 2 functions - source

`source | body | mov R,dword [R]  <>  lea R,[R+N] | ours longer`  
alike here, but 5 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSun::SetBiasColour` | 93 | 5 | 2 | limited | TRenderInterface/TRenderInterface.TEnvironment.txt |
| 2 | `AArtifactPlacementState::OnActivate` | 195 | 2 | 1 | open | SimJP/SimJP.AArtifactPlacementStatePlacement.txt |

## Group 134: 2 functions - sched

`sched | body | mov dword [R+N],R  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUIDMap::DeleteProxy` | 94 | 1 | 1 | open | SimJP/SimJP.AUIDMapBuckets.txt |
| 2 | `TGUIWidget::AddWidget` | 115 | 1 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetCalls.txt |

## Group 135: 2 functions - regalloc

`regalloc | prologue | mov edx,dword [esp+N]  <>  mov ecx,dword [esp+N] | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::RotateVector` | 95 | 0 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |
| 2 | `TMatrix44::TransformVector` | 104 | 0 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 136: 2 functions - source

`source | body | push R  <>  mov R,dword [addr] | same size`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitRoadBuilding::Deserialise` | 99 | 2 | 2 | limited | SimJP/SimJP.AUnitRoadBuildingSave.txt |
| 2 | `AUnitRoadBuilding::Serialise` | 99 | 2 | 2 | limited | SimJP/SimJP.AUnitRoadBuildingSave.txt |

## Group 137: 2 functions - source

`source | body | cmp R,dword [R+N]  <>  mov R,dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASteerManager::IsPassable` | 101 | 8 | 3 | limited | SimJP/SimJP.ASteerManagerPaths.txt |
| 2 | `ASteerManager::IsPassable` | 142 | 12 | 3 | limited | SimJP/SimJP.ASteerManagerPaths.txt |

## Group 138: 2 functions - source

`source | body | mov R,R  <>  mov R,dword [R] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIComponent::IsReferencingFont` | 108 | 12 | 2 | limited | TGuiInterface/TGuiInterface.TGUIComponent.txt |
| 2 | `TGUIComponent::IsReferencingTextureSection` | 108 | 12 | 2 | limited | TGuiInterface/TGuiInterface.TGUIComponent.txt |

## Group 139: 2 functions - shrink-wrap

`shrink-wrap | prologue | mov ebp,ecx  <>  push ebx | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGameController::UnloadTextures` | 111 | 13 | 1 | open | SimJP/SimJP.AGameController.txt |
| 2 | `AWeatherForecastPopup::UpdateAllLabels` | 122 | 12 | 1 | open | SimJP/SimJP.AWeatherForecastPopupCalls.txt |

## Group 140: 2 functions - sched

`sched | body | movzx R,word [R+N]  <>  mov R,R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeDistribution::GetType1PointInRegion` | 111 | 2 | 2 | limited | SimJP/SimJP.ATreeDistributionRegion.txt |
| 2 | `ATreeDistribution::GetType2PointInRegion` | 111 | 2 | 2 | limited | SimJP/SimJP.ATreeDistributionRegion.txt |

## Group 141: 2 functions - sched

`sched | body | xor R,R  <>  mov R,dword [addr] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGUIRenderModel::SetModel` | 112 | 1 | 1 | open | SimJP/SimJP.AGUIRenderModelScene.txt |
| 2 | `AGameMenuState::ToggleEmergencyMode` | 218 | 1 | 2 | limited | SimJP/SimJP.AGameMenuStateActivation.txt |

## Group 142: 2 functions - fp

`fp | body | fild dword [addr]  <>  fld dword [R+N] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWeatherManager::InitHeatwave` | 112 | 2 | 1 | open | SimJP/SimJP.AWeatherManagerTypes.txt |
| 2 | `AWeatherManager::InitLightRain` | 185 | 2 | 1 | open | SimJP/SimJP.AWeatherManagerTypes.txt |

## Group 143: 2 functions - source

`source | body | mov R,dword [R+N]  <>  lea R,[R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASecurityCameraComponent::LookAtTarget` | 114 | 2 | 2 | limited | SimJP/SimJP.ASecurityCameraComponentTargets.txt |
| 2 | `AUnitHelicopter::AddPassenger` | 256 | 3 | 2 | limited | SimJP/SimJP.AUnitHelicopterPassengers.txt |

## Group 144: 2 functions - sched

`sched | body | xor R,R  <>  mov R,R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TThreadManager::FindThread` | 116 | 2 | 1 | limited | TKernelInterface/TKernelInterface.TThread.txt |
| 2 | `TTerrainInterface::CacheSectionHeights` | 136 | 4 | 2 | limited | TTerrainInterface/TTerrainInterface.TTerrainInterface.txt |

## Group 145: 2 functions - source

`source | body | mov dword [R],R  <>  mov R,dword [R+N] | same size`  
alike here, but 8 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACreatureSteer::SetSeekPoint` | 127 | 8 | 1 | open | SimJP/SimJP.ACreatureSteerTargets.txt |
| 2 | `TGUIScreen::ChangeWidgetFocus` | 666 | 7 | 1 | open | TGuiInterface/TGuiInterface.TGUIScreenCopy.txt |

## Group 146: 2 functions - sched

`sched | body | lea R,[R+N]  <>  mov R,byte [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnit::Deserialise` | 127 | 2 | 5 | limited | SimJP/SimJP.AUnitLoad.txt |
| 2 | `AUnitHelicopter::Deserialise` | 551 | 1 | 1 | open | SimJP/SimJP.AUnitHelicopterSave.txt |

## Group 147: 2 functions - calls

`calls | only the original: FUN_00465e70`  
the original calls FUN_00465e70, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACheatActivator::FillCheatMenu` | 129 | 11 | 2 | open | SimJP/SimJP.ACheatActivatorCodes.txt |
| 2 | `ACheatActivator::TriggerCheatPopup` | 228 | 26 | 2 | limited | SimJP/SimJP.ACheatActivatorInput.txt |

## Group 148: 2 functions - source

`source | body | mov dword [R+N],N  <>  mov dword [R+N],R | ours longer`  
alike here, but 1 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUITextureAnimation::ctor` | 132 | 1 | 1 | open | TGuiInterface/TGuiInterface.TGUITextureAnimationCtors.txt |
| 2 | `ASafariSteer::PrepareRide` | 227 | 1 | 2 | open | SimJP/SimJP.ASafariSteerRide.txt |

## Group 149: 2 functions - shrink-wrap

`shrink-wrap | prologue | mov ebx,dword [esp+N]  <>  push esi | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGatePlacementState::CanGateBePlacedBesideThisPost` | 132 | 32 | 1 | open | SimJP/SimJP.AGatePlacementStateCalls.txt |
| 2 | `ASafariPath::CanPlaceGate` | 134 | 32 | 1 | open | SimJP/SimJP.ASafariPathGates.txt |

## Group 150: 2 functions - sched

`sched | body | lea R,[R+R]  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::CalcPercentageLand` | 135 | 1 | 3 | limited | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |
| 2 | `TGUIWidget::NotifyStyleChanged` | 317 | 1 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetStyle.txt |

## Group 151: 2 functions - calls

`calls | only the original: TCString::ctor`  
the original calls TCString::ctor, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadAddonType::LoadModelFile` | 139 | 10 | 2 | open | SimJP/SimJP.ARoadAddonTypeMisc.txt |
| 2 | `TGUIFont::Deserialise` | 1070 | 49 | 1 | open | TGuiInterface/TGuiInterface.TGUIFontDeserialise.txt |

## Group 152: 2 functions - source

`source | body | (end)  <>  add R,N | ours shorter`  
one side ends early

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVibrationManager::AddVibration` | 141 | 6 | 1 | open | SimJP/SimJP.AVibrationManagerTask.txt |
| 2 | `ATreeManager::ResetInvalidColour` | 224 | 6 | 2 | open | SimJP/SimJP.ATreeManagerCache.txt |

## Group 153: 2 functions - source

`source | body | and R,N  <>  xor R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACamera::MoveForwardsHorizontal` | 142 | 13 | 1 | open | SimJP/SimJP.ACameraMovement.txt |
| 2 | `ACamera::MoveRightHorizontal` | 166 | 13 | 1 | open | SimJP/SimJP.ACameraMovement.txt |

## Group 154: 2 functions - source

`source | body | mov R,dword [R+N]  <>  mov dword [R+N],R | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkinShaderHAL::SetTextureAlphas` | 144 | 5 | 3 | open | TSkinShaderD3D/TSkinShaderD3D.TSkinShaderHALDevice.txt |
| 2 | `TGUIWidget::OrderChildMovePosition` | 235 | 3 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetTree.txt |

## Group 155: 2 functions - calls

`calls | only ours: APerlinNoise::GetSectionTexture`  
ours calls APerlinNoise::GetSectionTexture, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `APerlinNoise::GetCurSectionTextureValue` | 152 | 7 | 2 | limited | SimJPTerrain/SimJPTerrain.APerlinNoise.txt |
| 2 | `APerlinNoise::GetCurSectionTextureValue` | 333 | 37 | 1 | limited | SimJPTerrain/SimJPTerrain.APerlinNoise.txt |

## Group 156: 2 functions - source

`source | body | mov R,dword [R+N]  <>  mov dword [R+N],R | ours longer`  
alike here, but 25 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGUIGameHUD::ctor` | 152 | 25 | 1 | open | SimJP/SimJP.ACorporateInfo.txt |
| 2 | `TMath::PushPointOutOfCapsule2D` | 725 | 31 | 2 | limited | TKernelInterface/TKernelInterface.TMathDynamic.txt |

## Group 157: 2 functions - source

`source | body | xor R,R  <>  test R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMission::IsCurrentResearch` | 152 | 10 | 2 | limited | SimJP/SimJP.AMission.txt |
| 2 | `AAwardManager::Load` | 599 | 15 | 2 | open | SimJP/SimJP.AAwardManagerLoad.txt |

## Group 158: 2 functions - source

`source | body | xor R,R  <>  jmp label | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainInterface::SafeGetHeight` | 154 | 6 | 2 | limited | TTerrainInterface/TTerrainInterface.TTerrainInterface.txt |
| 2 | `AAnimatableObject::PlayAnimExplicitInstant` | 342 | 10 | 2 | open | SimJP/SimJP.AAnimatableObjectPlay.txt |

## Group 159: 2 functions - shrink-wrap

`shrink-wrap | prologue | sub esp,N  <>  push ebx | same size`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainDecal::RemoveTrisWithMatchingPos2` | 159 | 11 | 1 | open | TTerrainInterface/TTerrainInterface.TTerrainDecalPolys.txt |
| 2 | `AMiniSafariState::ReturnToGame` | 181 | 6 | 1 | open | SimJP/SimJP.AMiniSafariState.txt |

## Group 160: 2 functions - fp

`fp | body | fld qword [addr]  <>  fld dword [addr] | same size`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAnimatableObject::PlayAnim` | 167 | 1 | 2 | limited | SimJP/SimJP.AAnimatableObjectPlay.txt |
| 2 | `AAnimatableObject::PlayAnim` | 183 | 1 | 2 | limited | SimJP/SimJP.AAnimatableObjectPlay.txt |

## Group 161: 2 functions - calls

`calls | only ours: TKeyFrame::dtor`  
ours calls TKeyFrame::dtor, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSequence::dtor` | 169 | 10 | 7 | limited | TRenderInterface/TRenderInterface.TDBaseCalls2.txt |
| 2 | `TSequence::DeleteData` | 189 | 10 | 8 | limited | TRenderInterface/TRenderInterface.TDBaseCalls.txt |

## Group 162: 2 functions - source

`source | body | cmp R,N  <>  cmp R,N | ours longer`  
alike here, but 13 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAttachmentObject::OnRenderChange` | 169 | 13 | 1 | open | SimJP/SimJP.AAttachmentObjectShow.txt |
| 2 | `ACreatureSteer::GetCommandDir` | 284 | 58 | 1 | open | SimJP/SimJP.ACreatureSteerCommand.txt |

## Group 163: 2 functions - source

`source | body | movzx R,R  <>  mov R,dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAnimationState::GetNextAnimation` | 169 | 6 | 1 | open | SimJP/SimJP.AAnimationStateEntries.txt |
| 2 | `AGUIInputContext::SetContextCommand` | 240 | 7 | 2 | limited | SimJP/SimJP.AGUIInputContext.txt |

## Group 164: 2 functions - source

`source | body | jmp label  <>  mov R,byte [R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::SetMusterAngry` | 172 | 11 | 1 | open | SimJP/SimJP.AActiveUnitScript.txt |
| 2 | `AActiveUnit::SetMusterAngryAttack` | 172 | 11 | 1 | open | SimJP/SimJP.AActiveUnitScript.txt |

## Group 165: 2 functions - source

`source | body | mov dword [R+N],N  <>  mov dword [R+N],N | same size`  
alike here, but 1 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIMenuTree::ctor` | 180 | 1 | 1 | limited | PGUICore/PGUICore.PGUIMenuTreeCalls.txt |
| 2 | `AMission::ShowMissionFailure` | 328 | 2 | 2 | limited | SimJP/SimJP.AMission.txt |

## Group 166: 2 functions - source

`source | body | lea R,[R+N]  <>  mov dword [R+N],R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSun::SetTheta` | 191 | 10 | 1 | limited | TRenderInterface/TRenderInterface.TEnvironment.txt |
| 2 | `PGUIListBox::RefreshItemList` | 837 | 54 | 1 | open | PGUICore/PGUICore.PGUIListBoxLayout.txt |

## Group 167: 2 functions - sched

`sched | body | inc R  <>  jmp label | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TFileLexerUTF16::Undef` | 192 | 3 | 2 | open | TKernelInterface/TKernelInterface.TFileLexerTokens.txt |
| 2 | `TFileLexerUTF8::Undef` | 192 | 3 | 2 | open | TKernelInterface/TKernelInterface.TFileLexerTokens.txt |

## Group 168: 2 functions - source

`source | body | mov R,dword [R+N]  <>  mov R,dword [R] | ours longer`  
alike here, but 1 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AInteriorAnimatingPath::dtor` | 195 | 1 | 1 | open | SimJP/SimJP.AInteriorAnimatingPathUsers.txt |
| 2 | `AInteriorAnimatingPathData::dtor` | 525 | 3 | 1 | open | SimJP/SimJP.AInteriorAnimatingPathDataLists.txt |

## Group 169: 2 functions - source

`source | body | movsx R,word [R+N]  <>  xor R,R | ours shorter`  
alike here, but 7 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIToggleButton::Pack` | 200 | 7 | 1 | open | PGUICore/PGUICore.PGUIToggleButtonLayout.txt |
| 2 | `PGUIStackLayout::DoPack` | 1887 | 160 | 1 | open | PGUICore/PGUICore.PGUIStackLayoutPack.txt |

## Group 170: 2 functions - sched

`sched | body | inc R  <>  mov R,dword [addr] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeManager::IncreaseEntireDensity` | 200 | 1 | 1 | open | SimJP/SimJP.ATreeManagerCache.txt |
| 2 | `ATreeManager::ReduceEntireDensity` | 265 | 1 | 2 | limited | SimJP/SimJP.ATreeManagerCreate.txt |

## Group 171: 2 functions - fp

`fp | body | fstp qword [R+N]  <>  fstp xword [R+N] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AScriptMoveState::OnDissolved` | 201 | 4 | 1 | open | SimJP/SimJP.AScriptMoveStateConstructor.txt |
| 2 | `AAmbientSoundManager::UpdateLightRainSound` | 239 | 14 -Op? | 1 | open | SimJP/SimJP.AAmbientSoundManagerSounds.txt |

## Group 172: 2 functions - source

`source | body | cmp R,R  <>  mov dword [R],R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `APathLayingState::DestroyAllPathDecals` | 205 | 4 | 1 | open | SimJP/SimJP.APathLayingStateDecals.txt |
| 2 | `AInputMap::ClearInputMapping` | 408 | 6 | 1 | open | SimJP/SimJP.AInputMapLookup.txt |

## Group 173: 2 functions - source

`source | body | mov R,R  <>  mov R,dword [R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIInterface::DeleteTopLevelInstance` | 207 | 6 | 1 | open | TGuiInterface/TGuiInterface.TGUIInterfaceInstances.txt |
| 2 | `AUnitBuilding::GetDialog` | 259 | 11 | 2 | limited | SimJP/SimJP.AUnitBuildingAccess.txt |

## Group 174: 2 functions - source

`source | body | mov R,dword [R+N]  <>  mov dword [R+N],R | ours shorter`  
alike here, but 10 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::LineVsLine2D` | 213 | 10 | 3 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 2 | `TMath::RayVsCircle3D` | 259 | 9 | 3 | limited | TKernelInterface/TKernelInterface.TMath.txt |

## Group 175: 2 functions - source

`source | body | test R,R  <>  cmp R,N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACreatureSteer::HardAvoidObject` | 217 | 9 | 2 | limited | SimJP/SimJP.ACreatureSteerCommand.txt |
| 2 | `PPropertyReader::Load` | 267 | 20 | 2 | limited | PPropertyParser/PPropertyParser.PPropertyReaderCalls.txt |

## Group 176: 2 functions - sched

`sched | body | mov R,N  <>  mov dword [R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TInputDevice::StartRepeat` | 231 | 2 | 5 | limited | TInputInterface/TInputInterface.TInputDevice.txt |
| 2 | `TInputDevice::Latch` | 423 | 1 | 6 | limited | TInputInterface/TInputInterface.TInputDevice.txt |

## Group 177: 2 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  mov ebx,ecx | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMissionController::EndCurrentMission` | 231 | 112 | 5 | limited | SimJP/SimJP.AMissionControllerMissions.txt |
| 2 | `AMissionController::dtor` | 404 | 109 | 5 | limited | SimJP/SimJP.AMissionControllerConstructors.txt |

## Group 178: 2 functions - source

`source | body | mov R,dword [R+N]  <>  mov R,dword [R+N] | same size`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkEventSystem::SerialiseMessages` | 232 | 3 | 1 | open | SimJP/SimJP.AParkEventSystemFolders.txt |
| 2 | `AInteriorNetwork::Create` | 630 | 9 | 2 | limited | SimJP/SimJP.AInteriorNetworkData.txt |

## Group 179: 2 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  sub esp,N | same size`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeManager::EmptyCache` | 234 | 15 | 1 | open | SimJP/SimJP.ATreeManagerCache.txt |
| 2 | `AUnitDinosaurDialog::UpdateFields` | 426 | 16 | 2 | limited | SimJP/SimJP.AUnitDinosaurDialogFields.txt |

## Group 180: 2 functions - source

`source | body | mov dword [R+N],N  <>  fld dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitHelicopter::SetRender` | 289 | 16 | 1 | open | SimJP/SimJP.AUnitHelicopterRender.txt |
| 2 | `AUnitVehicle::SetRender` | 335 | 14 | 1 | open | SimJP/SimJP.AUnitVehicleParticles.txt |

## Group 181: 2 functions - stack

`stack | body | mov dword [R+N],R  <>  mov dword [R+N],R | ours longer`  
same instruction, other stack slot - try reordering local declarations (slots follow declaration order)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkEventSystem::ApplyFilter` | 296 | 34 | 2 | open | SimJP/SimJP.AParkEventSystemFilters.txt |
| 2 | `ASimJPHeightFieldGeneration::CreateCircle` | 649 | 22 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGenerationShapes.txt |

## Group 182: 2 functions - source

`source | body | je label  <>  mov R,dword [R] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AResearchDialog::dtor` | 308 | 2 | 1 | open | SimJP/SimJP.AResearchDialogDestructor.txt |
| 2 | `AFossilMarketDialog::dtor` | 643 | 1 | 1 | open | SimJP/SimJP.AFossilMarketDialogDestructor.txt |

## Group 183: 2 functions - source

`source | body | jmp label  <>  cmp R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `Token::assign` | 316 | 26 | 1 | open | TKernelInterface/TKernelInterface.TFileLexerTokenAssign.txt |
| 2 | `Token::assign` | 316 | 26 | 1 | open | TKernelInterface/TKernelInterface.TFileLexerTokenAssign.txt |

## Group 184: 2 functions - shrink-wrap

`shrink-wrap | prologue | sub esp,N  <>  push edi | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::MakeRGBA` | 329 | 96 | 4 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |
| 2 | `TRenderInterface::FindDevice` | 526 | 57 | 2 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 185: 2 functions - calls

`calls | only ours: TMatrix44::Set`  
ours calls TMatrix44::Set, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWallManager::RenderModel` | 329 | 24 | 1 | open | SimJP/SimJP.AWallManagerModels.txt |
| 2 | `TRenderInterface::ctor` | 690 | 105 | 3 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 186: 2 functions - source

`source | body | lea R,[R]  <>  lea R,[R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWindowsControlsOptionsDialog::ProcessInput` | 333 | 7 | 1 | open | SimJP/SimJP.AWindowsControlsOptionsDialogInput.txt |
| 2 | `AVisRideComponent::Deserialise` | 1017 | 26 | 1 | open | SimJP/SimJP.AVisRideComponentVisitors.txt |

## Group 187: 2 functions - source

`source | body | lea R,[R+N]  <>  mov R,dword [R+N] | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIInputContext::UpdateStatusDisplay` | 340 | 1 | 1 | open | TGuiInterface/TGuiInterface.TGUIInputContextCommands.txt |
| 2 | `ADNAInventoryDialog::dtor` | 892 | 6 | 1 | open | SimJP/SimJP.ADNAInventoryDialogDestructor.txt |

## Group 188: 2 functions - source

`source | body | mov dword [R],R  <>  mov dword [R+N],R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIScreen::RefreshPointerPosition` | 363 | 8 | 1 | open | TGuiInterface/TGuiInterface.TGUIScreenInput.txt |
| 2 | `PGUIGridLayout::InitialiseStatic` | 1919 | 101 | 3 | open | PGUICore/PGUICore.PGUIGridLayout.txt |

## Group 189: 2 functions - shrink-wrap

`shrink-wrap | prologue | sub esp,N  <>  push ebp | same size`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::dtor` | 372 | 8 | 6 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |
| 2 | `TLocale::Load` | 1236 | 43 | 1 | open | TKernelInterface/TKernelInterface.TLocaleLoad.txt |

## Group 190: 2 functions - source

`source | body | cmp R,R  <>  mov dword [R+N],R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AInputMap::ClearInputMapping` | 408 | 7 | 1 | open | SimJP/SimJP.AInputMapLookup.txt |
| 2 | `TInputDXDeviceMouse::ProcessEvents` | 978 | 20 | 3 | limited | TInputDXInterface/TInputDXInterface.TInputDXDeviceMouse.txt |

## Group 191: 2 functions - branch

`branch | body | jge label  <>  jl label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightField::MultipleBuffersGetData` | 409 | 40 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldBuffers.txt |
| 2 | `ASimJPHeightField::MultipleBuffersSetData` | 982 | 29 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldBuffers.txt |

## Group 192: 2 functions - source

`source | body | mov dword [R+N],R  <>  mov dword [R+N],R | ours longer`  
alike here, but 14 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadNetwork::PreSerialise` | 411 | 14 | 1 | open | SimJP/SimJP.ARoadNetworkGrid.txt |
| 2 | `ASimJPHeightFieldGeneration::CopyRegion` | 466 | 73 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGenerationCalls.txt |

## Group 193: 2 functions - source

`source | body | mov dword [R+N],R  <>  mov R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParticleSystem::OnUpdate` | 411 | 55 | 2 | limited | SimJP/SimJP.AParticleSystem.txt |
| 2 | `AResearchItem::Load` | 1628 | 9 | 1 | open | SimJP/SimJP.AResearchItemLoad.txt |

## Group 194: 2 functions - source

`source | body | mov R,N  <>  mov R,N | ours shorter`  
alike here, but 34 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::SaveAsFullQuality` | 444 | 34 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGenerationCalls.txt |
| 2 | `ASimJPHeightFieldGeneration::SaveAsErrorPPM` | 1009 | 72 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGenerationPPM.txt |

## Group 195: 2 functions - source

`source | body | lea R,[R+N]  <>  lea R,[R] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AOptions::PutOption` | 460 | 20 | 2 | open | SimJP/SimJP.AOptionsWriting.txt |
| 2 | `AOptions::PutOption` | 564 | 25 | 2 | open | SimJP/SimJP.AOptionsWriting.txt |

## Group 196: 2 functions - shrink-wrap

`shrink-wrap | prologue | mov edx,dword [esp+N]  <>  push esi | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::Invert` | 469 | 137 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44Calls.txt |
| 2 | `AWallManager::IsValidJoin` | 566 | 151 | 1 | open | SimJP/SimJP.AWallManagerPosts.txt |

## Group 197: 2 functions - shrink-wrap

`shrink-wrap | prologue | push esi  <>  mov ebx,esp | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARootTask::Deserialise` | 474 | 31 | 1 | open | SimJP/SimJP.ARootTaskLoading.txt |
| 2 | `AUnitManager::OnCreate` | 775 | 7 | 1 | open | SimJP/SimJP.AUnitManagerOnCreate.txt |

## Group 198: 2 functions - source

`source | body | mov dword [R+N],N  <>  mov dword [R+N],N | ours longer`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUITableBox::ctor` | 504 | 2 | 1 | limited | PGUICore/PGUICore.PGUITableBox.txt |
| 2 | `TGUIInterface::ctor` | 570 | 25 | 1 | open | TGuiInterface/TGuiInterface.TGUIInterfaceConstructor.txt |

## Group 199: 2 functions - sched

`sched | body | mov R,dword [R+N]  <>  mov R,dword [addr] | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAvoidBeaconComponent::RefreshUnitCache` | 533 | 3 | 2 | limited | SimJP/SimJP.AAvoidBeaconComponentCache.txt |
| 2 | `AUnitHelicopterCommon::Deserialise` | 786 | 2 | 2 | limited | SimJP/SimJP.AUnitHelicopterCommonSerialise.txt |

## Group 200: 2 functions - stack

`stack | body | mov dword [R+N],R  <>  mov dword [R+N],R | ours shorter`  
same instruction, other stack slot - try reordering local declarations (slots follow declaration order)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASaveData::ReadClassBlock` | 621 | 36 | 1 | open | SimJP/SimJP.ASaveDataClasses.txt |
| 2 | `TDImp::ImportKeySequence` | 1813 | 179 | 3 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 201: 2 functions - sched

`sched | body | test R,R  <>  inc R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMissionParser::ParseAction` | 696 | 1 | 4 | limited | SimJP/SimJP.AMissionParser.txt |
| 2 | `AFSMParser::ParseAction` | 702 | 1 | 3 | limited | SimJP/SimJP.AFSMParser.txt |

## Group 202: 2 functions - source

`source | body | xor R,R  <>  test R,R | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASteerInteractionManager::Create` | 717 | 5 | 2 | open | SimJP/SimJP.ASteerInteractionManagerCreate.txt |
| 2 | `AResearchManager::Load` | 743 | 15 | 2 | open | SimJP/SimJP.AResearchManagerLoad.txt |

## Group 203: 2 functions - calls

`calls | only ours: TRenderPacket::GetMesh, TRenderPacket::GetModelViewMatrix`  
ours calls TRenderPacket::GetMesh, TRenderPacket::GetModelViewMatrix, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSpriteShaderHAL::Render` | 1054 | 57 | 1 | open | TSpriteShaderD3D/TSpriteShaderD3D.TSpriteShaderHALRender.txt |
| 2 | `TSysShaderHAL::Render` | 1199 | 32 | 1 | open | TSysShaderD3D/TSysShaderD3D.TSysShaderHALRender.txt |

## Group 204: 1 functions - shrink-wrap

`shrink-wrap | prologue | push esi  <>  mov dword [ecx],ADDR | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGUITextureFactory::dtor` | 13 | 3 | 1 | open | SimJP/SimJP.AHudElementDestructors.txt |

## Group 205: 1 functions - source

`source | epilogue | mov R,dword [R+N]  <>  ret N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGenericPriList::operator=` | 19 | 2 | 4 | limited | TKernelInterface/TKernelInterface.TCStringPoolFile.txt |

## Group 206: 1 functions - branch

`branch | prologue | je label  <>  jne label | ours longer`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAxon::SetWeight` | 22 | 2 | 3 | limited | SimJP/SimJP.AAxon.txt |

## Group 207: 1 functions - calls

`calls | only the original: TVector2::Set`  
the original calls TVector2::Set, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVector2::ctor` | 26 | 8 | 1 | open | TKernelInterface/TKernelInterface.TAABox.txt |

## Group 208: 1 functions - source

`source | prologue | fld dword [R+N]  <>  mov R,N | ours shorter`  
alike here, but 4 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACorporateInfo::GetCurrentCEO` | 26 | 4 | 3 | limited | SimJP/SimJP.ACorporateInfo.txt |

## Group 209: 1 functions - sched

`sched | prologue | mov word [R+N],R  <>  mov dword [R+N],N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParticles::ctor` | 26 | 1 | 1 | open | SimJP/SimJP.AParticles.txt |

## Group 210: 1 functions - source

`source | prologue | mov R,byte [R+N]  <>  fld dword [addr] | ours shorter`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFollowCamera::ConstMaxPitch` | 27 | 3 | 6 | limited | SimJP/SimJP.AFollowCamera.txt |

## Group 211: 1 functions - fp

`fp | prologue | fstp qword [R+N]  <>  fstp xword [R+N] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAirSteer::GetMaxSpeed` | 28 | 3 | 2 | limited | SimJP/SimJP.AAirSteer.txt |

## Group 212: 1 functions - branch

`branch | body | ja label  <>  jbe label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWeatherManager::GetWeatherInterp` | 29 | 2 | 3 | limited | SimJP/SimJP.AWeatherManager.txt |

## Group 213: 1 functions - calls

`calls | only the original: AUnitAestheticBoostEffect::IsActive`  
the original calls AUnitAestheticBoostEffect::IsActive, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitAestheticBoostEffect::GetMonthlyCost` | 30 | 8 | 1 | open | SimJP/SimJP.AUnitAestheticBoostEffect.txt |

## Group 214: 1 functions - calls

`calls | only the original: TVector3::Set`  
the original calls TVector3::Set, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVector3::ctor` | 31 | 10 | 1 | open | TKernelInterface/TKernelInterface.TAABox.txt |

## Group 215: 1 functions - source

`source | prologue | mov R,dword [R+N]  <>  mov R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRandom::GetInt` | 32 | 8 | 2 | limited | TKernelInterface/TKernelInterface.TRandom.txt |

## Group 216: 1 functions - calls

`calls | only the original: TPooledCString::Delete | only ours: TPCString::dtor (no known address)`  
the original calls TPooledCString::Delete, ours does not; ours calls TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `Font::dtor` | 34 | 13 | 1 | limited | PGUIRenderer/PGUIRenderer.PGUITRFontFactory.txt |

## Group 217: 1 functions - sched

`sched | epilogue | mov dword [R+N],R  <>  mov dword [R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMissionFSMState::ctor` | 34 | 1 | 1 | open | SimJP/SimJP.AMissionFSM.txt |

## Group 218: 1 functions - fp

`fp | prologue | fld dword [addr]  <>  fcomp dword [addr] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ANeuralNet::SWAF` | 35 | 5 | 1 | open | SimJP/SimJP.ANeuralNetSigmoid.txt |

## Group 219: 1 functions - sched

`sched | prologue | mov R,dword [addr]  <>  mov dword [R+N],N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATurretComponent::SetState_UserControlled` | 36 | 1 | 2 | limited | SimJP/SimJP.ATurretComponent.txt |

## Group 220: 1 functions - regalloc

`regalloc | prologue | push edi  <>  push ebp | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TIndexBlockResource::Unlock` | 37 | 0 | 2 | limited | TRenderD3DInterface/TRenderD3DInterface.TD3DIndexBlockResource.txt |

## Group 221: 1 functions - shrink-wrap

`shrink-wrap | prologue | push esi  <>  mov eax,dword [esp+N] | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATacMapState::CopyStaticTextureIntoDynamic` | 37 | 5 | 1 | open | SimJP/SimJP.ATacMapStateActivate.txt |

## Group 222: 1 functions - source

`source | prologue | mov R,dword [R]  <>  sub R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASteer::GetSpeedFromModifier` | 37 | 7 -Op? | 3 | limited | SimJP/SimJP.ASteer.txt |

## Group 223: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  movsx R,byte [R+N] | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUserData::PostDeserialiseLink` | 38 | 1 | 1 | open | SimJP/SimJP.AInteriorPathUserData.txt |

## Group 224: 1 functions - sched

`sched | epilogue | mov byte [R+N],N  <>  mov R,N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AManualInteraction::IsFinished` | 40 | 1 | 1 | open | SimJP/SimJP.AManualInteraction.txt |

## Group 225: 1 functions - sched

`sched | prologue | add R,N  <>  test R,R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARenderer::AddRenderObject` | 41 | 1 | 1 | open | SimJP/SimJP.ARendererRenderObjects.txt |

## Group 226: 1 functions - sched

`sched | prologue | mov R,dword [R+N]  <>  mov R,dword [addr] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitDinosaur::GetSpeciesRating` | 41 | 1 | 4 | limited | SimJP/SimJP.AUnitDinosaur.txt |

## Group 227: 1 functions - sched

`sched | prologue | mov dword [R],R  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitHelicopter::UpdateWeatherFeatures` | 41 | 2 | 1 | open | SimJP/SimJP.AUnitHelicopter.txt |

## Group 228: 1 functions - calls

`calls | only the original: TVector4::Set`  
the original calls TVector4::Set, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVector4::ctor` | 42 | 16 | 1 | open | TKernelInterface/TKernelInterface.TAABox.txt |

## Group 229: 1 functions - source

`source | prologue | movsx R,byte [R+N]  <>  movzx R,byte [R+N] | ours shorter`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeManager::QuickRotateQuatAroundPOSZPackedAngle` | 42 | 3 | 1 | open | SimJP/SimJP.ATreeManagerCache.txt |

## Group 230: 1 functions - sched

`sched | prologue | mov dword [R],addr  <>  mov dword [addr],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARootStateController::ctor` | 42 | 2 | 1 | limited | SimJP/SimJP.ARootStateControllerConstructor.txt |

## Group 231: 1 functions - source

`source | prologue | cmp R,N  <>  mov R,N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATurretControlState::ProcessCommand` | 43 | 11 | 2 | limited | SimJP/SimJP.AStateClasses.txt |

## Group 232: 1 functions - fp

`fp | body | fld dword [R+N]  <>  fcom dword [R+N] | same size`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGeomRayIntersectResult::Set` | 44 | 3 | 4 | limited | SimJP/SimJP.AGeomRayIntersectResult.txt |

## Group 233: 1 functions - source

`source | prologue | cmp R,N  <>  jmp label | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATurretComponent::Imp_UpdateControl` | 45 | 5 | 2 | open | SimJP/SimJP.ATurretComponent.txt |

## Group 234: 1 functions - source

`source | prologue | call N  <>  call addr | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATerraformPreset::OnRemoval` | 46 | 4 | 1 | open | SimJP/SimJP.ATerraformPreset.txt |

## Group 235: 1 functions - sched

`sched | prologue | mov dword [R+N],R  <>  mov dword [R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBehaviour::SetCurrentState` | 46 | 2 | 2 | limited | SimJP/SimJP.AUnitBehaviourState.txt |

## Group 236: 1 functions - source

`source | body | add R,N  <>  fstp dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBuilding::GetHealthRatio` | 47 | 2 -Op? | 5 | limited | SimJP/SimJP.AUnitBuilding.txt |

## Group 237: 1 functions - fp

`fp | body | fmul dword [addr]  <>  fdiv dword [addr] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoInfo::GetCommonRatingFromWorth` | 48 | 5 -Op? | 5 | limited | SimJP/SimJP.ADinoInfo.txt |

## Group 238: 1 functions - sched

`sched | prologue | mov R,dword [R*N+addr]  <>  mov dword [R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAnimationState::Create` | 48 | 1 | 1 | limited | SimJP/SimJP.AAnimationStateCalls.txt |

## Group 239: 1 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  mov eax,dword [ADDR] | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARangerControllerList::IsBadWeather` | 50 | 8 | 2 | limited | SimJP/SimJP.ARangerControllerList.txt |

## Group 240: 1 functions - source

`source | prologue | test R,N  <>  xor R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWeatherHudElement::SetHudVisibility` | 50 | 5 | 2 | limited | SimJP/SimJP.AWeatherHudElementMisc.txt |

## Group 241: 1 functions - sched

`sched | prologue | mov R,dword [addr]  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoInfo::AddCRP` | 50 | 2 | 1 | open | SimJP/SimJP.ADinoInfoSets.txt |

## Group 242: 1 functions - branch

`branch | prologue | jle label  <>  jg label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `APhotoAlbumDialog::OnUpdate` | 51 | 2 | 1 | open | SimJP/SimJP.APhotoAlbumDialog.txt |

## Group 243: 1 functions - shrink-wrap

`shrink-wrap | prologue | push esi  <>  fld dword [esp+N] | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::TruncToInt` | 52 | 53 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |

## Group 244: 1 functions - source

`source | prologue | jne label  <>  fld dword [addr] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACommonBuildingComponent::GetPathExitDelay` | 52 | 4 | 2 | open | SimJP/SimJP.ACommonBuildingComponent.txt |

## Group 245: 1 functions - source

`source | prologue | fld dword [addr]  <>  sub R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkInfo::CanHaveVisitorFatalityMailTime` | 52 | 7 -Op? | 1 | open | SimJP/SimJP.AParkInfo.txt |

## Group 246: 1 functions - regalloc

`regalloc | body | mov ecx,dword [esp]  <>  mov eax,dword [esp] | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParamNamedTypeArray::FindTypeInArray` | 53 | 0 | 1 | open | SimJP/SimJP.AParamNamedTypeArray.txt |

## Group 247: 1 functions - sched

`sched | body | inc R  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ResourceName::Compare` | 54 | 1 | 3 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 248: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  mov R,dword [R] | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADriveGroup::Result` | 54 | 2 | 2 | limited | SimJP/SimJP.ADriveGroupDrives.txt |

## Group 249: 1 functions - source

`source | prologue | lea R,[R+N]  <>  sub R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASteerKinematics2D::IsFacingAtDesiredFacing` | 54 | 4 -Op? | 1 | open | SimJP/SimJP.ASteerKinematics2DSave.txt |

## Group 250: 1 functions - shrink-wrap

`shrink-wrap | prologue | push esi  <>  mov ebp,esp | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRandom::GetInt` | 55 | 14 | 2 | limited | TKernelInterface/TKernelInterface.TRandom.txt |

## Group 251: 1 functions - source

`source | prologue | movzx R,R  <>  add R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniSafariState::UpdateShootStateContextButtons` | 55 | 10 | 2 | limited | SimJP/SimJP.AMiniSafariStateClear.txt |

## Group 252: 1 functions - source

`source | prologue | lea R,[R-N]  <>  test R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFossilHuntRegionMap::SetRegionList` | 56 | 11 | 2 | open | SimJP/SimJP.AFossilHuntRegionMapMisc.txt |

## Group 253: 1 functions - source

`source | prologue | mov dword [R+N],R  <>  test R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVibrationManager::OnControllerChange` | 57 | 2 | 1 | open | SimJP/SimJP.AVibrationManagerOptions.txt |

## Group 254: 1 functions - source

`source | body | lea R,[R+N]  <>  mov R,dword [R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIStyleRootComponent::FindState` | 60 | 6 | 3 | limited | TGuiInterface/TGuiInterface.TGUIStyleRootComponent.txt |

## Group 255: 1 functions - source

`source | prologue | movsx R,byte [R+N]  <>  lea R,[R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeDistribution::ToInt` | 60 | 2 | 1 | open | SimJP/SimJP.ATreeDistribution.txt |

## Group 256: 1 functions - source

`source | body | mov dword [R],addr  <>  mov R,dword [R+N] | same size`  
alike here, but 5 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGrassMaterialHAL::ctor` | 61 | 5 | 3 | limited | TTerrainShaderD3D/TTerrainShaderD3D.TGrassShader.txt |

## Group 257: 1 functions - calls

`calls | only the original: AUnitManager::SetAllUnitTimeStamps`  
the original calls AUnitManager::SetAllUnitTimeStamps, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitHash::UpdateTimeStamp` | 61 | 13 | 1 | open | SimJP/SimJP.AUnitHash.txt |

## Group 258: 1 functions - source

`source | body | test R,N  <>  jmp label | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitDinosaur::IsComatose` | 61 | 3 | 1 | open | SimJP/SimJP.AUnitDinosaurRampage.txt |

## Group 259: 1 functions - source

`source | prologue | mov R,dword [addr]  <>  fadd st(N) | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWeatherManager::GetWindMagAtPos` | 61 | 9 | 1 | open | SimJP/SimJP.AWeatherManagerTypes.txt |

## Group 260: 1 functions - fp

`fp | body | fxch st(N)  <>  fld dword [addr] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TAtmosphere::SetAtmHGg` | 62 | 3 | 1 | limited | TRenderInterface/TRenderInterface.TEnvironment.txt |

## Group 261: 1 functions - source

`source | prologue | mov R,dword [R+N]  <>  test R,R | ours shorter`  
alike here, but 5 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoLureComponent::ModifyEmitState` | 62 | 5 | 2 | limited | SimJP/SimJP.ADinoLureComponent.txt |

## Group 262: 1 functions - regalloc

`regalloc | body | movzx eax,al  <>  movzx edx,al | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniGameState::ClipArrowTargetPos` | 62 | 0 | 1 | open | SimJP/SimJP.AMiniGameState.txt |

## Group 263: 1 functions - source

`source | epilogue | jmp label  <>  add R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoBehaviourLOD::UpdateFlee` | 62 | 4 | 1 | open | SimJP/SimJP.ADinoBehaviourLODVars.txt |

## Group 264: 1 functions - source

`source | body | mov R,dword [addr]  <>  fchs | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitHelicopter::ShowPlayerCost` | 63 | 2 -Op? | 2 | open | SimJP/SimJP.AUnitHelicopterCalls.txt |

## Group 265: 1 functions - source

`source | prologue | mov R,dword [R+N]  <>  fld dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACamera::MoveUp` | 63 | 5 | 1 | open | SimJP/SimJP.ACameraMovement.txt |

## Group 266: 1 functions - calls

`calls | only the original: TTerrainSection::ResetCounter`  
the original calls TTerrainSection::ResetCounter, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainSection::TickLODCounter` | 65 | 9 | 1 | open | TTerrainInterface/TTerrainInterface.TTerrainSection.txt |

## Group 267: 1 functions - calls

`calls | only the original: FUN_00473480, THPTimer::dtor, tfree | only ours: TCString::vector-deleting-dtor (no known address), THPTimer::vector-deleting-dtor (no known address)`  
the original calls FUN_00473480, THPTimer::dtor, tfree, ours does not; ours calls TCString::vector-deleting-dtor (no known address), THPTimer::vector-deleting-dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ALoadTimeProfiler::dtor` | 65 | 9 | 1 | open | SimJP/SimJP.ALoadTimeProfilerDump.txt |

## Group 268: 1 functions - branch

`branch | prologue | jg label  <>  jle label | ours longer`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ALODRoadSteer::IsDecisionPoint` | 65 | 7 | 2 | limited | SimJP/SimJP.ALODRoadSteerFollow.txt |

## Group 269: 1 functions - calls

`calls | only the original: FUN_005aa690, FUN_005aa6d0 | only ours: TLocalisedString::Delete`  
the original calls FUN_005aa690, FUN_005aa6d0, ours does not; ours calls TLocalisedString::Delete, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AHeadOfficePerformanceData::GetCurrentMessage` | 66 | 30 | 2 | limited | SimJP/SimJP.AHeadOfficePerformanceData.txt |

## Group 270: 1 functions - calls

`calls | only the original: FUN_10001980 | only ours: TShader::dtor`  
the original calls FUN_10001980, ours does not; ours calls TShader::dtor, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainShaderHAL::dtor` | 68 | 1 | 1 | open | TTerrainShaderD3D/TTerrainShaderD3D.TTerrainShaderHALDevice.txt |

## Group 271: 1 functions - fp

`fp | body | fmul dword [R+N]  <>  fld dword [addr] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADriveManager::ctor` | 68 | 2 | 2 | limited | SimJP/SimJP.ADriveManagerSystem.txt |

## Group 272: 1 functions - calls

`calls | only the original: FUN_00479510 | only ours: TGenericDList::RemoveAll`  
the original calls FUN_00479510, ours does not; ours calls TGenericDList::RemoveAll, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARenderer::dtor` | 69 | 9 | 1 | open | SimJP/SimJP.ARendererRenderObjects.txt |

## Group 273: 1 functions - fp

`fp | body | fdiv dword [R+N]  <>  fld dword [R+N] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitDinosaur::SetSize` | 70 | 4 | 1 | open | SimJP/SimJP.AUnitDinosaurSpecies.txt |

## Group 274: 1 functions - source

`source | epilogue | pop R  <>  mov R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitSelection::GetUnitGlobal` | 70 | 1 | 2 | limited | SimJP/SimJP.AUnitSelectionSelect.txt |

## Group 275: 1 functions - source

`source | prologue | xor R,R  <>  mov R,dword [addr] | ours shorter`  
alike here, but 5 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWeatherManager::GetMonth` | 70 | 5 -Op? | 1 | open | SimJP/SimJP.AWeatherManagerTypes.txt |

## Group 276: 1 functions - source

`source | body | mov R,dword [R+N]  <>  jmp label | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TimeScaleTransition::GetFrameData` | 71 | 8 | 1 | open | SimJP/SimJP.ACameraMoveChild.txt |

## Group 277: 1 functions - source

`source | body | mov R,dword [R]  <>  mov dword [R+N],R | ours shorter`  
alike here, but 4 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TProfilerStarter::ctor` | 72 | 4 | 3 | limited | TKernelInterface/TKernelInterface.TProfiler.txt |

## Group 278: 1 functions - source

`source | prologue | fild dword [addr]  <>  sub R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisitorInterface::GetCrowdNoiseScore` | 72 | 8 -Op? | 1 | open | SimJP/SimJP.AVisitorInterfaceNeeds.txt |

## Group 279: 1 functions - regalloc

`regalloc | prologue | mov edx,dword [ecx+N]  <>  mov eax,dword [ecx+N] | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActualStaffController::JumpToStaff` | 73 | 0 | 1 | open | SimJP/SimJP.AActualStaffController.txt |

## Group 280: 1 functions - sched

`sched | body | mov byte [R+N],N  <>  mov R,N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATacMapCamera::HasFinished` | 74 | 1 | 1 | open | SimJP/SimJP.ATacMapCamera.txt |

## Group 281: 1 functions - branch

`branch | epilogue | je label  <>  jne label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBuilding::FillAccessorCollection` | 74 | 1 | 2 | limited | SimJP/SimJP.AUnitBuildingParts.txt |

## Group 282: 1 functions - branch

`branch | body | jl label  <>  jge label | ours shorter`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASoundManager::SetVolume` | 74 | 2 | 1 | open | SimJP/SimJP.ASoundManager.txt |

## Group 283: 1 functions - source

`source | body | test R,R  <>  mov R,R | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARootStateController::GetState` | 75 | 6 | 1 | open | SimJP/SimJP.ARootStateController.txt |

## Group 284: 1 functions - source

`source | body | cmp R,dword [R+R*N]  <>  cmp R,dword [R] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUITRTextureFactory::InsertColour` | 76 | 3 | 1 | open | PGUIRenderer/PGUIRenderer.PGUITRTextureFactory.txt |

## Group 285: 1 functions - regalloc

`regalloc | body | mov ebp,dword [ecx]  <>  mov esi,dword [ecx] | ours shorter`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGenericPool::ResetBlock` | 76 | 0 | 3 | limited | TKernelInterface/TKernelInterface.TPool.txt |

## Group 286: 1 functions - regalloc

`regalloc | prologue | push ebx  <>  push edi | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVector2::Normalise` | 76 | 0 | 1 | limited | TKernelInterface/TKernelInterface.TVector2.txt |

## Group 287: 1 functions - source

`source | prologue | mov R,dword [R+N]  <>  xor R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisibleUnit::Imp_UpdateControl` | 77 | 6 | 2 | open | SimJP/SimJP.AVisibleUnitComponents.txt |

## Group 288: 1 functions - source

`source | body | je label  <>  mov dword [R],N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADirectivesList::DeleteDirective` | 78 | 6 | 2 | open | SimJP/SimJP.ADirectivesList.txt |

## Group 289: 1 functions - source

`source | body | xor R,R  <>  pop R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWeatherManager::DeinitTornado` | 78 | 2 | 2 | open | SimJP/SimJP.AWeatherManager.txt |

## Group 290: 1 functions - branch

`branch | body | jae label  <>  jb label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSphere::ComparePlane` | 80 | 8 | 3 | limited | TKernelInterface/TKernelInterface.TSphere.txt |

## Group 291: 1 functions - shrink-wrap

`shrink-wrap | prologue | mov ecx,dword [esp+N]  <>  push ebx | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADNAModificationDialog::IsValidDinoType` | 80 | 9 | 2 | limited | SimJP/SimJP.ADialogClasses.txt |

## Group 292: 1 functions - sched

`sched | body | mov dword [R+N],R  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkEventLocation::ctor` | 80 | 2 | 1 | open | SimJP/SimJP.AParkEventLocation.txt |

## Group 293: 1 functions - fp

`fp | body | fmul st(N)  <>  fdiv st(N) | same size`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadAddonType::GetChanceForStyle` | 80 | 3 | 1 | open | SimJP/SimJP.ARoadAddonTypeMisc.txt |

## Group 294: 1 functions - source

`source | epilogue | xor R,R  <>  jmp label | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadPoint::GetOtherSegment` | 80 | 4 | 2 | open | SimJP/SimJP.ARoadPointSegments.txt |

## Group 295: 1 functions - fp

`fp | body | fmul dword [R+N]  <>  fchs | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoBehaviourLOD::UpdateDefecate` | 80 | 1 | 1 | open | SimJP/SimJP.ADinoBehaviourLODVars.txt |

## Group 296: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  lea R,[R] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMissionController::IsFossilGroundUnlocked` | 80 | 2 | 2 | limited | SimJP/SimJP.AMissionControllerMissions.txt |

## Group 297: 1 functions - source

`source | body | mov dword [R+N],R  <>  fld dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisViewingComponent::ModifyDuration` | 81 | 12 -Op? | 1 | open | SimJP/SimJP.AVisViewingComponentValues.txt |

## Group 298: 1 functions - branch

`branch | body | jle label  <>  jl label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFossilHuntDigSite::EndAssignContent` | 81 | 1 | 2 | open | SimJP/SimJP.AFossilHuntDigSite.txt |

## Group 299: 1 functions - branch

`branch | body | ja label  <>  jbe label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `THeightFieldElement::SetHeight` | 82 | 6 | 1 | open | TTerrainInterface/TTerrainInterface.THeightField.txt |

## Group 300: 1 functions - source

`source | body | add R,R  <>  lea R,[R+R] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGenericPool::AllocBlock` | 82 | 1 | 2 | limited | TKernelInterface/TKernelInterface.TPoolCalls.txt |

## Group 301: 1 functions - sched

`sched | body | xor R,R  <>  mov R,N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABuildingParticles::ctor` | 82 | 4 | 1 | open | SimJP/SimJP.ABuildingParticles.txt |

## Group 302: 1 functions - calls

`calls | only the original: ARoadIntersection::dtor`  
the original calls ARoadIntersection::dtor, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadPoint::RemoveIntersectionIfNotNeeded` | 82 | 25 | 2 | limited | SimJP/SimJP.ARoadPointAddons.txt |

## Group 303: 1 functions - sched

`sched | prologue | mov R,dword [addr]  <>  movzx R,byte [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisitorInterface::IncreaseWanderRandomCount` | 82 | 6 | 2 | limited | SimJP/SimJP.AVisitorInterface.txt |

## Group 304: 1 functions - branch

`branch | epilogue | je label  <>  jne label | ours longer`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASafariPoint::SetDecalVisible` | 83 | 3 | 2 | open | SimJP/SimJP.ASafariPointLinks.txt |

## Group 305: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  fild qword [R] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `THPTimer::Update` | 84 | 2 | 4 | limited | TKernelInterface/TKernelInterface.THPTimer.txt |

## Group 306: 1 functions - source

`source | body | mov R,word [R]  <>  movzx R,word [R] | same size`  
alike here, but 1 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ISO9660Directory::ReadInFromPathTable` | 84 | 1 | 2 | limited | TKernelInterface/TKernelInterface.TISODirectory.txt |

## Group 307: 1 functions - source

`source | body | mov R,R  <>  jmp label | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARootStateController::FindExistingState` | 84 | 1 | 2 | open | SimJP/SimJP.ARootStateController.txt |

## Group 308: 1 functions - source

`source | body | mov dword [R+N],R  <>  mov dword [R],R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActualStaffControllerList::UpdateAllServiceTargetPriorityModifiers` | 86 | 9 | 2 | open | SimJP/SimJP.AActualStaffControllerList.txt |

## Group 309: 1 functions - sched

`sched | body | neg R  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoSummaryDialog::OnRowChange` | 86 | 1 | 2 | limited | SimJP/SimJP.ADinoSummaryDialogRows.txt |

## Group 310: 1 functions - source

`source | body | movzx R,byte [R+N]  <>  mov R,byte [R+N] | ours shorter`  
alike here, but 12 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFoodDispComp::CanDispenseNow` | 87 | 12 | 2 | limited | SimJP/SimJP.AFoodDispCompRelease.txt |

## Group 311: 1 functions - calls

`calls | only the original: tfree | only ours: TKeyFrame::vector-deleting-dtor (no known address)`  
the original calls tfree, ours does not; ours calls TKeyFrame::vector-deleting-dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TKeySequence::dtor` | 89 | 2 | 6 | limited | TRenderInterface/TRenderInterface.TDBase.txt |

## Group 312: 1 functions - calls

`calls | only the original: tfree | only ours: TBone::vector-deleting-dtor (no known address)`  
the original calls tfree, ours does not; ours calls TBone::vector-deleting-dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkeleton::dtor` | 89 | 2 | 6 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 313: 1 functions - branch

`branch | body | jl label  <>  jge label | ours longer`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AInteriorPath::IsPathNumUsersFull` | 90 | 10 | 2 | limited | SimJP/SimJP.AInteriorPath.txt |

## Group 314: 1 functions - sched

`sched | body | movzx R,byte [R+R+N]  <>  lea R,[R] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitDinosaur::GetSpeciesEra` | 91 | 1 | 1 | open | SimJP/SimJP.AUnitDinosaurSpecies.txt |

## Group 315: 1 functions - sched

`sched | body | shr R,N  <>  movzx R,word [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadNetwork::SerialiseRoadPointPtr` | 91 | 2 | 2 | limited | SimJP/SimJP.ARoadNetworkPoints.txt |

## Group 316: 1 functions - source

`source | body | cmp R,dword [R+N]  <>  mov R,dword [R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASteerManager::IsPassable` | 92 | 14 | 3 | limited | SimJP/SimJP.ASteerManagerPaths.txt |

## Group 317: 1 functions - source

`source | body | lea R,[R+N]  <>  lea R,[R+R] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadIntersection::AddBuilding` | 92 | 8 | 2 | limited | SimJP/SimJP.ARoadIntersectionBuildings.txt |

## Group 318: 1 functions - source

`source | body | mov R,dword [R]  <>  mov R,dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABuildingSteer::ctor` | 93 | 2 | 1 | open | SimJP/SimJP.ABuildingSteerConstructor.txt |

## Group 319: 1 functions - sched

`sched | body | mov R,dword [addr]  <>  lea R,[R+N] | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGUIRenderModel::SetModelAngle` | 93 | 2 | 1 | open | SimJP/SimJP.AGUIRenderModelScene.txt |

## Group 320: 1 functions - source

`source | body | cmp R,R  <>  xor R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitManager::FindUnitOfType` | 95 | 10 | 1 | open | SimJP/SimJP.AUnitManagerUnits.txt |

## Group 321: 1 functions - source

`source | body | movzx R,byte [R+N]  <>  movzx R,byte [R+N] | ours shorter`  
alike here, but 9 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AEnclosureAnalyser::GetTotalWorthDinosaursDetected` | 95 | 9 | 1 | open | SimJP/SimJP.AEnclosureAnalyserPerception.txt |

## Group 322: 1 functions - sched

`sched | body | mov R,byte [R+N]  <>  xor R,R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPSingleTendril::GetNext` | 96 | 3 | 1 | limited | SimJPTerrain/SimJPTerrain.ASimJPTendrilsGeneration.txt |

## Group 323: 1 functions - source

`source | body | mov R,byte [R+N]  <>  mov R,dword [R] | ours longer`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisibleUnit::GetSceneGraphNode` | 96 | 2 | 3 | limited | SimJP/SimJP.AVisibleUnitComponents.txt |

## Group 324: 1 functions - source

`source | body | add R,-N  <>  mov byte [R+N],R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisitorInterface::ApplyAestheticBoost` | 96 | 9 -Op? | 1 | open | SimJP/SimJP.AVisitorInterfaceNeeds.txt |

## Group 325: 1 functions - regalloc

`regalloc | prologue | push esi  <>  push ebp | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIScreen::ReleasePointer` | 97 | 0 | 1 | open | TGuiInterface/TGuiInterface.TGUIScreen.txt |

## Group 326: 1 functions - shrink-wrap

`shrink-wrap | prologue | mov eax,ecx  <>  push ebx | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AStructureSummaryDialog::SelectStructure` | 99 | 7 | 2 | limited | SimJP/SimJP.AStructureSummaryDialogRows.txt |

## Group 327: 1 functions - sched

`sched | body | fxch st(N)  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::RotateVector` | 101 | 1 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 328: 1 functions - sched

`sched | prologue | mov R,dword [R+N]  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeManager::CreateDensityBuffer` | 101 | 1 | 2 | limited | SimJP/SimJP.ATreeManagerCreate.txt |

## Group 329: 1 functions - calls

`calls | only the original: FUN_00479520`  
the original calls FUN_00479520, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARenderer::ctor` | 102 | 2 | 1 | open | SimJP/SimJP.ARendererRenderObjects.txt |

## Group 330: 1 functions - calls

`calls | only the original: FUN_005175c0, FUN_00517600, FUN_00517870 | only ours: ?Find@?$TSortedArray@V?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@Toshi@@@2@ABV?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@2@@Z (no known address), TPCString::dtor (no known address)`  
the original calls FUN_005175c0, FUN_00517600, FUN_00517870, ours does not; ours calls ?Find@?$TSortedArray@V?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@Toshi@@@2@ABV?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@2@@Z (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AInputMap::FindDoodad` | 102 | 12 | 1 | limited | SimJP/SimJP.AInputMapLookup.txt |

## Group 331: 1 functions - fp

`fp | body | fld dword [R+N]  <>  fld dword [R] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AInteriorPath::GetPathEndPosition` | 102 | 5 -Op? | 1 | open | SimJP/SimJP.AInteriorPathChoose.txt |

## Group 332: 1 functions - source

`source | prologue | cmp R,N  <>  cmp R,N | ours shorter`  
alike here, but 7 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniSafariState::OnAbandonMessage` | 103 | 7 | 2 | limited | SimJP/SimJP.AMiniSafariState.txt |

## Group 333: 1 functions - source

`source | body | mov dword [R],N  <>  mov dword [R+N],N | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::GetNumPassedParamTarget` | 104 | 4 | 3 | open | SimJP/SimJP.AActiveUnitScript.txt |

## Group 334: 1 functions - source

`source | body | fld dword [addr]  <>  mov R,dword [R+N] | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWeatherManager::UpdateLightRain` | 104 | 3 -Op? | 1 | open | SimJP/SimJP.AWeatherManagerTypes.txt |

## Group 335: 1 functions - source

`source | prologue | mov R,dword [addr]  <>  sub R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisitorInterface::GetShortTimeInParkModifier` | 104 | 27 -Op? | 1 | open | SimJP/SimJP.AVisitorInterfaceNeeds.txt |

## Group 336: 1 functions - source

`source | body | mov byte [R],N  <>  mov byte [R+N],N | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::IsTargetTerritoryScriptRunning` | 105 | 4 | 5 | limited | SimJP/SimJP.AActiveUnitCalls.txt |

## Group 337: 1 functions - fp

`fp | body | fld dword [R+N]  <>  fstp dword [R+N] | ours longer`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TQuaternion::RotateAroundAxis` | 106 | 5 | 2 | limited | TKernelInterface/TKernelInterface.TQuaternion.txt |

## Group 338: 1 functions - source

`source | body | test R,R  <>  xor R,R | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadSegment::GetOtherIntersection` | 106 | 5 | 1 | open | SimJP/SimJP.ARoadSegment.txt |

## Group 339: 1 functions - sched

`sched | body | mov R,N  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AEnclosureAnalyser::GetClassSpeciesCount` | 106 | 2 | 2 | limited | SimJP/SimJP.AEnclosureAnalyserPerception.txt |

## Group 340: 1 functions - regalloc

`regalloc | prologue | push esi  <>  push ebx | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::EnableScratchPad` | 107 | 0 | 3 | limited | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |

## Group 341: 1 functions - source

`source | body | test R,R  <>  mov R,dword [R] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::DeleteResourceAtomic` | 107 | 2 | 1 | limited | TRenderInterface/TRenderInterface.TRenderInterfaceCalls.txt |

## Group 342: 1 functions - calls

`calls | only the original: AConstants::m_aFloatConstants | only ours: AConstants::m_aFloatConstants`  
the original calls AConstants::m_aFloatConstants, ours does not; ours calls AConstants::m_aFloatConstants, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitVisitorDialog::OnUpdate` | 107 | 4 | 1 | open | Units/Units.AUnitVisitorDialog.txt |

## Group 343: 1 functions - shrink-wrap

`shrink-wrap | prologue | mov edx,dword [ecx+N]  <>  push ebp | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActualStaffController::CanJumpToStaff` | 107 | 9 | 1 | open | SimJP/SimJP.AActualStaffController.txt |

## Group 344: 1 functions - sched

`sched | body | mov dword [R],R  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGameMenuState::OnDeactivate` | 107 | 1 | 2 | limited | SimJP/SimJP.AGameMenuStateActivation.txt |

## Group 345: 1 functions - source

`source | body | xor R,R  <>  mov R,byte [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGUISystem::AddHudElement` | 108 | 2 | 2 | limited | SimJP/SimJP.AGUISystemHud.txt |

## Group 346: 1 functions - source

`source | body | fld dword [addr]  <>  mov dword [R+N],R | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGameController::SetAlphaUnitAmbient` | 109 | 4 | 1 | open | SimJP/SimJP.AGameController.txt |

## Group 347: 1 functions - sched

`sched | body | inc R  <>  jmp label | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisViewingComponent::AddUserToList` | 109 | 2 | 1 | open | SimJP/SimJP.AVisViewingComponentVisitors.txt |

## Group 348: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  mov R,R | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMissionController::FindMissionForName` | 109 | 2 | 2 | open | SimJP/SimJP.AMissionControllerMissions.txt |

## Group 349: 1 functions - source

`source | body | jmp label  <>  mov R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBalloon::CmdCrashBalloon` | 110 | 1 | 1 | open | Units/Units.AUnitStaffUnits.txt |

## Group 350: 1 functions - sched

`sched | body | push R  <>  add R,N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AScriptMoveState::SetHUDMessage` | 110 | 1 | 2 | limited | SimJP/SimJP.AScriptMoveStateMessage.txt |

## Group 351: 1 functions - source

`source | prologue | mov R,dword [addr]  <>  mov R,dword [R+N] | ours shorter`  
alike here, but 6 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AShellParticles::Render` | 111 | 6 | 1 | open | SimJP/SimJP.AShellParticles.txt |

## Group 352: 1 functions - source

`source | prologue | mov dword [R],addr  <>  lea R,[R+N] | ours longer`  
alike here, but 6 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitFactory::dtor` | 112 | 6 | 3 | limited | SimJP/SimJP.AManagerDestructors.txt |

## Group 353: 1 functions - sched

`sched | body | add R,N  <>  call dword [addr] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisBalloonComponent::GetUnitName` | 112 | 1 | 2 | open | SimJP/SimJP.AVisBalloonComponentValues.txt |

## Group 354: 1 functions - sched

`sched | body | lea R,[R]  <>  mov R,dword [R] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `APopupHudElement::SetDefaultPopupLabel` | 112 | 2 | 1 | open | SimJP/SimJP.APopupHudElementStrings.txt |

## Group 355: 1 functions - source

`source | body | mov R,dword [R]  <>  mov dword [R],R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AResearchUpgradeUnitEffect::SendUnitMessages` | 113 | 2 | 2 | open | SimJP/SimJP.AResearchUpgradeUnitEffect.txt |

## Group 356: 1 functions - calls

`calls | only the original: AMissionFSMState::Update`  
the original calls AMissionFSMState::Update, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMissionFSMState::Update` | 115 | 11 | 2 | limited | SimJP/SimJP.AMissionFSM.txt |

## Group 357: 1 functions - calls

`calls | only the original: FUN_1000e6f0 | only ours: tmalloc`  
the original calls FUN_1000e6f0, ours does not; ours calls tmalloc, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIFont::AddGlyph` | 116 | 55 | 1 | open | TGuiInterface/TGuiInterface.TGUIFontGlyphs.txt |

## Group 358: 1 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  mov ebp,dword [esp+N] | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADNAInventoryDialog::OnSellItemConfirm` | 116 | 7 | 2 | limited | SimJP/SimJP.ADNAInventoryDialogLists.txt |

## Group 359: 1 functions - source

`source | body | mov dword [R],addr  <>  xor R,R | ours shorter`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGUIRenderObject::ctor` | 116 | 3 | 1 | open | SimJP/SimJP.AGUIRenderObjectCopy.txt |

## Group 360: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  movsx R,word [R+N] | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TAnimation::ChangeToManaged` | 118 | 1 | 3 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 361: 1 functions - calls

`calls | only the original: FUN_10017b00, TPooledCString::Delete | only ours: TPCString::dtor, ?Find@?$TSortedArray@V?$TMap_TPair@VTPCString@Toshi@@PAVTLocaleInfo@2@UComparator@12@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@VTPCString@Toshi@@PAVTLocaleInfo@2@UComparator@12@@Toshi@@@2@ABV?$TMap_TPair@VTPCString@Toshi@@PAVTLocaleInfo@2@UComparator@12@@2@@Z (no known address)`  
the original calls FUN_10017b00, TPooledCString::Delete, ours does not; ours calls TPCString::dtor, ?Find@?$TSortedArray@V?$TMap_TPair@VTPCString@Toshi@@PAVTLocaleInfo@2@UComparator@12@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@VTPCString@Toshi@@PAVTLocaleInfo@2@UComparator@12@@Toshi@@@2@ABV?$TMap_TPair@VTPCString@Toshi@@PAVTLocaleInfo@2@UComparator@12@@2@@Z (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TLocale::ChangeLocale` | 118 | 11 | 2 | limited | TKernelInterface/TKernelInterface.TLString.txt |

## Group 362: 1 functions - regalloc

`regalloc | prologue | mov edx,dword [esp+N]  <>  mov eax,dword [esp+N] | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::DestroyDyingResources` | 119 | 0 | 1 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 363: 1 functions - source

`source | body | lea R,[R+R+N]  <>  lea R,[R+R] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUIDMap::Retrieve` | 119 | 4 | 2 | limited | SimJP/SimJP.AUIDMapBuckets.txt |

## Group 364: 1 functions - source

`source | body | mov byte [R+N],N  <>  mov R,N | ours shorter`  
alike here, but 5 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderD3DInterface::IsCapableColourCorrection` | 122 | 5 | 1 | open | TRenderD3DInterface/TRenderD3DInterface.TRenderD3DInterfaceScene.txt |

## Group 365: 1 functions - source

`source | body | fld dword [addr]  <>  fld qword [R+N] | ours shorter`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TAABox::ComparePlane` | 123 | 3 | 2 | limited | TKernelInterface/TKernelInterface.TAABox.txt |

## Group 366: 1 functions - calls

`calls | only the original: ABalloonSteer::Command_FlyTo | only ours: AHelicopterSteer::Command_FlyTo`  
the original calls ABalloonSteer::Command_FlyTo, ours does not; ours calls AHelicopterSteer::Command_FlyTo, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisBalloonComponent::ReturnToDepot` | 123 | 2 | 2 | open | SimJP/SimJP.AVisBalloonComponentRide.txt |

## Group 367: 1 functions - calls

`calls | only ours: PGUISliderBar::GetMaximumValue`  
ours calls PGUISliderBar::GetMaximumValue, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ALoadSaveState::FinishProgress` | 124 | 5 | 1 | open | SimJP/SimJP.ALoadSaveStateScreen.txt |

## Group 368: 1 functions - source

`source | body | mov R,N  <>  test R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniRgrAttackState::SetWeapon` | 124 | 4 | 2 | limited | SimJP/SimJP.AMiniRgrAttackStateModeState.txt |

## Group 369: 1 functions - source

`source | body | lea R,[R+N]  <>  mov R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIDisplayContext::PushClip` | 125 | 8 | 3 | limited | TGuiInterface/TGuiInterface.TGUIDisplayContext.txt |

## Group 370: 1 functions - sched

`sched | body | lea R,[R+N]  <>  xor R,R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AEnvironmentManager::ctor` | 125 | 6 | 1 | open | SimJP/SimJP.AEnvironmentManager.txt |

## Group 371: 1 functions - regalloc

`regalloc | prologue | mov edi,ecx  <>  mov esi,ecx | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadPoint::GetHighestBuildingTemptations` | 125 | 0 | 1 | open | SimJP/SimJP.ARoadPointSegments.txt |

## Group 372: 1 functions - source

`source | body | mov R,dword [R+N]  <>  lea R,[R-N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIComponentInfo::AddElementName` | 126 | 3 | 7 | limited | TGuiInterface/TGuiInterface.TGUIComponentInfo.txt |

## Group 373: 1 functions - source

`source | body | mov R,dword [addr]  <>  mov R,dword [R+N] | ours longer`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AResearchVaccineFoundEffect::OnReceive` | 126 | 2 | 2 | limited | SimJP/SimJP.AResearchVaccineFoundEffectStrings.txt |

## Group 374: 1 functions - regalloc

`regalloc | prologue | mov ebx,dword [esp+N]  <>  mov eax,dword [esp+N] | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::DestroyResourceTypeRecurse` | 127 | 0 | 1 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 375: 1 functions - source

`source | prologue | xor R,R  <>  mov R,dword [R+N] | ours shorter`  
alike here, but 7 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniGameState::ShotTarget` | 127 | 7 | 1 | open | SimJP/SimJP.AMiniGameStateTargetList.txt |

## Group 376: 1 functions - source

`source | body | mov R,R  <>  movsx R,word [R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadPoint::GetSegmentDir` | 127 | 1 | 2 | limited | SimJP/SimJP.ARoadPointSegments.txt |

## Group 377: 1 functions - sched

`sched | prologue | mov R,R  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACheatActivator::ProcessCheatCodeInput` | 128 | 3 | 2 | open | SimJP/SimJP.ACheatActivatorCodes.txt |

## Group 378: 1 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  movzx eax,word [ecx+N] | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeDistribution::GetNextType2PointInRegion` | 128 | 8 | 2 | limited | SimJP/SimJP.ATreeDistributionSquares.txt |

## Group 379: 1 functions - source

`source | prologue | mov R,N  <>  sub R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AHelicopterSteer::DoState_PreTakeoff` | 130 | 15 -Op? | 1 | open | SimJP/SimJP.AHelicopterSteerUpdate.txt |

## Group 380: 1 functions - sched

`sched | body | push -N  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TextureSet::Add` | 131 | 4 | 1 | open | PGUIRenderer/PGUIRenderer.PGUITRTextureFactory.txt |

## Group 381: 1 functions - source

`source | body | lea R,[R+N]  <>  mov dword [R],R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainMeshHAL::ctor` | 131 | 9 | 2 | limited | TTerrainShaderD3D/TTerrainShaderD3D.TGrassShader.txt |

## Group 382: 1 functions - regalloc

`regalloc | body | mov ecx,ebp  <>  mov eax,ebp | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUITableBox::EnsureVisibleImpl` | 132 | 0 | 2 | limited | PGUICore/PGUICore.PGUITableBoxCalls.txt |

## Group 383: 1 functions - source

`source | body | mov dword [R+N],R  <>  mov R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoInfo::ctor` | 132 | 3 | 2 | limited | SimJP/SimJP.ADinoInfo.txt |

## Group 384: 1 functions - sched

`sched | body | lea R,[R+N]  <>  mov R,dword [addr] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AArtifactPlacementState::Render` | 133 | 2 | 1 | open | SimJP/SimJP.AArtifactPlacementStatePlacement.txt |

## Group 385: 1 functions - shrink-wrap

`shrink-wrap | prologue | push ebp  <>  movzx eax,word [ecx+N] | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeDistribution::GetNextType1PointInRegion` | 133 | 9 | 2 | limited | SimJP/SimJP.ATreeDistributionSquares.txt |

## Group 386: 1 functions - source

`source | prologue | mov R,R  <>  cmp R,dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParser::SkipWhiteSpace` | 133 | 11 | 1 | open | SimJP/SimJP.AParser.txt |

## Group 387: 1 functions - calls

`calls | only ours: TMath::SinCos`  
ours calls TMath::SinCos, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TQuaternion::SetFromEulerRollPitchYaw` | 134 | 64 | 1 | open | TKernelInterface/TKernelInterface.TQuaternionDirection.txt |

## Group 388: 1 functions - sched

`sched | body | call addr  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniRgrAttackState::OnActivate` | 135 | 1 | 2 | limited | SimJP/SimJP.AMiniRgrAttackStateModeState.txt |

## Group 389: 1 functions - fp

`fp | body | fadd dword [R+N]  <>  fld dword [R+N] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkInfo::NewVisitorArrival` | 135 | 3 | 2 | limited | SimJP/SimJP.AParkInfoArrivals.txt |

## Group 390: 1 functions - source

`source | body | mov dword [R+N],R  <>  mov R,N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkinShaderHAL::ctor` | 136 | 5 | 1 | open | TSkinShaderD3D/TSkinShaderD3D.TSkinShaderHALDevice.txt |

## Group 391: 1 functions - sched

`sched | body | inc R  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSumOfMinterms::ctor` | 137 | 1 | 7 | limited | TKernelInterface/TKernelInterface.TSumOfMinterms.txt |

## Group 392: 1 functions - source

`source | body | fld dword [R+N]  <>  fld dword [R+N] | ours longer`  
alike here, but 36 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::RotateZ` | 138 | 36 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 393: 1 functions - source

`source | body | movsx R,R  <>  movsx R,byte [R+N] | ours shorter`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisitorInterface::ChangeThought` | 138 | 3 | 1 | open | SimJP/SimJP.AVisitorInterfaceStates.txt |

## Group 394: 1 functions - source

`source | body | fstp st(N)  <>  fstp st(N) | same size`  
alike here, but 1 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderContext::CullSphereToFrustum` | 139 | 1 | 1 | limited | TRenderInterface/TRenderInterface.TRenderContext.txt |

## Group 395: 1 functions - sched

`sched | body | mov R,N  <>  mov R,N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASteerManager::GetDebugColor` | 139 | 4 | 1 | open | SimJP/SimJP.ASteerManager.txt |

## Group 396: 1 functions - branch

`branch | body | jne N  <>  jne label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParser::GetTokenString` | 139 | 1 | 1 | open | SimJP/SimJP.AParser.txt |

## Group 397: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  mov R,dword [R+N] | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TProfiler::ctor` | 141 | 5 | 1 | open | TKernelInterface/TKernelInterface.TProfilerReport.txt |

## Group 398: 1 functions - source

`source | body | fld dword [R+N]  <>  fld dword [R] | ours shorter`  
alike here, but 19 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::RotateY` | 142 | 19 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 399: 1 functions - sched

`sched | body | lea R,[R+N]  <>  mov R,N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AModelRepos::GetUniqueName` | 142 | 8 | 1 | open | SimJP/SimJP.AModelRepos.txt |

## Group 400: 1 functions - source

`source | body | fld dword [R+R*N]  <>  fld dword [addr] | ours longer`  
alike here, but 9 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::IsBuildableArea` | 143 | 9 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |

## Group 401: 1 functions - sched

`sched | body | lea R,[R]  <>  mov R,dword [R+R*N+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWidget::SerialiseState` | 143 | 1 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetTree.txt |

## Group 402: 1 functions - sched

`sched | body | mov R,R  <>  fld dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TScene::Update` | 144 | 2 | 3 | limited | TRenderInterface/TRenderInterface.TScene.txt |

## Group 403: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  add R,N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIMenuDialog::SetSelectedItem` | 145 | 1 | 1 | open | PGUICore/PGUICore.PGUIMenuDialogSelection.txt |

## Group 404: 1 functions - calls

`calls | only the original: FUN_004f9cb0, TLocalisedString::Delete | only ours: TLString::dtor (no known address), TPCString::dtor (no known address)`  
the original calls FUN_004f9cb0, TLocalisedString::Delete, ours does not; ours calls TLString::dtor (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisFoodData::dtor` | 146 | 23 | 1 | open | SimJP/SimJP.ABaseClassDestructors.txt |

## Group 405: 1 functions - shrink-wrap

`shrink-wrap | prologue | mov edx,ecx  <>  push ebx | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFossilHuntGroundSet::IsGroundInSet` | 146 | 40 | 1 | open | SimJP/SimJP.AFossilHuntGroundSetUpdate.txt |

## Group 406: 1 functions - source

`source | body | lea R,[R+N]  <>  mov R,dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABuildingSteer::Serialise` | 147 | 2 | 1 | limited | SimJP/SimJP.ABuildingSteer.txt |

## Group 407: 1 functions - source

`source | body | mov R,dword [R+N]  <>  movsx R,word [R+N] | ours longer`  
alike here, but 7 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TAnimation::SetTime` | 148 | 7 | 4 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 408: 1 functions - source

`source | body | fsub dword [addr]  <>  mov R,dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadRestAddonInteraction::ctor` | 150 | 5 -Op? | 1 | open | SimJP/SimJP.ARoadRestAddonInteractionNodeConstructor.txt |

## Group 409: 1 functions - calls

`calls | only the original: TGUIComponentCache::Invalidate, TGenericDList::RemoveAll | only ours: TGUIComponentCache::dtor`  
the original calls TGUIComponentCache::Invalidate, TGenericDList::RemoveAll, ours does not; ours calls TGUIComponentCache::dtor, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIComponentCache::vector-deleting-dtor` | 151 | 8 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetCopy.txt |

## Group 410: 1 functions - fp

`fp | body | fld dword [R]  <>  fmul dword [R] | ours longer`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::RaySegmentVsLine2D` | 152 | 3 | 2 | limited | TKernelInterface/TKernelInterface.TMath.txt |

## Group 411: 1 functions - regalloc

`regalloc | prologue | mov eax,dword [esp+N]  <>  mov ecx,dword [esp+N] | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::TransformVector` | 152 | 0 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 412: 1 functions - sched

`sched | prologue | mov byte [R],N  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PPropertyWriter::AddDefinitionBlock` | 153 | 3 | 3 | limited | PPropertyParser/PPropertyParser.PPropertyWriter.txt |

## Group 413: 1 functions - sched

`sched | body | mov R,R  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniRgrAttackState::ShowHudElements` | 153 | 3 | 2 | limited | SimJP/SimJP.AMiniRgrAttackStateModeState.txt |

## Group 414: 1 functions - source

`source | body | mov R,dword [R+N]  <>  push N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TCString::FindReverse` | 154 | 3 | 3 | limited | TKernelInterface/TKernelInterface.TCString.txt |

## Group 415: 1 functions - branch

`branch | body | jb label  <>  jae label | ours longer`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TQuaternion::Lerp` | 154 | 19 | 1 | limited | TKernelInterface/TKernelInterface.TQuaternion.txt |

## Group 416: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov R,dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMenuState::PositionInfoPanel` | 154 | 3 | 2 | open | SimJP/SimJP.AMenuState.txt |

## Group 417: 1 functions - source

`source | body | add R,N  <>  jmp label | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadPoint::GetHighestRoadTemptations` | 154 | 3 | 2 | open | SimJP/SimJP.ARoadPointSegments.txt |

## Group 418: 1 functions - regalloc

`regalloc | body | mov edx,dword [ecx]  <>  mov eax,dword [ecx] | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainDecalSection::Invalidate` | 155 | 0 | 2 | limited | TTerrainInterface/TTerrainInterface.TTerrainDecal.txt |

## Group 419: 1 functions - sched

`sched | body | mov R,R  <>  mov dword [R],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitManager::ForceRemoveDyingUnits` | 155 | 1 | 1 | open | SimJP/SimJP.AUnitManagerUnits.txt |

## Group 420: 1 functions - source

`source | body | lea R,[R+N]  <>  add R,N | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `APhotoAlbum::RunScheduledDeletions` | 155 | 2 | 4 | limited | SimJP/SimJP.APhotoAlbumPhotos.txt |

## Group 421: 1 functions - source

`source | body | xor R,R  <>  mov R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWeatherManager::GetNewWeatherType` | 155 | 5 | 1 | open | SimJP/SimJP.AWeatherManagerTypes.txt |

## Group 422: 1 functions - source

`source | body | test R,R  <>  lea R,[R-N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADNAManager::RemoveOldestItem` | 156 | 10 | 1 | open | SimJP/SimJP.ADNAManagerItems.txt |

## Group 423: 1 functions - sched

`sched | body | mov dword [R],addr  <>  movzx R,word [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSpriteMeshHAL::ctor` | 157 | 1 | 3 | limited | TSpriteShaderD3D/TSpriteShaderD3D.TSpriteShaderHAL.txt |

## Group 424: 1 functions - source

`source | body | add R,-N  <>  fchs | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderD3DInterface::TransformGamma` | 157 | 3 | 2 | open | TRenderD3DInterface/TRenderD3DInterface.TRenderD3DInterfaceCalls.txt |

## Group 425: 1 functions - source

`source | body | mov byte [R+N],N  <>  mov byte [R+N],N | same size`  
alike here, but 13 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitInfoState::OnInsertion` | 157 | 13 | 2 | limited | SimJP/SimJP.AUnitInfoStateDialog.txt |

## Group 426: 1 functions - sched

`sched | body | call addr  <>  add R,N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADNAInventoryDialog::RegenerateQueue` | 157 | 1 | 2 | limited | SimJP/SimJP.ADNAInventoryDialogLists.txt |

## Group 427: 1 functions - source

`source | body | push N  <>  je label | ours shorter`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIStyle::dtor` | 160 | 2 | 3 | limited | TGuiInterface/TGuiInterface.TGUIStyleRootComponents.txt |

## Group 428: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov dword [R],N | ours longer`  
alike here, but 4 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVibrationManager::OnDestroy` | 161 | 4 | 1 | open | SimJP/SimJP.AVibrationManagerTask.txt |

## Group 429: 1 functions - source

`source | body | add R,N  <>  mov dword [R],R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniGameState::NextVisibleTarget` | 162 | 12 | 2 | open | SimJP/SimJP.AMiniGameStateTargets.txt |

## Group 430: 1 functions - calls

`calls | only the original: TMatrix44::Multiply | only ours: APrimComposite::GetChild, APrimComposite::GetChildCount, FUN_0064f4c0`  
the original calls TMatrix44::Multiply, ours does not; ours calls APrimComposite::GetChild, APrimComposite::GetChildCount, FUN_0064f4c0, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `APrim::TestPrimIntersect_Composite_Prim` | 162 | 24 | 1 | open | SimJP/SimJP.APrimComposite.txt |

## Group 431: 1 functions - source

`source | body | call addr  <>  mov byte [R],N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TLocale::IsValid` | 163 | 8 | 2 | open | TKernelInterface/TKernelInterface.TLocale.txt |

## Group 432: 1 functions - sched

`sched | body | je label  <>  mov dword [R+N],R | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PPropertyWriter::Put` | 164 | 3 | 2 | limited | PPropertyParser/PPropertyParser.PPropertyWriter.txt |

## Group 433: 1 functions - calls

`calls | only the original: AGUISystem::GetGUISystem, TSystem::GetCStringPool, TSystem::GetLocale`  
the original calls AGUISystem::GetGUISystem, TSystem::GetCStringPool, TSystem::GetLocale, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWindowsScreenResDialog::ctor` | 164 | 3 | 1 | open | SimJP/SimJP.AWindowsScreenResDialog.txt |

## Group 434: 1 functions - fp

`fp | body | fld dword [addr]  <>  fld dword [R] | same size`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrainPreview::AddBirds` | 166 | 2 | 2 | limited | SimJP/SimJP.ASimJPTerrainPreview.txt |

## Group 435: 1 functions - source

`source | body | cmp R,-N  <>  mov R,dword [R+N] | ours longer`  
alike here, but 12 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIInputContext::IsInput` | 167 | 12 | 1 | open | TGuiInterface/TGuiInterface.TGUIInputContextCommands.txt |

## Group 436: 1 functions - source

`source | body | cmp R,-N  <>  jmp label | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AInputMap::IsInput` | 167 | 7 | 2 | limited | SimJP/SimJP.AInputMapLookup.txt |

## Group 437: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  lea R,[R*N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TInputDevice::StopRepeat` | 169 | 1 | 6 | limited | TInputInterface/TInputInterface.TInputDevice.txt |

## Group 438: 1 functions - branch

`branch | body | jae label  <>  jae label | same size`  
the same instructions, but this jump goes to another place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitHatcheryPowerBox::HurtUnit` | 169 | 0 | 1 | open | Units/Units.AUnitBuildings.txt |

## Group 439: 1 functions - calls

`calls | only the original: FUN_00535b40, FUN_00535b80, FUN_00535d80 | only ours: TPooledWString::Delete, ?Find@?$TSortedArray@V?$TMap_TPair@VTPWString@Toshi@@HU?$TComparator@VTPWString@Toshi@@@2@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@VTPWString@Toshi@@HU?$TComparator@VTPWString@Toshi@@@2@@Toshi@@@2@ABV?$TMap_TPair@VTPWString@Toshi@@HU?$TComparator@VTPWString@Toshi@@@2@@2@@Z (no known address)`  
the original calls FUN_00535b40, FUN_00535b80, FUN_00535d80, ours does not; ours calls TPooledWString::Delete, ?Find@?$TSortedArray@V?$TMap_TPair@VTPWString@Toshi@@HU?$TComparator@VTPWString@Toshi@@@2@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@VTPWString@Toshi@@HU?$TComparator@VTPWString@Toshi@@@2@@Toshi@@@2@ABV?$TMap_TPair@VTPWString@Toshi@@HU?$TComparator@VTPWString@Toshi@@@2@@2@@Z (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinopediaState::ctor` | 169 | 17 | 1 | open | SimJP/SimJP.ADinopediaStatePages.txt |

## Group 440: 1 functions - calls

`calls | only the original: FUN_00730f7c | only ours: ARoadPoint::GetAddonObject`  
the original calls FUN_00730f7c, ours does not; ours calls ARoadPoint::GetAddonObject, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadPoint::SetAddonPosition` | 169 | 27 -Op? | 1 | open | SimJP/SimJP.ARoadPointAddons.txt |

## Group 441: 1 functions - shrink-wrap

`shrink-wrap | prologue | mov edi,ecx  <>  push ebx | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBehaviour::ForceBehaviour` | 169 | 9 | 1 | open | SimJP/SimJP.AUnitBehaviourCalls.txt |

## Group 442: 1 functions - source

`source | body | mov R,R  <>  shl R,N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TKeyframeLibrary::Create` | 170 | 11 | 2 | limited | TRenderInterface/TRenderInterface.TAnimationCalls.txt |

## Group 443: 1 functions - source

`source | body | mov byte [R],R  <>  mov byte [R+N],R | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::CreateKnockMusterZoneTarget` | 170 | 6 | 2 | open | SimJP/SimJP.AActiveUnitScript.txt |

## Group 444: 1 functions - fp

`fp | body | fld dword [R+N]  <>  fld dword [addr] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFreeCamera::InputPushForwards` | 170 | 4 | 2 | open | SimJP/SimJP.AFreeCamera.txt |

## Group 445: 1 functions - calls

`calls | only the original: FUN_00660be0, FUN_00660c10, TCString::dtor, TWString::dtor | only ours: TCString::vector-deleting-dtor (no known address), TLString::dtor (no known address), TPCString::dtor (no known address), TWString::vector-deleting-dtor (no known address)`  
the original calls FUN_00660be0, FUN_00660c10, TCString::dtor, TWString::dtor, ours does not; ours calls TCString::vector-deleting-dtor (no known address), TLString::dtor (no known address), TPCString::dtor (no known address), TWString::vector-deleting-dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParam::Clear` | 170 | 22 | 2 | limited | SimJP/SimJP.AParam.txt |

## Group 446: 1 functions - sched

`sched | body | mov R,dword [R+R+N]  <>  mov R,dword [R+R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TModelD3D::Unload` | 171 | 1 | 1 | open | TRenderD3DInterface/TRenderD3DInterface.TModelD3D.txt |

## Group 447: 1 functions - calls

`calls | only ours: AType1Trees::dtor (no known address)`  
ours calls AType1Trees::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeDistribution::SwapType1Tree` | 171 | 22 | 2 | limited | SimJP/SimJP.ATreeDistributionSquares.txt |

## Group 448: 1 functions - calls

`calls | only the original: TPCString::ms_sEmpty`  
the original calls TPCString::ms_sEmpty, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PPropertyWriter::PutPropertyName` | 172 | 3 | 6 | limited | PPropertyParser/PPropertyParser.PPropertyWriterCalls.txt |

## Group 449: 1 functions - sched

`sched | body | mov R,dword [R+R*N+addr]  <>  mov dword [R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWindowsScreenResDialog::OnAcceptButtonAction` | 172 | 2 | 2 | limited | SimJP/SimJP.AWindowsScreenResDialog.txt |

## Group 450: 1 functions - shrink-wrap

`shrink-wrap | prologue | mov esi,ecx  <>  push ebx | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadPoint::AddSegment` | 172 | 13 | 2 | limited | SimJP/SimJP.ARoadPointEditing.txt |

## Group 451: 1 functions - sched

`sched | body | mov R,dword [addr]  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABuildingSteer::Deserialise` | 172 | 1 | 1 | limited | SimJP/SimJP.ABuildingSteerCalls.txt |

## Group 452: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  jmp label | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIStyle::Create` | 173 | 2 | 1 | open | TGuiInterface/TGuiInterface.TGUIStyleComponents.txt |

## Group 453: 1 functions - calls

`calls | only the original: FUN_00470100, FUN_00482bf0, FUN_00482c30 | only ours: ?Find@?$TSortedArray@V?$TMap_TPair@VTPCString@Toshi@@IU?$TComparator@VTPCString@Toshi@@@2@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@VTPCString@Toshi@@IU?$TComparator@VTPCString@Toshi@@@2@@Toshi@@@2@ABV?$TMap_TPair@VTPCString@Toshi@@IU?$TComparator@VTPCString@Toshi@@@2@@2@@Z (no known address), TPCString::dtor (no known address)`  
the original calls FUN_00470100, FUN_00482bf0, FUN_00482c30, ours does not; ours calls ?Find@?$TSortedArray@V?$TMap_TPair@VTPCString@Toshi@@IU?$TComparator@VTPCString@Toshi@@@2@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@VTPCString@Toshi@@IU?$TComparator@VTPCString@Toshi@@@2@@Toshi@@@2@ABV?$TMap_TPair@VTPCString@Toshi@@IU?$TComparator@VTPCString@Toshi@@@2@@2@@Z (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASaveData::GetClassVersion` | 173 | 8 | 2 | open | SimJP/SimJP.ASaveData.txt |

## Group 454: 1 functions - source

`source | body | mov R,dword [R+N]  <>  fstp dword [R+N] | ours shorter`  
alike here, but 5 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::LoadUnitVariables` | 173 | 5 | 1 | open | SimJP/SimJP.AActiveUnitScript.txt |

## Group 455: 1 functions - source

`source | body | je label  <>  mov dword [R+N],N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TLocale::ChangeLocale` | 175 | 12 | 2 | limited | TKernelInterface/TKernelInterface.TLocale.txt |

## Group 456: 1 functions - sched

`sched | prologue | mov R,byte [addr]  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFloraPlacementState::UpdateContextButtons` | 175 | 2 | 1 | open | SimJP/SimJP.AFloraPlacementState.txt |

## Group 457: 1 functions - source

`source | body | push N  <>  mov R,dword [R+N] | ours longer`  
alike here, but 4 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWallUnitNode::GetHealthRatio` | 176 | 4 | 2 | open | SimJP/SimJP.AWallUnitNodePlacement.txt |

## Group 458: 1 functions - calls

`calls | only the original: FUN_0064bfe0, FUN_0064c5c0 | only ours: TPooledCString::Delete, ?SetCapacity@?$TArray@VBoneGeomInstance@AGeomTemplateInstance@@@Toshi@@QAEXH@Z (no known address)`  
the original calls FUN_0064bfe0, FUN_0064c5c0, ours does not; ours calls TPooledCString::Delete, ?SetCapacity@?$TArray@VBoneGeomInstance@AGeomTemplateInstance@@@Toshi@@QAEXH@Z (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGeomTemplateInstance::CreateBoneInstances` | 176 | 36 | 3 | open | SimJP/SimJP.AGeomTemplateInstanceBones.txt |

## Group 459: 1 functions - source

`source | body | push R  <>  test R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainDecal::dtor` | 177 | 2 | 2 | open | TTerrainInterface/TTerrainInterface.TTerrainDecal.txt |

## Group 460: 1 functions - sched

`sched | body | jb label  <>  jae label | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrain::GetUIFlags` | 177 | 2 | 3 | limited | SimJPTerrain/SimJPTerrain.ASimJPTerrain.txt |

## Group 461: 1 functions - calls

`calls | only the original: TMemory::Free, TMemory::GetMemManager | only ours: operator delete (no known address)`  
the original calls TMemory::Free, TMemory::GetMemManager, ours does not; ours calls operator delete (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMemory::dtor` | 177 | 10 | 7 | limited | TKernelInterface/TKernelInterface.TMemory.txt |

## Group 462: 1 functions - source

`source | body | mov R,dword [R]  <>  test R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::IsNonCannibalFoodTargetCompare` | 177 | 13 | 1 | open | SimJP/SimJP.AActiveUnitTargets.txt |

## Group 463: 1 functions - source

`source | body | jmp label  <>  add R,N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAvoidBeaconComponent::ModifyResponseState` | 177 | 20 | 2 | open | SimJP/SimJP.AAvoidBeaconComponentEmit.txt |

## Group 464: 1 functions - calls

`calls | only the original: TGenericListener::Disconnect`  
the original calls TGenericListener::Disconnect, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisRideComponent::ConfirmUnitPurchase` | 177 | 4 | 3 | limited | SimJP/SimJP.AVisRideComponentDialogs.txt |

## Group 465: 1 functions - outlined

`outlined | body | call dword [addr]  <>  movsx R,byte [R+N] | ours shorter`  
ours calls here; the original has the code inline (missing inline?)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABuildPlacementState::PlaceBuilding` | 179 | 7 | 2 | limited | SimJP/SimJP.ABuildPlacementStatePlace.txt |

## Group 466: 1 functions - fp

`fp | prologue | fcomp dword [addr]  <>  fld dword [addr] | ours longer`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATacMapState::Get16BitColour` | 179 | 13 | 2 | limited | SimJP/SimJP.ATacMapStateBorder.txt |

## Group 467: 1 functions - sched

`sched | body | mov R,dword [R*N+addr]  <>  mov dword [R+R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASoundManager::PlaySound` | 179 | 1 | 1 | open | SimJP/SimJP.ASoundManagerSamples.txt |

## Group 468: 1 functions - source

`source | body | xor R,R  <>  mov R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadNetwork::SafeDestroyRoads` | 180 | 9 | 1 | open | SimJP/SimJP.ARoadNetworkPoints.txt |

## Group 469: 1 functions - calls

`calls | only the original: ABalloonSteer::DoState_Flying, ABalloonSteer::DoState_Landing, ABalloonSteer::DoState_Takeoff | only ours: AHelicopterSteer::DoState_Flying, AHelicopterSteer::DoState_Landing, AHelicopterSteer::DoState_Takeoff`  
the original calls ABalloonSteer::DoState_Flying, ABalloonSteer::DoState_Landing, ABalloonSteer::DoState_Takeoff, ours does not; ours calls AHelicopterSteer::DoState_Flying, AHelicopterSteer::DoState_Landing, AHelicopterSteer::DoState_Takeoff, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABalloonSteer::Imp_Update` | 185 | 13 | 2 | limited | SimJP/SimJP.ABalloonSteer.txt |

## Group 470: 1 functions - calls

`calls | only the original: PPropertyValue::Assign | only ours: PPropertyValue::ctor, PPropertyValue::operator=`  
the original calls PPropertyValue::Assign, ours does not; ours calls PPropertyValue::ctor, PPropertyValue::operator=, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PPropertyValueArray::ctor` | 186 | 16 | 5 | limited | PPropertyParser/PPropertyParser.PPropertyValueCalls.txt |

## Group 471: 1 functions - regalloc

`regalloc | body | mov ecx,dword [ebx+N]  <>  mov edx,dword [ebx+N] | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIMenuTree::FlushOldDialogs` | 188 | 0 | 3 | limited | PGUICore/PGUICore.PGUIMenuTreeInput.txt |

## Group 472: 1 functions - branch

`branch | body | jl label  <>  jge label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkeletonInstance::GetBoneTransformCurrent` | 190 | 11 | 1 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 473: 1 functions - fp

`fp | body | fsubr dword [addr]  <>  fchs | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `HermiteTransition::QuatSquad` | 190 | 2 -Op? | 1 | open | SimJP/SimJP.ACameraMoveHermiteQuat.txt |

## Group 474: 1 functions - source

`source | body | je label  <>  push R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGatePlacementState::dtor` | 190 | 1 | 2 | limited | SimJP/SimJP.AGatePlacementStatePlace.txt |

## Group 475: 1 functions - source

`source | body | xor R,R  <>  add R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadPoint::GetDistToBin` | 190 | 6 | 2 | open | SimJP/SimJP.ARoadPointSegments.txt |

## Group 476: 1 functions - source

`source | body | fcomp dword [addr]  <>  jmp label | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADNAManager::GetSellPriceDescription` | 191 | 15 | 1 | open | SimJP/SimJP.ADNAManagerItems.txt |

## Group 477: 1 functions - source

`source | body | shr R,N  <>  mov R,R | ours longer`  
alike here, but 19 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrain::SetUIFlags` | 193 | 19 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPTerrain.txt |

## Group 478: 1 functions - sched

`sched | body | mov dword [R+N],R  <>  mov dword [R+N],R | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitHelicopter::RemovePassenger` | 193 | 5 | 2 | limited | SimJP/SimJP.AUnitHelicopterPassengers.txt |

## Group 479: 1 functions - source

`source | body | mov R,N  <>  fld dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisFoodComponent::UnitExitedPath` | 193 | 9 | 1 | open | SimJP/SimJP.AVisFoodComponentMisc.txt |

## Group 480: 1 functions - sched

`sched | body | mov dword [R+N],R  <>  inc dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainShaderHAL::Create` | 194 | 2 | 2 | limited | TTerrainShaderD3D/TTerrainShaderD3D.TTerrainShaderHALLowEnd.txt |

## Group 481: 1 functions - sched

`sched | prologue | cmp R,N  <>  cmp R,N | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoMoveState::ProcessCommand` | 195 | 17 | 1 | open | SimJP/SimJP.ADinoMoveState.txt |

## Group 482: 1 functions - source

`source | body | lea R,[R-N]  <>  mov R,dword [R+N] | ours shorter`  
alike here, but 5 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TPile::RawAlloc` | 197 | 5 | 2 | limited | TKernelInterface/TKernelInterface.TPile.txt |

## Group 483: 1 functions - sched

`sched | body | mov R,dword [addr]  <>  mov R,dword [R] | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASoundManager::Pause` | 197 | 4 | 1 | open | SimJP/SimJP.ASoundManagerChannels.txt |

## Group 484: 1 functions - source

`source | body | mov R,N  <>  mov R,dword [R+N] | ours longer`  
alike here, but 10 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeManager::CreateTreeNodeByTreeName` | 198 | 10 | 1 | open | SimJP/SimJP.ATreeManagerCreate.txt |

## Group 485: 1 functions - source

`source | body | mov R,dword [R+N]  <>  movzx R,word [R+N] | same size`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TIndexBlockResource::Lock` | 199 | 2 | 2 | limited | TRenderD3DInterface/TRenderD3DInterface.TD3DIndexBlockResourceCalls.txt |

## Group 486: 1 functions - source

`source | prologue | mov R,N  <>  mov R,N | ours longer`  
alike here, but 102 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMissionController::LoadMission` | 200 | 102 | 4 | limited | SimJP/SimJP.AMissionControllerMissions.txt |

## Group 487: 1 functions - calls

`calls | only ours: TLocaleChangeEvent::ctor`  
ours calls TLocaleChangeEvent::ctor, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TLocale::ChangeLocale` | 201 | 16 | 1 | limited | TKernelInterface/TKernelInterface.TLocaleEvent.txt |

## Group 488: 1 functions - source

`source | body | mov dword [R],N  <>  fld dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisitorInterface::GetStats` | 201 | 20 | 1 | open | SimJP/SimJP.AVisitorInterfaceNeeds.txt |

## Group 489: 1 functions - stack

`stack | body | mov R,dword [R+N]  <>  mov R,dword [R+N] | same size`  
same instruction, other stack slot - try reordering local declarations (slots follow declaration order)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ALoadSaveStateWin::OnDeleteButton` | 203 | 2 | 2 | open | SimJP/SimJP.ALoadSaveStateWinCommands.txt |

## Group 490: 1 functions - source

`source | prologue | mov R,R  <>  mov R,dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainInterface::SafeGetHeightPositionSet` | 204 | 23 | 2 | limited | TTerrainInterface/TTerrainInterface.TTerrainInterface.txt |

## Group 491: 1 functions - regalloc

`regalloc | body | cmp ebx,ecx  <>  cmp ecx,ebx | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitOrdersPopup::OnActionEvent` | 204 | 0 | 1 | open | SimJP/SimJP.AUnitOrdersPopupAttach.txt |

## Group 492: 1 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  mov ebp,dword [esp+N] | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABuildingAnimation::PlayAnimation` | 205 | 22 | 1 | open | SimJP/SimJP.ABuildingAnimation.txt |

## Group 493: 1 functions - source

`source | body | lea R,[R+N]  <>  cmp R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainInterface::ComputeShadowBuffer` | 206 | 4 | 2 | open | TTerrainInterface/TTerrainInterface.TTerrainInterfaceDevice.txt |

## Group 494: 1 functions - source

`source | body | mov R,dword [R+N]  <>  test R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::CreateKnockMusterZone` | 206 | 2 | 3 | open | SimJP/SimJP.AActiveUnitScript.txt |

## Group 495: 1 functions - source

`source | body | mov R,dword [R]  <>  mov R,dword [R+N] | ours longer`  
alike here, but 8 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACreatureSteer::Deserialise` | 206 | 8 | 1 | open | SimJP/SimJP.ACreatureSteerSave.txt |

## Group 496: 1 functions - source

`source | prologue | fld st(N)  <>  fld st(N) | same size`  
alike here, but 43 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::Determinant4` | 208 | 43 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 497: 1 functions - calls

`calls | only the original: AMessagePopupState::ctor, FUN_004869e0 | only ours: AMessagePopupState::ctor, TLString::dtor (no known address)`  
the original calls AMessagePopupState::ctor, FUN_004869e0, ours does not; ours calls AMessagePopupState::ctor, TLString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFrontEndMainMenuState::OnQuitAction` | 208 | 4 | 2 | open | SimJP/SimJP.AFrontEndMainMenuStateButtons.txt |

## Group 498: 1 functions - source

`source | body | mov R,dword [R+N]  <>  fld dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::PushTarget` | 208 | 5 -Op? | 3 | limited | SimJP/SimJP.AActiveUnitScript.txt |

## Group 499: 1 functions - calls

`calls | only the original: TMath::PI`  
the original calls TMath::PI, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGUIRenderModel::ctor` | 208 | 28 | 1 | open | SimJP/SimJP.AGUIRenderModelScene.txt |

## Group 500: 1 functions - source

`source | body | mov R,dword [R]  <>  test R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIListBox::SetScrollBarStyle` | 210 | 2 | 1 | open | PGUICore/PGUICore.PGUIListBoxItems.txt |

## Group 501: 1 functions - source

`source | body | mov R,N  <>  mov R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBehaviour::ctor` | 210 | 100 | 1 | open | SimJP/SimJP.AUnitBehaviourConstructor.txt |

## Group 502: 1 functions - shrink-wrap

`shrink-wrap | prologue | mov ebx,ecx  <>  push ebx | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSun::Set` | 212 | 14 | 1 | limited | TRenderInterface/TRenderInterface.TEnvironment.txt |

## Group 503: 1 functions - source

`source | body | mov R,dword [R]  <>  mov dword [R+N],R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACamera::SetFocalPoint` | 212 | 5 -Op? | 4 | limited | SimJP/SimJP.ACameraFacing.txt |

## Group 504: 1 functions - calls

`calls | only ours: ARANode::dtor`  
ours calls ARANode::dtor, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARandomAnimations::dtor` | 212 | 8 | 4 | limited | SimJP/SimJP.ARandomAnimationsList.txt |

## Group 505: 1 functions - source

`source | body | mov dword [R+N],R  <>  add R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTransformObject::ctor` | 213 | 4 | 2 | limited | TRenderInterface/TRenderInterface.TTransformObject.txt |

## Group 506: 1 functions - calls

`calls | only the original: AFSMState::Update`  
the original calls AFSMState::Update, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFSMState::Update` | 213 | 21 | 1 | open | SimJP/SimJP.AFSM.txt |

## Group 507: 1 functions - sched

`sched | body | inc R  <>  movsx R,word [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::EmphasizeCenter` | 214 | 1 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |

## Group 508: 1 functions - source

`source | body | mov R,dword [addr]  <>  xor R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrain::IsGrass` | 214 | 5 | 3 | limited | SimJPTerrain/SimJPTerrain.ASimJPTerrain.txt |

## Group 509: 1 functions - source

`source | prologue | mov R,R  <>  mov dword [R],addr | ours longer`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAnimationState::dtor` | 214 | 2 | 3 | limited | SimJP/SimJP.AAnimationStateEntries.txt |

## Group 510: 1 functions - source

`source | body | xor R,R  <>  mov dword [R+N],N | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TKernelInterface::dtor` | 215 | 1 | 3 | limited | TKernelInterface/TKernelInterface.TKernelInterfaceCalls.txt |

## Group 511: 1 functions - source

`source | prologue | mov R,R  <>  sub R,N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisSafariComponent::UpdateBuildingStatus` | 215 | 13 | 1 | open | SimJP/SimJP.AVisSafariComponentJeep.txt |

## Group 512: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov dword [R],R | ours longer`  
alike here, but 5 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TQuaternion::RotateVector` | 216 | 5 | 1 | limited | TKernelInterface/TKernelInterface.TQuaternion.txt |

## Group 513: 1 functions - fp

`fp | body | fld dword [R+N]  <>  fld st(N) | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSphere::Union` | 216 | 14 | 1 | open | TKernelInterface/TKernelInterface.TSphere.txt |

## Group 514: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  movsx R,word [R+N] | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkeletonInstance::RemoveAnimation` | 217 | 1 | 4 | limited | TRenderInterface/TRenderInterface.TAnimationCalls.txt |

## Group 515: 1 functions - source

`source | epilogue | mov R,R  <>  jmp label | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASecurityCameraComponent::GetRandomLookAtTarget` | 218 | 6 | 2 | limited | SimJP/SimJP.ASecurityCameraComponentTargets.txt |

## Group 516: 1 functions - sched

`sched | body | mov byte [R+N],R  <>  movzx R,byte [R+N] | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUITextureSection::Assign` | 219 | 5 | 4 | limited | TGuiInterface/TGuiInterface.TGUITextureSection.txt |

## Group 517: 1 functions - calls

`calls | only the original: tfree | only ours: operator delete (no known address)`  
the original calls tfree, ours does not; ours calls operator delete (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainSection::dtor` | 220 | 15 | 5 | limited | TTerrainInterface/TTerrainInterface.TTerrainSection.txt |

## Group 518: 1 functions - source

`source | body | cmp R,dword [addr]  <>  cmp R,N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniRgrAttackState::GetNextMode` | 220 | 19 | 1 | open | SimJP/SimJP.AMiniRgrAttackState.txt |

## Group 519: 1 functions - source

`source | epilogue | add R,N  <>  jmp label | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ANeuralNetFile::CreateNetFile` | 220 | 10 | 2 | limited | SimJP/SimJP.ANeuralNetFileCreate.txt |

## Group 520: 1 functions - regalloc

`regalloc | body | mov edi,ecx  <>  mov ebp,ecx | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBuilding::UnitEnterBuilding` | 222 | 0 | 1 | open | SimJP/SimJP.AUnitBuildingInside.txt |

## Group 521: 1 functions - source

`source | body | mov R,dword [addr]  <>  test R,R | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGUISystem::GetSkuDialog` | 222 | 2 | 2 | open | SimJP/SimJP.AGUISystemSkuDialog.txt |

## Group 522: 1 functions - source

`source | body | mov R,dword [R]  <>  xor R,R | ours longer`  
alike here, but 11 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinopediaSpeciesListDialog::OnRowChange` | 227 | 11 | 2 | limited | SimJP/SimJP.ADinopediaSpeciesListDialogScrolling.txt |

## Group 523: 1 functions - calls

`calls | only the original: TVector3::VEC_NEGY`  
the original calls TVector3::VEC_NEGY, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASoundManager::ctor` | 227 | 1 | 2 | limited | SimJP/SimJP.ASoundManagerConstructor.txt |

## Group 524: 1 functions - source

`source | body | lea R,[R+R]  <>  mov R,dword [R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWidgetInfo::GetStateExpression` | 228 | 21 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetInfo.txt |

## Group 525: 1 functions - sched

`sched | prologue | mov dword [R+N],N  <>  mov R,dword [addr] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadNetwork::Create` | 228 | 2 | 2 | limited | SimJP/SimJP.ARoadNetworkGrid.txt |

## Group 526: 1 functions - fp

`fp | body | fsubr dword [R+N]  <>  fchs | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitVehicle::Imp_UpdateAesthetics` | 229 | 2 -Op? | 1 | open | SimJP/SimJP.AUnitVehicleStates.txt |

## Group 527: 1 functions - sched

`sched | body | xor R,R  <>  and R,N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrain::PlaceBuildingRegion` | 230 | 4 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPTerrainCalls2.txt |

## Group 528: 1 functions - source

`source | body | test R,R  <>  jmp label | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisViewingComponent::RemoveUserFromList` | 230 | 20 | 1 | open | SimJP/SimJP.AVisViewingComponentVisitors.txt |

## Group 529: 1 functions - source

`source | body | mov R,R  <>  push R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBehaviourMgr::LoadBehaviourCallable` | 231 | 80 | 4 | limited | SimJP/SimJP.AUnitBehaviourMgrLoad.txt |

## Group 530: 1 functions - source

`source | body | movzx R,byte [R+N]  <>  mov R,dword [R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainSection::CreateDecalSection` | 233 | 47 | 2 | limited | TTerrainInterface/TTerrainInterface.TTerrainSectionCalls.txt |

## Group 531: 1 functions - source

`source | body | jmp label  <>  mov R,dword [R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWidget::WalkUpDownTree` | 234 | 6 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetTree.txt |

## Group 532: 1 functions - outlined

`outlined | body | call addr  <>  lea R,[R+N] | ours longer`  
ours calls here; the original has the code inline (missing inline?)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisBalloonComponent::CreatePath` | 234 | 4 | 2 | open | SimJP/SimJP.AVisBalloonCrashTime.txt |

## Group 533: 1 functions - sched

`sched | body | fxch st(N)  <>  mov dword [R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUITextureAnimation::GetBBox` | 235 | 2 | 1 | open | TGuiInterface/TGuiInterface.TGUITextureAnimation.txt |

## Group 534: 1 functions - sched

`sched | body | mov byte [R+N],N  <>  mov R,byte [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::CanNuzzleTarget` | 236 | 10 | 1 | open | SimJP/SimJP.AActiveUnitScript.txt |

## Group 535: 1 functions - sched

`sched | body | test R,R  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATriggerPlaceState::SetState_View` | 236 | 1 | 1 | open | SimJP/SimJP.ATriggerPlaceStateView.txt |

## Group 536: 1 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  mov edi,ecx | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniRgrAttackState::StartCameraMove` | 238 | 19 | 2 | limited | SimJP/SimJP.AMiniRgrAttackStateModeState.txt |

## Group 537: 1 functions - calls

`calls | only the original: TGenericEmitter::Throw | only ours: AParkTime::Create`  
the original calls TGenericEmitter::Throw, ours does not; ours calls AParkTime::Create, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkTime::Deserialise` | 238 | 22 -Op? | 4 | limited | SimJP/SimJP.AParkTime.txt |

## Group 538: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  mov dword [R],N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACheatActivator::ProcessCheatCodeInput` | 239 | 3 | 3 | open | SimJP/SimJP.ACheatActivatorInput.txt |

## Group 539: 1 functions - source

`source | body | mov dword [addr],R  <>  mov R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkManager::DebugPlaceVisitors` | 239 | 1 | 1 | open | SimJP/SimJP.AParkManagerDebug.txt |

## Group 540: 1 functions - source

`source | body | lea R,[R+N]  <>  xor R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkeleton::CreateInstance` | 240 | 20 | 2 | limited | TRenderInterface/TRenderInterface.TAnimationCalls.txt |

## Group 541: 1 functions - source

`source | prologue | mov R,dword [addr]  <>  mov R,addr | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadPoint::DestroyAllAddonModels` | 240 | 6 | 4 | limited | SimJP/SimJP.ARoadPointAddons.txt |

## Group 542: 1 functions - source

`source | body | sar R,N  <>  fld dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::AveragePoint` | 243 | 9 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |

## Group 543: 1 functions - shrink-wrap

`shrink-wrap | prologue | mov esi,dword [esp+N]  <>  push ebx | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWallManager::ConvertEnumDirToVector` | 245 | 81 | 2 | limited | SimJP/SimJP.AWallManagerPosts.txt |

## Group 544: 1 functions - source

`source | body | lea R,[R+N]  <>  test R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AToshiAnimationSystem::DeInitialiseModel` | 246 | 2 | 2 | open | SimJP/SimJP.AToshiAnimationSystemModels.txt |

## Group 545: 1 functions - source

`source | body | lea R,[R+N]  <>  xor R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABuildPlacementState::PlaceThing` | 247 | 16 | 2 | limited | SimJP/SimJP.ABuildPlacementStatePlace.txt |

## Group 546: 1 functions - calls

`calls | only the original: FUN_0049c020, FUN_0049c060 | only ours: TPooledCString::Delete, TPCString::dtor (no known address)`  
the original calls FUN_0049c020, FUN_0049c060, ours does not; ours calls TPooledCString::Delete, TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitFactory::FindUnitType` | 250 | 19 | 1 | open | SimJP/SimJP.AUnitFactoryUnits.txt |

## Group 547: 1 functions - fp

`fp | body | fcom dword [addr]  <>  fst qword [R+N] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::RayVsCircle2D` | 252 | 8 | 3 | limited | TKernelInterface/TKernelInterface.TMath.txt |

## Group 548: 1 functions - shrink-wrap

`shrink-wrap | body | push ebx  <>  mov eax,dword [esp+N] | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkeletonInstance::UpdateTime` | 255 | 12 | 2 | limited | TRenderInterface/TRenderInterface.TAnimationCalls.txt |

## Group 549: 1 functions - calls

`calls | only the original: FUN_004e2f00 | only ours: AInteriorPath::DoesHaveAnimation, AInteriorPath::GetEndBuildingExitIndex, AInteriorPath::IsConnectedToLinkedBuilding`  
the original calls FUN_004e2f00, ours does not; ours calls AInteriorPath::DoesHaveAnimation, AInteriorPath::GetEndBuildingExitIndex, AInteriorPath::IsConnectedToLinkedBuilding, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AInteriorPath::Create` | 256 | 29 | 1 | open | SimJP/SimJP.AInteriorPathCreate.txt |

## Group 550: 1 functions - fp

`fp | body | fld dword [R]  <>  fld dword [R+N] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoPerception::Deserialise` | 257 | 5 -Op? | 1 | open | SimJP/SimJP.ADinoPerceptionCache.txt |

## Group 551: 1 functions - stack

`stack | body | mov byte [R],N  <>  mov byte [R+N],N | ours longer`  
same instruction, other stack slot - try reordering local declarations (slots follow declaration order)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::CanLatchTarget` | 258 | 29 | 1 | open | SimJP/SimJP.AActiveUnitScript.txt |

## Group 552: 1 functions - source

`source | body | fld dword [R]  <>  mov R,dword [R+N] | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::TransformPlane` | 259 | 12 | 3 | limited | TKernelInterface/TKernelInterface.TMatrix44Calls.txt |

## Group 553: 1 functions - sched

`sched | prologue | xor R,R  <>  mov R,dword [R+N] | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PPropertyReader::AddDefinitionBlock` | 261 | 4 | 2 | limited | PPropertyParser/PPropertyParser.PPropertyReader.txt |

## Group 554: 1 functions - sched

`sched | body | mov R,dword [R]  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATacMapState::InitCameraInfo` | 262 | 1 | 1 | open | SimJP/SimJP.ATacMapStateMisc.txt |

## Group 555: 1 functions - regalloc

`regalloc | body | cmp dl,byte [ebp+eax]  <>  cmp dl,byte [eax+ebp] | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParser::GetToken` | 262 | 0 | 2 | open | SimJP/SimJP.AParser.txt |

## Group 556: 1 functions - source

`source | body | mov R,dword [R+N]  <>  lea R,[R] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisSafariComponent::SpawnDeadJeepInFrontOfDepot` | 263 | 7 | 2 | limited | SimJP/SimJP.AVisSafariComponentSerialise.txt |

## Group 557: 1 functions - source

`source | body | mov dword [R],R  <>  mov R,dword [R] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUIDMap::Store` | 264 | 14 | 1 | open | SimJP/SimJP.AUIDMapBuckets.txt |

## Group 558: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov dword [R],N | same size`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TOrderTable::dtor` | 265 | 2 | 4 | limited | TRenderD3DInterface/TRenderD3DInterface.TOrderTableConstructor.txt |

## Group 559: 1 functions - fp

`fp | body | fstp qword [R+N]  <>  fstp xword [R+N] | ours longer`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniGameState::ProcessInput_UserDriveVehicle` | 269 | 7 | 2 | open | SimJP/SimJP.AMiniGameStateInput.txt |

## Group 560: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIStyle::GetComponentPreferredSize` | 271 | 10 | 1 | open | TGuiInterface/TGuiInterface.TGUIStyleComponents.txt |

## Group 561: 1 functions - sched

`sched | body | movsx R,word [R+N]  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBuilding::UnitExitBuilding` | 272 | 1 | 2 | limited | SimJP/SimJP.AUnitBuildingAccess.txt |

## Group 562: 1 functions - sched

`sched | body | mov R,dword [addr]  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFossilHuntDialog::OnUnlockGroundResponse` | 273 | 1 | 3 | limited | SimJP/SimJP.AFossilHuntDialogZoom.txt |

## Group 563: 1 functions - calls

`calls | only ours: TVector4::AsVector3`  
ours calls TVector4::AsVector3, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkeleton::GetBoneTransformLocal` | 274 | 10 | 1 | open | TRenderInterface/TRenderInterface.TAnimationCalls.txt |

## Group 564: 1 functions - calls

`calls | only the original: FUN_004f8b70, FUN_004f8bb0, FUN_004f8be0 | only ours: TLString::operator= (no known address), TPCString::dtor (no known address)`  
the original calls FUN_004f8b70, FUN_004f8bb0, FUN_004f8be0, ours does not; ours calls TLString::operator= (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisData::InitialiseNames` | 274 | 11 | 2 | open | SimJP/SimJP.AVisData.txt |

## Group 565: 1 functions - source

`source | body | mov dword [R+N],R  <>  jle label | ours longer`  
alike here, but 9 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUITableBox::FindItemAtPoint` | 276 | 9 | 1 | open | PGUICore/PGUICore.PGUITableBoxRows.txt |

## Group 566: 1 functions - source

`source | body | jmp label  <>  mov R,dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATerrainSelection::AddUIFootPrint` | 277 | 12 | 3 | limited | SimJP/SimJP.ATerrainSelectionCursor.txt |

## Group 567: 1 functions - sched

`sched | prologue | mov R,dword [addr]  <>  xor R,R | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkManager::DebugPlaceDinosaurs` | 277 | 2 | 1 | open | SimJP/SimJP.AParkManagerDebug.txt |

## Group 568: 1 functions - source

`source | body | mov R,dword [R+N]  <>  call dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::CreateResource` | 278 | 54 | 2 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 569: 1 functions - fp

`fp | body | fcompp  <>  fxch st(N) | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisViewingComponent::GetUserAestheticState` | 279 | 27 -Op? | 1 | open | SimJP/SimJP.AVisViewingComponentVisitors.txt |

## Group 570: 1 functions - source

`source | body | mov dword [R+N],N  <>  mov dword [R],N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIScreen::Paint` | 280 | 15 | 1 | open | TGuiInterface/TGuiInterface.TGUIScreenInput.txt |

## Group 571: 1 functions - source

`source | body | mov R,dword [addr]  <>  mov R,dword [R*N+addr] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitDinosaur::GetDiseaseName` | 281 | 3 | 2 | limited | SimJP/SimJP.AUnitDinosaurDialogs.txt |

## Group 572: 1 functions - source

`source | body | mov R,dword [R+N]  <>  movsx R,word [R+N] | same size`  
alike here, but 22 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TAnimation::UpdateTime` | 282 | 22 | 4 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 573: 1 functions - source

`source | body | push R  <>  lea R,[R+N] | ours shorter`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::FaceTargetLocator` | 282 | 2 | 2 | open | SimJP/SimJP.AActiveUnitScript.txt |

## Group 574: 1 functions - source

`source | body | test R,R  <>  mov R,dword [R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkManagerDialogState::ChangeDialog` | 284 | 8 | 2 | open | SimJP/SimJP.AParkManagerDialogStateChange.txt |

## Group 575: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov R,R | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIStyle::GetComponentPreferredSize` | 287 | 10 | 1 | open | TGuiInterface/TGuiInterface.TGUIStyleComponents.txt |

## Group 576: 1 functions - source

`source | body | mov dword [R],R  <>  xor R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoSummaryDialog::OnGotoAction` | 288 | 1 | 1 | open | SimJP/SimJP.ADinoSummaryDialogGoto.txt |

## Group 577: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  movzx R,word [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVertexBlockResource::Lock` | 290 | 5 | 1 | open | TRenderD3DInterface/TRenderD3DInterface.TD3DVertexBlockResourceCalls.txt |

## Group 578: 1 functions - sched

`sched | body | jmp label  <>  add R,N | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWidget::LayoutChildren` | 290 | 5 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidget.txt |

## Group 579: 1 functions - stack

`stack | body | mov dword [R+N],R  <>  mov dword [R+N],R | same size`  
same instruction, other stack slot - try reordering local declarations (slots follow declaration order)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAnimatableObjectType::AddAnimation` | 290 | 5 | 2 | open | SimJP/SimJP.AAnimatableObjectType.txt |

## Group 580: 1 functions - source

`source | body | mov R,R  <>  mov dword [R+N],addr | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMission::dtor` | 290 | 1 | 3 | limited | SimJP/SimJP.AMission.txt |

## Group 581: 1 functions - source

`source | body | mov R,R  <>  mov dword [R+N],N | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `APositionArrow::ctor` | 291 | 1 | 1 | open | SimJP/SimJP.APositionArrowConstructor.txt |

## Group 582: 1 functions - source

`source | epilogue | add R,N  <>  jmp label | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAirSteer::UpdateProxUnits` | 292 | 5 | 1 | open | SimJP/SimJP.AAirSteerAvoidance.txt |

## Group 583: 1 functions - sched

`sched | body | xor R,R  <>  mov R,addr | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ALoadSaveState::OnRemoval` | 295 | 5 | 3 | limited | SimJP/SimJP.ALoadSaveStateScreen.txt |

## Group 584: 1 functions - fp

`fp | body | fld dword [R+R*N+N]  <>  fcom dword [R+R*N+N] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkeletonSequenceBone::GetKeyPair` | 296 | 9 | 1 | open | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 585: 1 functions - sched

`sched | body | lea R,[R+N]  <>  lea R,[R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMission::ShowHint` | 296 | 21 | 1 | open | SimJP/SimJP.AMissionDialogs.txt |

## Group 586: 1 functions - calls

`calls | only the original: FUN_0067e380 | only ours: PGUITRTextureFactory::ResolveMaterials (no known address), TPCString::dtor (no known address)`  
the original calls FUN_0067e380, ours does not; ours calls PGUITRTextureFactory::ResolveMaterials (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGUISystem::LoadMain` | 297 | 4 | 1 | open | SimJP/SimJP.AGUISystemLoad.txt |

## Group 587: 1 functions - sched

`sched | body | shl R,N  <>  movzx R,byte [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainDecalSection::NoTesselate` | 299 | 1 | 2 | limited | TTerrainInterface/TTerrainInterface.TTerrainDecalNoTesselate.txt |

## Group 588: 1 functions - source

`source | body | mov R,dword [R+N]  <>  push R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::CreateResourceInPlace` | 299 | 25 | 2 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 589: 1 functions - source

`source | body | mov R,dword [addr]  <>  mov dword [R+N],N | same size`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitHelicopter::ctor` | 301 | 2 | 1 | open | SimJP/SimJP.AUnitHelicopterCalls.txt |

## Group 590: 1 functions - source

`source | body | mov R,byte [R+N]  <>  movzx R,byte [R+N] | ours shorter`  
alike here, but 1 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoInfo::PreCacheModel` | 301 | 1 | 1 | open | SimJP/SimJP.ADinoInfoSets.txt |

## Group 591: 1 functions - calls

`calls | only the original: FUN_00500760 | only ours: AEnclosureAnalyser::SetFlag, TPCString::dtor (no known address)`  
the original calls FUN_00500760, ours does not; ours calls AEnclosureAnalyser::SetFlag, TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisViewingComponent::Initialise` | 302 | 10 | 1 | open | SimJP/SimJP.AVisViewingComponentValues.txt |

## Group 592: 1 functions - calls

`calls | only ours: TGUIDisplayContext::DrawTextureSection`  
ours calls TGUIDisplayContext::DrawTextureSection, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIElement::PaintTextureSection` | 303 | 36 | 1 | open | TGuiInterface/TGuiInterface.TGUIElementPaintTexture.txt |

## Group 593: 1 functions - source

`source | body | or R,N  <>  or R,N | ours shorter`  
alike here, but 25 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATacMapState::SetMusterOrange` | 308 | 25 | 1 | open | SimJP/SimJP.ATacMapStateBorder.txt |

## Group 594: 1 functions - sched

`sched | body | jmp label  <>  movsx R,byte [R+N] | ours shorter`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisitorInterface::ChangeVisitorState` | 308 | 5 | 5 | limited | SimJP/SimJP.AVisitorInterfaceNeeds.txt |

## Group 595: 1 functions - source

`source | body | push N  <>  xor R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PPropertyWriter::Put` | 309 | 11 | 4 | limited | PPropertyParser/PPropertyParser.PPropertyWriter.txt |

## Group 596: 1 functions - source

`source | body | mov R,dword [addr]  <>  xor R,R | ours longer`  
alike here, but 13 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitSelection::GetUnitNearest` | 309 | 13 | 2 | limited | SimJP/SimJP.AUnitSelectionUnits.txt |

## Group 597: 1 functions - source

`source | body | xor R,R  <>  mov dword [R+N],N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABuildPlacementState::ctor` | 309 | 24 | 1 | open | SimJP/SimJP.ABuildPlacementStateConstructor.txt |

## Group 598: 1 functions - calls

`calls | only ours: PGUIMenuTreeItemStyle::dtor`  
ours calls PGUIMenuTreeItemStyle::dtor, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIMenuTree::dtor` | 311 | 5 | 9 | limited | PGUICore/PGUICore.PGUIMenuTree.txt |

## Group 599: 1 functions - calls

`calls | only the original: FUN_00594650, FUN_005946c0 | only ours: TLocalisedString::Delete, TPCString::dtor (no known address)`  
the original calls FUN_00594650, FUN_005946c0, ours does not; ours calls TLocalisedString::Delete, TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFossilHuntGround::dtor` | 311 | 11 | 3 | open | SimJP/SimJP.AFossilHuntGroundConstructor.txt |

## Group 600: 1 functions - source

`source | body | add R,N  <>  jmp label | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADemolishState::DeinitializeSelection` | 312 | 8 | 1 | open | SimJP/SimJP.ADemolishStateSelection.txt |

## Group 601: 1 functions - sched

`sched | body | mov R,dword [R]  <>  xor R,R | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMaterialLibrary::LoadSkinMaterial` | 314 | 7 | 1 | limited | TRenderInterface/TRenderInterface.TMaterialLibrary.txt |

## Group 602: 1 functions - source

`source | body | mov dword [R+N],R  <>  lea R,[R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASafariNetwork::ctor` | 314 | 9 | 1 | open | SimJP/SimJP.ASafariNetworkConstructor.txt |

## Group 603: 1 functions - source

`source | body | mov dword [R],R  <>  lea R,[R+N] | same size`  
alike here, but 1 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AToshiAnimationSystem::DestroyAllModels` | 314 | 1 | 3 | open | SimJP/SimJP.AToshiAnimationSystemModels.txt |

## Group 604: 1 functions - sched

`sched | body | mov dword [R+N],R  <>  mov R,addr | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeDistribution::GetVariable` | 315 | 3 | 2 | limited | SimJP/SimJP.ATreeDistribution.txt |

## Group 605: 1 functions - source

`source | body | mov dword [R+R*N+N],R  <>  mov dword [R+R*N+N],R | ours shorter`  
alike here, but 15 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TClass::FindCommonBaseClass` | 316 | 15 | 2 | limited | TKernelInterface/TKernelInterface.TKernelClassIsA.txt |

## Group 606: 1 functions - source

`source | body | xor R,R  <>  jne label | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWidget::Paint` | 317 | 16 | 2 | limited | TGuiInterface/TGuiInterface.TGUIWidgetTree.txt |

## Group 607: 1 functions - source

`source | prologue | mov dword [R+N],N  <>  fld dword [R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainShaderHAL::CreateUVBlurOffsets` | 325 | 38 | 1 | open | TTerrainShaderD3D/TTerrainShaderD3D.TTerrainShaderHALOffsets.txt |

## Group 608: 1 functions - source

`source | body | lea R,[R+N]  <>  fld dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADialogCycleField::Connect` | 326 | 15 | 1 | open | SimJP/SimJP.ADialogCycleFieldInput.txt |

## Group 609: 1 functions - source

`source | body | jmp label  <>  pop R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAmbientSoundManager::Init2DSounds` | 327 | 24 | 2 | open | SimJP/SimJP.AAmbientSoundManagerSounds.txt |

## Group 610: 1 functions - calls

`calls | only the original: PGUIPropertyValueFactory::ctor | only ours: ??_7PGUIPropertyValueFactory@@6B@, TObject::ctor`  
the original calls PGUIPropertyValueFactory::ctor, ours does not; ours calls ??_7PGUIPropertyValueFactory@@6B@, TObject::ctor, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADNAInventoryDialog::MakeListItem` | 330 | 8 | 3 | open | SimJP/SimJP.ADNAInventoryDialogMakeItem.txt |

## Group 611: 1 functions - source

`source | body | movsx R,word [R+N]  <>  mov dword [R+N],R | ours shorter`  
alike here, but 12 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMenuState::OnActivate` | 330 | 12 | 1 | open | SimJP/SimJP.AMenuState.txt |

## Group 612: 1 functions - stack

`stack | body | lea R,[R+N]  <>  lea R,[R] | same size`  
same instruction, other stack slot - try reordering local declarations (slots follow declaration order)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASteerKinematicsSimple2D::Create` | 330 | 6 | 1 | open | SimJP/SimJP.ASteerKinematicsSimple2D.txt |

## Group 613: 1 functions - sched

`sched | body | add R,R  <>  mov R,dword [addr] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVertexBlockResource::CreateHAL` | 334 | 2 | 2 | limited | TRenderD3DInterface/TRenderD3DInterface.TD3DVertexBlockResourceCalls.txt |

## Group 614: 1 functions - source

`source | prologue | fld dword [R+N]  <>  fld dword [R] | ours longer`  
alike here, but 57 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::MatToQuat` | 336 | 57 | 3 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 615: 1 functions - source

`source | body | mov R,dword [R]  <>  add R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIFrameComponent::CalculateDimensions` | 336 | 6 | 2 | limited | TGuiInterface/TGuiInterface.TGUIFrameComponent.txt |

## Group 616: 1 functions - source

`source | body | xor R,R  <>  cmp R,N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `??OTProfiler@Toshi@@AAE_NAAV01@@Z` | 339 | 25 | 1 | open | TKernelInterface/TKernelInterface.TProfilerCompare.txt |

## Group 617: 1 functions - calls

`calls | only ours: ARoadPoint::GetFlag`  
ours calls ARoadPoint::GetFlag, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARoadPoint::BuildDecals` | 339 | 22 | 2 | open | SimJP/SimJP.ARoadPoint.txt |

## Group 618: 1 functions - source

`source | body | lea R,[R]  <>  mov R,dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIDiscMenuDialog::UpdatePosition` | 340 | 20 | 1 | open | PGUICore/PGUICore.PGUIDiscMenuDialogSelection.txt |

## Group 619: 1 functions - calls

`calls | only the original: TDImpMaterial::dtor, TSkeleton::dtor, TSkinMesh::dtor | only ours: TBone::dtor, TDImpMaterial::DeleteResources, TSkeleton::DeleteResources, TSkinMesh::DeleteResources, TSubMesh::DeleteResources`  
the original calls TDImpMaterial::dtor, TSkeleton::dtor, TSkinMesh::dtor, ours does not; ours calls TBone::dtor, TDImpMaterial::DeleteResources, TSkeleton::DeleteResources, TSkinMesh::DeleteResources, TSubMesh::DeleteResources, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TDImp::dtor` | 342 | 57 | 8 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 620: 1 functions - calls

`calls | only the original: AParam::dtor, tfree | only ours: AFSMState::vector-deleting-dtor (no known address), Var::vector-deleting-dtor (no known address)`  
the original calls AParam::dtor, tfree, ours does not; ours calls AFSMState::vector-deleting-dtor (no known address), Var::vector-deleting-dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFSM::dtor` | 343 | 44 | 3 | limited | SimJP/SimJP.AActiveUnit.txt |

## Group 621: 1 functions - calls

`calls | only the original: FUN_006a6690, tfree | only ours: AMissionFSMState::vector-deleting-dtor (no known address), TPCString::dtor (no known address)`  
the original calls FUN_006a6690, tfree, ours does not; ours calls AMissionFSMState::vector-deleting-dtor (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMissionFSM::dtor` | 343 | 40 | 3 | limited | SimJP/SimJP.ABuildPlacementStateConstructor.txt |

## Group 622: 1 functions - sched

`sched | body | mov R,dword [addr]  <>  mov byte [R+N],R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATurretComponent::ctor` | 346 | 2 | 1 | open | SimJP/SimJP.ATurretComponentSave.txt |

## Group 623: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov dword [R],N | ours shorter`  
alike here, but 11 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBehaviour::dtor` | 347 | 11 | 4 | limited | SimJP/SimJP.AUnitBehaviour.txt |

## Group 624: 1 functions - calls

`calls | only the original: FUN_1000ea70, FUN_1000eaa0 | only ours: TLocalisedString::Delete, TPCString::dtor (no known address)`  
the original calls FUN_1000ea70, FUN_1000eaa0, ours does not; ours calls TLocalisedString::Delete, TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBalloon::InsertOrders` | 352 | 44 | 2 | limited | Units/Units.AUnitBalloonOrders.txt |

## Group 625: 1 functions - calls

`calls | only the original: TSpriteShaderHAL::GetVertexShaderHandle`  
the original calls TSpriteShaderHAL::GetVertexShaderHandle, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSpriteShaderHAL::Flush` | 356 | 3 | 1 | open | TSpriteShaderD3D/TSpriteShaderD3D.TSpriteShaderHAL.txt |

## Group 626: 1 functions - shrink-wrap

`shrink-wrap | prologue | mov eax,dword [esp+N]  <>  push ebx | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitIcons::RemoveIcon` | 357 | 23 | 1 | open | SimJP/SimJP.AUnitIconsFind.txt |

## Group 627: 1 functions - regalloc

`regalloc | body | xor edx,edx  <>  xor eax,eax | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBuilding::Serialise` | 357 | 0 | 1 | open | SimJP/SimJP.AUnitBuildingAccess.txt |

## Group 628: 1 functions - source

`source | body | lea R,[R+N]  <>  add R,N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIMenuBar::UpdateMenu` | 359 | 10 | 1 | open | PGUICore/PGUICore.PGUIMenuBarButtons.txt |

## Group 629: 1 functions - calls

`calls | only the original: FUN_100176f0, FUN_100177a0, FUN_100177d0, TFreeList::Delete, TLocalisedString::dtor | only ours: ??_E?$TMap_TPair@HPAVTLocalisedString@Toshi@@U?$TComparator@H@2@@Toshi@@QAEPAXI@Z (no known address), ??_E?$TMap_TPair@VTPCString@Toshi@@PAVTLocaleInfo@2@UComparator@12@@Toshi@@QAEPAXI@Z (no known address), ??_E?$TMap_TPair@VTPCString@Toshi@@PAVTLocalisedString@2@UComparator@12@@Toshi@@QAEPAXI@Z (no known address)`  
the original calls FUN_100176f0, FUN_100177a0, FUN_100177d0, TFreeList::Delete, TLocalisedString::dtor, ours does not; ours calls ??_E?$TMap_TPair@HPAVTLocalisedString@Toshi@@U?$TComparator@H@2@@Toshi@@QAEPAXI@Z (no known address), ??_E?$TMap_TPair@VTPCString@Toshi@@PAVTLocaleInfo@2@UComparator@12@@Toshi@@QAEPAXI@Z (no known address), ??_E?$TMap_TPair@VTPCString@Toshi@@PAVTLocalisedString@2@UComparator@12@@Toshi@@QAEPAXI@Z (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TLocale::dtor` | 359 | 82 | 1 | open | TKernelInterface/TKernelInterface.TLString.txt |

## Group 630: 1 functions - calls

`calls | only the original: FUN_00662660, FUN_00662820, tfree | only ours: AParamNamedTypeArray::ClearArray, ?FindSorted@?$TSortedArray@PAVAParamNamedType@@UComparator@1@@Toshi@@QAE?AVIterator@?$TArray@PAVAParamNamedType@@@2@ABQAVAParamNamedType@@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVAParamNamedType@@@Toshi@@QAEXHH@Z (no known address)`  
the original calls FUN_00662660, FUN_00662820, tfree, ours does not; ours calls AParamNamedTypeArray::ClearArray, ?FindSorted@?$TSortedArray@PAVAParamNamedType@@UComparator@1@@Toshi@@QAE?AVIterator@?$TArray@PAVAParamNamedType@@@2@ABQAVAParamNamedType@@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVAParamNamedType@@@Toshi@@QAEXHH@Z (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParamNamedTypeArray::CopyArray` | 359 | 93 | 2 | limited | SimJP/SimJP.AParamNamedTypeArray.txt |

## Group 631: 1 functions - source

`source | body | jmp label  <>  mov dword [R+N],R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIVerticalSplit::Layout` | 361 | 24 | 2 | limited | PGUICore/PGUICore.PGUIVerticalSplitLayout.txt |

## Group 632: 1 functions - source

`source | body | test R,N  <>  test R,N | ours longer`  
alike here, but 54 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUISliderBar::OnPointerMove` | 364 | 54 | 1 | open | PGUICore/PGUICore.PGUISliderBar.txt |

## Group 633: 1 functions - calls

`calls | only the original: FUN_10015950, FUN_10015ae0, FUN_100192a0 | only ours: TGUIStyleParameterInfo::ctor, TGUIStyleParameterInfo::operator=, TGUIStyleParameterInfo::vector-deleting-dtor (no known address)`  
the original calls FUN_10015950, FUN_10015ae0, FUN_100192a0, ours does not; ours calls TGUIStyleParameterInfo::ctor, TGUIStyleParameterInfo::operator=, TGUIStyleParameterInfo::vector-deleting-dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIStyle::SetParameterCount` | 366 | 5 | 1 | open | TGuiInterface/TGuiInterface.TGUIStyleSetParameterCount.txt |

## Group 634: 1 functions - source

`source | body | movzx R,word [R+N]  <>  movzx R,word [R+N] | ours shorter`  
alike here, but 8 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMinimap::CreateTexture` | 366 | 8 | 1 | open | SimJP/SimJP.AMinimapCreateTexture.txt |

## Group 635: 1 functions - branch

`branch | body | jae label  <>  jbe label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `HGetPrivateProfileString` | 367 | 1 | 1 | open | SimJP/SimJP.HGetPrivateProfileString.txt |

## Group 636: 1 functions - calls

`calls | only the original: FUN_00482b50, FUN_00482c30 | only ours: ASaveData::GetValue, TLString::dtor (no known address), TPCString::dtor (no known address)`  
the original calls FUN_00482b50, FUN_00482c30, ours does not; ours calls ASaveData::GetValue, TLString::dtor (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASaveData::GetValue` | 369 | 14 | 2 | limited | SimJP/SimJP.ASaveDataStrings.txt |

## Group 637: 1 functions - source

`source | body | mov dword [R+N],N  <>  mov R,addr | ours longer`  
alike here, but 36 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AToshiAnimationSystem::LoadModel` | 369 | 36 | 1 | open | SimJP/SimJP.AToshiAnimationSystemModels.txt |

## Group 638: 1 functions - regalloc

`regalloc | body | mov eax,dword [ADDR]  <>  mov esi,dword [ADDR] | ours shorter`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderD3DInterface::LoadShaders` | 371 | 0 | 2 | open | TRenderD3DInterface/TRenderD3DInterface.TRenderD3DInterfaceDevice.txt |

## Group 639: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov dword [R+N],N | same size`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkInfo::dtor` | 375 | 2 | 3 | limited | SimJP/SimJP.AParkInfoDestructor.txt |

## Group 640: 1 functions - source

`source | body | dec R  <>  lea R,[R-N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWidget::FindCommonAncestor` | 376 | 8 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetTree.txt |

## Group 641: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  movsx R,byte [R+R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AInteriorPath::AcquireNextPath` | 378 | 2 | 1 | open | SimJP/SimJP.AInteriorPathCreate.txt |

## Group 642: 1 functions - stack

`stack | body | mov byte [R+N],N  <>  mov byte [R+N],N | same size`  
same instruction, other stack slot - try reordering local declarations (slots follow declaration order)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMission::ShowPhotoAlbumDialog` | 381 | 4 | 1 | open | SimJP/SimJP.AMissionDialogs.txt |

## Group 643: 1 functions - calls

`calls | only the original: FUN_0052e7c0, FUN_0052e800 | only ours: TLocalisedString::Delete, TLString::dtor (no known address)`  
the original calls FUN_0052e7c0, FUN_0052e800, ours does not; ours calls TLocalisedString::Delete, TLString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABuildPlacementState::OnInsertion` | 382 | 43 | 1 | open | SimJP/SimJP.ABuildPlacementStateConstructor.txt |

## Group 644: 1 functions - source

`source | body | cmp R,R  <>  mov R,R | same size`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParticleSystem::StopOwnedParticles` | 382 | 2 | 2 | open | SimJP/SimJP.AParticleSystemStop.txt |

## Group 645: 1 functions - calls

`calls | only ours: TGUIDisplayContext::GetCurrentTime`  
ours calls TGUIDisplayContext::GetCurrentTime, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUITRDisplayContext::Imp_DrawTextureSection` | 384 | 64 | 1 | open | PGUIRenderer/PGUIRenderer.PGUITRDisplayContextDraw.txt |

## Group 646: 1 functions - source

`source | body | cmp R,R  <>  shr R,N | same size`  
alike here, but 17 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrain::PlaceRegion` | 384 | 17 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPTerrain.txt |

## Group 647: 1 functions - source

`source | body | mov R,N  <>  mov R,N | ours longer`  
alike here, but 89 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBehaviourMgr::LoadBehaviour` | 390 | 89 | 4 | limited | SimJP/SimJP.AUnitBehaviourMgrLoad.txt |

## Group 648: 1 functions - sched

`sched | body | mov R,dword [R+N]  <>  mov R,N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightField::ctor` | 393 | 5 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightField.txt |

## Group 649: 1 functions - branch

`branch | body | jae label  <>  jb label | ours longer`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TQuaternion::SetVectorDirection` | 394 | 16 | 1 | open | TKernelInterface/TKernelInterface.TQuaternionDirection.txt |

## Group 650: 1 functions - source

`source | body | test R,R  <>  mov dword [R],N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TLocale::AddLocale` | 395 | 2 | 1 | open | TKernelInterface/TKernelInterface.TLocale.txt |

## Group 651: 1 functions - source

`source | body | mov dword [R+N],R  <>  mov R,dword [addr] | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitTornado::ctor` | 398 | 4 | 1 | open | Units/Units.AUnitTornado.txt |

## Group 652: 1 functions - source

`source | body | mov byte [R+N],R  <>  mov byte [R+N],R | ours longer`  
alike here, but 12 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AHatcheryComponent::ChangeNumberDemanded` | 400 | 12 | 1 | open | SimJP/SimJP.AHatcheryComponentDemand.txt |

## Group 653: 1 functions - branch

`branch | body | jge label  <>  jle label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAuxAestheticComponent::Initialise` | 401 | 1 | 1 | open | SimJP/SimJP.AAuxAestheticComponentInitialise.txt |

## Group 654: 1 functions - sched

`sched | body | lea R,[R+R+N]  <>  xor R,R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AToshiAnimationSystem::SetupLocators` | 401 | 1 | 1 | open | SimJP/SimJP.AToshiAnimationSystemModels.txt |

## Group 655: 1 functions - branch

`branch | body | jb label  <>  jae label | same size`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkStatistics::TimeUpdate` | 402 | 2 | 1 | open | SimJP/SimJP.AParkStatisticsUpdate.txt |

## Group 656: 1 functions - sched

`sched | body | mov dword [R+N],R  <>  jmp label | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParam::MakeValue` | 402 | 6 | 1 | open | SimJP/SimJP.AParam.txt |

## Group 657: 1 functions - calls

`calls | only the original: AFrontEndNewGameState::GenerateTerrain | only ours: ASimJPTerrainPreview::GenerateTerrain`  
the original calls AFrontEndNewGameState::GenerateTerrain, ours does not; ours calls ASimJPTerrainPreview::GenerateTerrain, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFrontEndNewGameState::ProcessCommand` | 404 | 6 | 2 | open | SimJP/SimJP.AFrontEndNewGameState.txt |

## Group 658: 1 functions - source

`source | body | mov R,N  <>  mov R,dword [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AHeadOfficeDialogState::ProcessCommand` | 404 | 43 | 1 | open | SimJP/SimJP.AHeadOfficeDialogStateMisc.txt |

## Group 659: 1 functions - calls

`calls | only ours: ASteer::Command_SetTargetUnit`  
ours calls ASteer::Command_SetTargetUnit, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::SeekTarget` | 410 | 57 | 2 | limited | SimJP/SimJP.AActiveUnit.txt |

## Group 660: 1 functions - sched

`sched | body | mov R,dword [R]  <>  mov R,byte [R+N] | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWindowsVideoOptionsDialog::OnAction` | 413 | 4 | 1 | open | SimJP/SimJP.AWindowsVideoOptionsDialogButtons.txt |

## Group 661: 1 functions - regalloc

`regalloc | body | test ebx,ebx  <>  test ebp,ebp | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniRgrAttackState::ProcessInput_UserDriveVehicle` | 415 | 0 | 2 | limited | SimJP/SimJP.AMiniRgrAttackStateDrive.txt |

## Group 662: 1 functions - calls

`calls | only the original: FUN_005cb620 | only ours: TLocalisedString::Delete`  
the original calls FUN_005cb620, ours does not; ours calls TLocalisedString::Delete, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkInfo::SendInitialMail` | 417 | 10 | 2 | open | SimJP/SimJP.AParkInfoCalls.txt |

## Group 663: 1 functions - calls

`calls | only the original: AHeadOfficePerformanceDialog::SetPanel, FUN_005aae30, FUN_005aae70 | only ours: TPCString::dtor (no known address), TPCString::operator= (no known address)`  
the original calls AHeadOfficePerformanceDialog::SetPanel, FUN_005aae30, FUN_005aae70, ours does not; ours calls TPCString::dtor (no known address), TPCString::operator= (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AHeadOfficePerformanceDialog::OnActivate` | 419 | 3 | 2 | limited | SimJP/SimJP.AHeadOfficePerformanceDialog.txt |

## Group 664: 1 functions - source

`source | body | mov R,R  <>  call addr | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASafariLayingState::dtor` | 423 | 2 | 4 | limited | SimJP/SimJP.AStateDestructors.txt |

## Group 665: 1 functions - calls

`calls | only the original: FUN_0062a690, FUN_0062a6b0 | only ours: tfree, AGateNode::vector-deleting-dtor (no known address)`  
the original calls FUN_0062a690, FUN_0062a6b0, ours does not; ours calls tfree, AGateNode::vector-deleting-dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASafariPath::dtor` | 423 | 8 | 3 | limited | SimJP/SimJP.ASafariPathDestructor.txt |

## Group 666: 1 functions - source

`source | body | lea R,[R+R+N]  <>  lea R,[R+R] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoList::HaveCreatedDinosaur` | 426 | 24 | 2 | open | SimJP/SimJP.ADinoListCreated.txt |

## Group 667: 1 functions - source

`source | body | lea R,[R]  <>  lea R,[R+N] | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniSafariState::ProcessRescueCommand` | 431 | 9 | 2 | open | SimJP/SimJP.AMiniSafariStateRescue.txt |

## Group 668: 1 functions - source

`source | body | mov R,dword [R]  <>  mov dword [R],N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TLocale::Insert` | 432 | 2 | 1 | open | TKernelInterface/TKernelInterface.TLocale.txt |

## Group 669: 1 functions - source

`source | body | add R,N  <>  lea R,[R+N] | ours shorter`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitManager::PreloadUnit` | 433 | 3 | 2 | limited | SimJP/SimJP.AUnitManagerPreload.txt |

## Group 670: 1 functions - calls

`calls | only the original: FUN_00517550, FUN_00517590, FUN_005175c0, FUN_00517600, FUN_005177a0, FUN_00517950, FUN_00517b70, FUN_00517db0, FUN_00517fb0, FUN_005181f0 | only ours: TLocalisedString::Delete, TPooledCString::Delete, ?FindSorted@?$TSortedArray@V?$TMap_TPair@HVTLString@Toshi@@U?$TComparator@H@2@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@HVTLString@Toshi@@U?$TComparator@H@2@@Toshi@@@2@ABV?$TMap_TPair@HVTLString@Toshi@@U?$TComparator@H@2@@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@V?$TMap_TPair@HVTPCString@Toshi@@U?$TComparator@H@2@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@HVTPCString@Toshi@@U?$TComparator@H@2@@Toshi@@@2@ABV?$TMap_TPair@HVTPCString@Toshi@@U?$TComparator@H@2@@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@V?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@Toshi@@@2@ABV?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@2@AA_N@Z (no known address), ?InsertAt@?$TArray@V?$TMap_TPair@HVTLString@Toshi@@U?$TComparator@H@2@@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@V?$TMap_TPair@HVTPCString@Toshi@@U?$TComparator@H@2@@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@V?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@Toshi@@@Toshi@@QAEXHH@Z (no known address), TPCString::dtor (no known address)`  
the original calls FUN_00517550, FUN_00517590, FUN_005175c0, FUN_00517600, FUN_005177a0, FUN_00517950, FUN_00517b70, FUN_00517db0, FUN_00517fb0, FUN_005181f0, ours does not; ours calls TLocalisedString::Delete, TPooledCString::Delete, ?FindSorted@?$TSortedArray@V?$TMap_TPair@HVTLString@Toshi@@U?$TComparator@H@2@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@HVTLString@Toshi@@U?$TComparator@H@2@@Toshi@@@2@ABV?$TMap_TPair@HVTLString@Toshi@@U?$TComparator@H@2@@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@V?$TMap_TPair@HVTPCString@Toshi@@U?$TComparator@H@2@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@HVTPCString@Toshi@@U?$TComparator@H@2@@Toshi@@@2@ABV?$TMap_TPair@HVTPCString@Toshi@@U?$TComparator@H@2@@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@V?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@Toshi@@V12@@Toshi@@QAE?AVIterator@?$TArray@V?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@Toshi@@@2@ABV?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@2@AA_N@Z (no known address), ?InsertAt@?$TArray@V?$TMap_TPair@HVTLString@Toshi@@U?$TComparator@H@2@@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@V?$TMap_TPair@HVTPCString@Toshi@@U?$TComparator@H@2@@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@V?$TMap_TPair@VTPCString@Toshi@@HUComparator@12@@Toshi@@@Toshi@@QAEXHH@Z (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AInputMap::AddInputName` | 433 | 80 | 1 | open | SimJP/SimJP.AInputMap.txt |

## Group 671: 1 functions - source

`source | body | mov R,dword [R+R*N+N]  <>  mov R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGameDialog::Create` | 435 | 8 | 3 | limited | SimJP/SimJP.AGameDialogFields.txt |

## Group 672: 1 functions - stack

`stack | body | fld qword [R+N]  <>  fld qword [R+N] | same size`  
same instruction, other stack slot - try reordering local declarations (slots follow declaration order)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::SphereIntersectionDynamic` | 436 | 2 | 2 | open | TKernelInterface/TKernelInterface.TMathDynamic.txt |

## Group 673: 1 functions - sched

`sched | body | movsx R,word [R+N]  <>  mov R,dword [R] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIFontGlyph::Serialise` | 439 | 5 | 1 | open | TGuiInterface/TGuiInterface.TGUIFontGlyph.txt |

## Group 674: 1 functions - source

`source | body | mov R,R  <>  push N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitTerritory::dtor` | 439 | 15 | 3 | limited | SimJP/SimJP.AUnitTerritoryDestructor.txt |

## Group 675: 1 functions - source

`source | body | mov R,dword [R+N]  <>  je label | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainShaderHAL::CreateTerrainTextureRenderTargets` | 441 | 7 | 1 | open | TTerrainShaderD3D/TTerrainShaderD3D.TTerrainShaderHALTextures.txt |

## Group 676: 1 functions - shrink-wrap

`shrink-wrap | body | mov esi,ebx  <>  push edi | ours longer`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFossilHuntGround::Serialise` | 449 | 2 | 1 | open | SimJP/SimJP.AFossilHuntGround.txt |

## Group 677: 1 functions - source

`source | body | mov R,N  <>  mov R,N | same size`  
alike here, but 1 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AResearchManager::ctor` | 451 | 1 | 1 | open | SimJP/SimJP.AResearchManagerConstructor.txt |

## Group 678: 1 functions - source

`source | body | mov byte [R+N],R  <>  mov byte [R+N],R | same size`  
alike here, but 12 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParser::GetTokenNumber` | 461 | 12 | 1 | open | SimJP/SimJP.AParser.txt |

## Group 679: 1 functions - source

`source | body | mov dword [R],R  <>  cmp R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParam::operator=` | 463 | 78 | 3 | limited | SimJP/SimJP.AParam.txt |

## Group 680: 1 functions - source

`source | body | cmp R,N  <>  cmp R,dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrain::IsBuildingInRegion` | 467 | 20 | 2 | open | SimJPTerrain/SimJPTerrain.ASimJPTerrainRegions.txt |

## Group 681: 1 functions - calls

`calls | only ours: PGUIVerticalSplit::GetLeftWidget, PGUIVerticalSplit::GetRightWidget`  
ours calls PGUIVerticalSplit::GetLeftWidget, PGUIVerticalSplit::GetRightWidget, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIVerticalSplit::Pack` | 470 | 26 | 1 | open | PGUICore/PGUICore.PGUIVerticalSplit.txt |

## Group 682: 1 functions - source

`source | body | mov dword [addr],N  <>  mov dword [addr],N | ours longer`  
alike here, but 11 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainInterface::SetLODDetail` | 471 | 11 | 1 | open | TTerrainInterface/TTerrainInterface.TTerrainInterfaceSetLOD.txt |

## Group 683: 1 functions - source

`source | body | jmp label  <>  mov byte [R+N],R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AHeadOfficeDialogState::SetDialog` | 473 | 6 | 2 | open | SimJP/SimJP.AHeadOfficeDialogStateMisc.txt |

## Group 684: 1 functions - calls

`calls | only ours: PGUIHorizontalSplit::GetBottomWidget, PGUIHorizontalSplit::GetTopWidget`  
ours calls PGUIHorizontalSplit::GetBottomWidget, PGUIHorizontalSplit::GetTopWidget, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIHorizontalSplit::Pack` | 474 | 26 | 1 | open | PGUICore/PGUICore.PGUIHorizontalSplit.txt |

## Group 685: 1 functions - source

`source | body | cmp R,N  <>  lea R,[R-N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniRgrAttackState::NumPossibleTargets` | 478 | 32 | 1 | open | SimJP/SimJP.AMiniRgrAttackStateModes.txt |

## Group 686: 1 functions - calls

`calls | only the original: FUN_10021540 | only ours: ?SetCapacity@?$TArray@V?$TMap_TPair@PBDPAVTPooledCString@Toshi@@UComparator@TCStringPool@2@@Toshi@@@Toshi@@QAEXH@Z (no known address), operator new (no known address)`  
the original calls FUN_10021540, ours does not; ours calls ?SetCapacity@?$TArray@V?$TMap_TPair@PBDPAVTPooledCString@Toshi@@UComparator@TCStringPool@2@@Toshi@@@Toshi@@QAEXH@Z (no known address), operator new (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TCStringPool::ReadFile` | 482 | 54 | 2 | open | TKernelInterface/TKernelInterface.TCStringPoolFile.txt |

## Group 687: 1 functions - source

`source | body | mov R,N  <>  mov dword [R+N],N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACamera::ctor` | 482 | 10 | 1 | open | SimJP/SimJP.ACameraMisc.txt |

## Group 688: 1 functions - stack

`stack | body | mov R,dword [R+N]  <>  mov R,dword [R+N] | ours shorter`  
same instruction, other stack slot - try reordering local declarations (slots follow declaration order)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAmbientSoundManager::LoadWeatherSubGroup` | 482 | 31 | 1 | open | SimJP/SimJP.AAmbientSoundManagerSounds.txt |

## Group 689: 1 functions - source

`source | body | jmp label  <>  add R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASteerManager::SaveRegionsAsPPM` | 486 | 13 | 2 | open | SimJP/SimJP.ASteerManagerPaths.txt |

## Group 690: 1 functions - fp

`fp | body | fcom dword [addr]  <>  fld dword [addr] | ours shorter`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightField::GetDirection` | 487 | 32 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldDirection.txt |

## Group 691: 1 functions - shrink-wrap

`shrink-wrap | prologue | push esi  <>  sub esp,N | same size`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AEnvironmentManager::Create` | 488 | 10 | 1 | open | SimJP/SimJP.AEnvironmentManagerCreate.txt |

## Group 692: 1 functions - source

`source | body | mov R,R  <>  fld dword [R+N] | ours shorter`  
alike here, but 29 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TKeySequence::GenerateCloseKey` | 491 | 29 | 5 | limited | TRenderInterface/TRenderInterface.TDBase.txt |

## Group 693: 1 functions - calls

`calls | only the original: FUN_00482c30 | only ours: ASaveData::PutValue, TPCString::dtor (no known address)`  
the original calls FUN_00482c30, ours does not; ours calls ASaveData::PutValue, TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASaveData::PutValue` | 491 | 45 | 2 | limited | SimJP/SimJP.ASaveDataStrings.txt |

## Group 694: 1 functions - source

`source | body | push R  <>  test R,R | same size`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAnimatableObject::dtor` | 502 | 4 | 4 | limited | SimJP/SimJP.AAnimatableObjectStates.txt |

## Group 695: 1 functions - fp

`fp | body | fxch st(N)  <>  fld st(N) | same size`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainDecal::ctor` | 516 | 14 | 1 | open | TTerrainInterface/TTerrainInterface.TTerrainDecalConstructors.txt |

## Group 696: 1 functions - source

`source | body | call dword [R+N]  <>  call dword [R+N] | ours shorter`  
alike here, but 33 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AOptionLogic::EnumerateModes` | 518 | 33 | 2 | open | SimJP/SimJP.AOptionLogicEnumerateModes.txt |

## Group 697: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIListBox::SizeToFit` | 525 | 50 | 1 | open | PGUICore/PGUICore.PGUIListBoxLayout.txt |

## Group 698: 1 functions - source

`source | body | sar R,N  <>  xor R,R | same size`  
alike here, but 45 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::HeightBasedSmooth` | 527 | 45 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |

## Group 699: 1 functions - source

`source | body | sar R,N  <>  sar R,N | ours longer`  
alike here, but 3 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADemolishState::ctor` | 529 | 3 | 1 | open | SimJP/SimJP.ADemolishStateConstructor.txt |

## Group 700: 1 functions - source

`source | body | mov R,dword [addr]  <>  mov dword [R+N],R | ours shorter`  
alike here, but 9 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASafariSteer::ctor` | 529 | 9 | 1 | open | SimJP/SimJP.ASafariSteerConstructor.txt |

## Group 701: 1 functions - sched

`sched | body | mov R,dword [R]  <>  mov R,R | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AOptionLogic::LoadOptions` | 538 | 27 | 2 | limited | SimJP/SimJP.AOptionLogic.txt |

## Group 702: 1 functions - calls

`calls | only the original: tfree | only ours: AWallUnitNode::vector-deleting-dtor (no known address)`  
the original calls tfree, ours does not; ours calls AWallUnitNode::vector-deleting-dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWallManager::Destroy` | 539 | 20 | 1 | open | SimJP/SimJP.AWallManagerDestroy.txt |

## Group 703: 1 functions - source

`source | body | xor R,R  <>  mov R,dword [R] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIElement::Paint` | 543 | 3 | 2 | open | TGuiInterface/TGuiInterface.TGUIElementPaint.txt |

## Group 704: 1 functions - regalloc

`regalloc | body | mov eax,dword [ADDR]  <>  mov edx,dword [ADDR] | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisBalloonComponent::PurchaseBalloon` | 550 | 0 | 1 | open | SimJP/SimJP.AVisBalloonComponentPurchase.txt |

## Group 705: 1 functions - source

`source | body | movzx R,R  <>  mov R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ALiftAnimation::Create` | 552 | 26 | 1 | open | SimJP/SimJP.ALiftAnimationCreate.txt |

## Group 706: 1 functions - source

`source | body | mov dword [addr],R  <>  mov R,dword [addr] | ours shorter`  
alike here, but 17 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFadeDist::LoadFadeData` | 558 | 17 | 1 | open | SimJP/SimJP.AFadeDistLoad.txt |

## Group 707: 1 functions - source

`source | body | jmp label  <>  test R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACreatureSteer::BresCheckConnected` | 561 | 15 | 1 | open | SimJP/SimJP.ACreatureSteerConnected.txt |

## Group 708: 1 functions - source

`source | body | jmp label  <>  lea R,[R] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AStartMenuState::DoMenuCommand` | 565 | 12 | 1 | open | SimJP/SimJP.AStartMenuStateCommand.txt |

## Group 709: 1 functions - source

`source | body | mov byte [R+N],R  <>  mov byte [R],R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniGameController::CreateMiniGame` | 566 | 39 | 1 | open | SimJP/SimJP.AMiniGameControllerCreate.txt |

## Group 710: 1 functions - source

`source | body | je label  <>  mov dword [R+N],R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWidget::dtor` | 567 | 8 | 3 | limited | TGuiInterface/TGuiInterface.TGUIWidgetCopy.txt |

## Group 711: 1 functions - source

`source | body | test R,N  <>  and R,N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUITableBox::OnButtonPress` | 568 | 3 | 1 | open | PGUICore/PGUICore.PGUITableBoxInput.txt |

## Group 712: 1 functions - source

`source | body | (end)  <>  xor R,R | ours shorter`  
one side ends early

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIStyle::Serialise` | 576 | 7 | 2 | open | TGuiInterface/TGuiInterface.TGUIStyleStates.txt |

## Group 713: 1 functions - source

`source | body | sar R,N  <>  mov R,R | ours shorter`  
alike here, but 36 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::SquareSmooth` | 578 | 36 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGenerationShapes.txt |

## Group 714: 1 functions - source

`source | body | lea R,[R+N]  <>  mov R,byte [R+N] | ours shorter`  
alike here, but 14 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitVehicle::Deserialise` | 581 | 14 | 1 | open | SimJP/SimJP.AUnitVehicleSave.txt |

## Group 715: 1 functions - calls

`calls | only ours: TMaterialLibraryManager::GetMaterial, TRenderInterface::s_Interface`  
ours calls TMaterialLibraryManager::GetMaterial, TRenderInterface::s_Interface, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TDImpMaterial::FileRead` | 582 | 17 | 2 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 716: 1 functions - source

`source | body | mov R,dword [R+N]  <>  je label | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASaveData::Destroy` | 583 | 2 | 2 | open | SimJP/SimJP.ASaveDataFiles.txt |

## Group 717: 1 functions - branch

`branch | body | jg label  <>  ja label | ours longer`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASteerManager::dtor` | 594 | 7 | 3 | open | SimJP/SimJP.ASteerManagerDestructor.txt |

## Group 718: 1 functions - shrink-wrap

`shrink-wrap | prologue | mov ebp,ecx  <>  push ebp | ours shorter`  
callee-saved register saved in a different place

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAirSteer::ctor` | 594 | 14 | 1 | open | SimJP/SimJP.AAirSteerConstructor.txt |

## Group 719: 1 functions - calls

`calls | only the original: FUN_004a2160, FUN_004a21a0, FUN_004a3160 | only ours: ?Set@?$THashMap@_N@@QAEXABVTPCString@Toshi@@AB_N@Z (no known address), TPCString::dtor (no known address)`  
the original calls FUN_004a2160, FUN_004a21a0, FUN_004a3160, ours does not; ours calls ?Set@?$THashMap@_N@@QAEXABVTPCString@Toshi@@AB_N@Z (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitManager::CreateNonInitUnit` | 603 | 44 | 1 | open | SimJP/SimJP.AUnitManagerCreateUnits.txt |

## Group 720: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov R,addr | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AResearchManager::OnCreate` | 603 | 2 | 1 | open | SimJP/SimJP.AResearchManagerOnCreate.txt |

## Group 721: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov R,dword [R] | same size`  
alike here, but 4 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATerrainSelection::dtor` | 607 | 4 | 4 | limited | SimJP/SimJP.ATerrainSelectionCreate.txt |

## Group 722: 1 functions - branch

`branch | body | jle label  <>  jg label | ours longer`  
condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFloraPlacementState::ProcessInput` | 608 | 3 | 1 | open | SimJP/SimJP.AFloraPlacementStateInput.txt |

## Group 723: 1 functions - calls

`calls | only the original: AVisitorTypeInfo::ctor, FUN_00682980 | only ours: TPCString::dtor (no known address)`  
the original calls AVisitorTypeInfo::ctor, FUN_00682980, ours does not; ours calls TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisitorAllTypes::LoadTypeSection` | 608 | 2 | 1 | open | SimJP/SimJP.AVisitorAllTypesLoad.txt |

## Group 724: 1 functions - calls

`calls | only the original: FUN_00677c80, FUN_00677dd0 | only ours: SplitTile::ctor (no known address)`  
the original calls FUN_00677c80, FUN_00677dd0, ours does not; ours calls SplitTile::ctor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGUIMatLibPicture::Cache` | 617 | 22 | 1 | open | SimJP/SimJP.AGUIMatLibPictureCache.txt |

## Group 725: 1 functions - regalloc

`regalloc | body | inc ebx  <>  inc ebp | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `THeightField::LockBuffer` | 619 | 0 | 2 | limited | TTerrainInterface/TTerrainInterface.THeightFieldCalls.txt |

## Group 726: 1 functions - calls

`calls | only ours: ISO9660Directory::ctor`  
ours calls ISO9660Directory::ctor, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TISOFileSystem::ctor` | 627 | 38 | 1 | open | TKernelInterface/TKernelInterface.TISOFileSystemConstructor.txt |

## Group 727: 1 functions - regalloc

`regalloc | body | mov esi,N  <>  mov ebp,N | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGameDialog::ChooseVoice` | 629 | 0 | 1 | open | SimJP/SimJP.AGameDialogChooseVoice.txt |

## Group 728: 1 functions - source

`source | body | cmp R,-N  <>  xor R,R | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PPropertyWriter::Put` | 630 | 18 | 5 | limited | PPropertyParser/PPropertyParser.PPropertyWriter.txt |

## Group 729: 1 functions - source

`source | body | lea R,[R+N]  <>  mov R,dword [addr] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkInfo::ctor` | 640 | 3 | 1 | open | SimJP/SimJP.AParkInfoDestructor.txt |

## Group 730: 1 functions - sched

`sched | body | lea R,[R+N]  <>  jmp label | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASafariSteer::Deserialise` | 668 | 8 | 2 | open | SimJP/SimJP.ASafariSteerSerialise.txt |

## Group 731: 1 functions - source

`source | body | mov dword [R+N],R  <>  mov dword [R+N],N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARootTask::ctor` | 671 | 2 | 1 | open | SimJP/SimJP.ARootTaskConstructor.txt |

## Group 732: 1 functions - calls

`calls | only the original: FUN_004a21a0, FUN_004a2830 | only ours: TPCString::dtor (no known address)`  
the original calls FUN_004a21a0, FUN_004a2830, ours does not; ours calls TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitManager::Serialise` | 679 | 63 | 1 | open | SimJP/SimJP.AUnitManagerSerialise.txt |

## Group 733: 1 functions - source

`source | body | mov R,dword [addr]  <>  push -N | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMissionController::StartCurrentMission` | 681 | 3 | 1 | open | SimJP/SimJP.AMissionControllerMissions.txt |

## Group 734: 1 functions - calls

`calls | only the original: ?GetDeviceByIndex@ | only ours: TObject::IsA`  
the original calls ?GetDeviceByIndex@, ours does not; ours calls TObject::IsA, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TInputDXInterface::EnumerateDeviceCallback` | 688 | 62 | 2 | limited | TInputDXInterface/TInputDXInterface.TInputDXInterface.txt |

## Group 735: 1 functions - source

`source | body | push -N  <>  mov R,R | ours shorter`  
alike here, but 2 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIFont::Serialise` | 696 | 2 | 1 | open | TGuiInterface/TGuiInterface.TGUIFontSerialise.txt |

## Group 736: 1 functions - source

`source | body | mov R,dword [R+N]  <>  xor R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkInfo::Deserialise` | 706 | 14 | 2 | limited | SimJP/SimJP.AParkInfoSave.txt |

## Group 737: 1 functions - calls

`calls | only the original: PPropertyValue::ctor`  
the original calls PPropertyValue::ctor, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWindow::serialise_stateslaves_callback` | 715 | 52 | 2 | limited | TGuiInterface/TGuiInterface.TGUIWindowCalls.txt |

## Group 738: 1 functions - sched

`sched | body | mov R,addr  <>  mov R,dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFrontEndScenarioState::OnRowChange` | 717 | 2 | 1 | open | SimJP/SimJP.AFrontEndScenarioStateRowChange.txt |

## Group 739: 1 functions - calls

`calls | only the original: ASimJPHeightFieldGeneration::SetData`  
the original calls ASimJPHeightFieldGeneration::SetData, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPRiverGeneration::ConvertToHeightField` | 746 | 84 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPRiverGenerationGrid.txt |

## Group 740: 1 functions - source

`source | body | lea R,[R+N]  <>  movsx R,word [R+N] | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIOverlayLayout::DoPack` | 764 | 48 | 1 | open | PGUICore/PGUICore.PGUIOverlayLayoutPack.txt |

## Group 741: 1 functions - calls

`calls | only the original: FUN_10024620, TGUIWidget::GetDirectionName | only ours: ??4?$TArray@UFocusNeighbour@TGUIWindow@Toshi@@@Toshi@@QAEXABV01@@Z (no known address)`  
the original calls FUN_10024620, TGUIWidget::GetDirectionName, ours does not; ours calls ??4?$TArray@UFocusNeighbour@TGUIWindow@Toshi@@@Toshi@@QAEXABV01@@Z (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWindow::ctor` | 779 | 67 | 1 | open | TGuiInterface/TGuiInterface.TGUIWindowCopy.txt |

## Group 742: 1 functions - calls

`calls | only the original: FUN_1002702c | only ours: PGUIMenuTreeItem::GetStyle, TPooledCString::Delete, _atexit (no known address)`  
the original calls FUN_1002702c, ours does not; ours calls PGUIMenuTreeItem::GetStyle, TPooledCString::Delete, _atexit (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIMenuDialog::UpdateMenu` | 791 | 98 | 1 | open | PGUICore/PGUICore.PGUIMenuDialogUpdate.txt |

## Group 743: 1 functions - calls

`calls | only the original: FUN_10018630, TKeySequence::dtor | only ours: TKeyFrame::dtor, TKeySequence::DeleteData, ?Append@?$TNodeList@VTKeySequence@TDBase@Toshi@@@Toshi@@QAEXAAV12@@Z (no known address)`  
the original calls FUN_10018630, TKeySequence::dtor, ours does not; ours calls TKeyFrame::dtor, TKeySequence::DeleteData, ?Append@?$TNodeList@VTKeySequence@TDBase@Toshi@@@Toshi@@QAEXAAV12@@Z (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TDImp::ReorderAllKeySeqs` | 793 | 63 | 9 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 744: 1 functions - regalloc

`regalloc | body | mov edx,N  <>  mov esi,N | same size`  
nothing but registers differs: try other spellings of the same logic (lesson 14)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrain::IsLineObstructed` | 809 | 0 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPTerrain.txt |

## Group 745: 1 functions - source

`source | body | fstp st(N)  <>  fstp st(N) | ours shorter`  
alike here, but 19 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightField::GetMaxAndMinLevelHeight` | 811 | 19 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldBuffers.txt |

## Group 746: 1 functions - source

`source | body | mov dword [R+N],R  <>  fstp dword [R+N] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TDImp::ImportKey` | 821 | 38 | 1 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 747: 1 functions - source

`source | body | mov dword [R+N],R  <>  mov R,R | same size`  
alike here, but 82 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightField::CopyHeightField` | 822 | 82 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldCopy.txt |

## Group 748: 1 functions - calls

`calls | only the original: TGUIWidget::GetDirectionName`  
the original calls TGUIWidget::GetDirectionName, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWindow::SerialiseFocusMap` | 827 | 38 | 2 | limited | TGuiInterface/TGuiInterface.TGUIWindowCalls.txt |

## Group 749: 1 functions - calls

`calls | only the original: FUN_00477120, FUN_0048d550, FUN_0048d7b0`  
the original calls FUN_00477120, FUN_0048d550, FUN_0048d7b0, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrainPreview::dtor` | 833 | 29 | 3 | open | SimJP/SimJP.ASimJPTerrainPreviewDestructor.txt |

## Group 750: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov R,dword [addr] | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATreeManager::PlaceTrees` | 833 | 11 | 1 | open | SimJP/SimJP.ATreeManagerPlace.txt |

## Group 751: 1 functions - sched

`sched | body | je label  <>  jne label | ours longer`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWidget::DeserialiseParameters` | 843 | 42 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidgetCopy.txt |

## Group 752: 1 functions - sched

`sched | body | fstp dword [R+N]  <>  fstp dword [R+N] | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TInputDeviceController::UpdateVirtualButtons` | 870 | 10 | 1 | limited | TInputInterface/TInputInterface.TInputDeviceController.txt |

## Group 753: 1 functions - calls

`calls | only the original: FUN_004a4450, FUN_004a4490, FUN_004a4500, PPropertyValue::ctor | only ours: TPCString::dtor (no known address)`  
the original calls FUN_004a4450, FUN_004a4490, FUN_004a4500, PPropertyValue::ctor, ours does not; ours calls TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitOrders::AddOrder` | 881 | 59 | 2 | open | SimJP/SimJP.AUnitOrders.txt |

## Group 754: 1 functions - source

`source | body | (end)  <>  mov R,dword [R+N] | ours shorter`  
one side ends early

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASelectState::ProcessCommand` | 884 | 11 | 2 | open | SimJP/SimJP.ASelectStateCommand.txt |

## Group 755: 1 functions - calls

`calls | only ours: TGUIElement::GetParameterID`  
ours calls TGUIElement::GetParameterID, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIComponent::Serialise` | 902 | 3 | 2 | open | TGuiInterface/TGuiInterface.TGUIComponentSerialise.txt |

## Group 756: 1 functions - calls

`calls | only ours: ACreatureSteer::GetLevel`  
ours calls ACreatureSteer::GetLevel, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::LeaveFence` | 937 | 30 | 1 | open | SimJP/SimJP.AActiveUnitLeaveFence.txt |

## Group 757: 1 functions - fp

`fp | body | fmul qword [addr]  <>  fmul dword [addr] | same size`  
x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TProfiler::Report` | 943 | 10 | 1 | open | TKernelInterface/TKernelInterface.TProfilerLine.txt |

## Group 758: 1 functions - calls

`calls | only the original: TPCString::ms_sEmpty | only ours: ??HToshi@@YG?AVTCString@0@ABV10@ABVTPCString@0@@Z`  
the original calls TPCString::ms_sEmpty, ours does not; ours calls ??HToshi@@YG?AVTCString@0@ABV10@ABVTPCString@0@@Z, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIDeserialisable::Deserialise` | 956 | 91 | 1 | open | TGuiInterface/TGuiInterface.TGUIDeserialisableSerialise.txt |

## Group 759: 1 functions - source

`source | body | mov R,dword [R+N]  <>  mov dword [R+N],N | ours shorter`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAwardItem::Load` | 988 | 7 | 1 | open | SimJP/SimJP.AAwardItemLoad.txt |

## Group 760: 1 functions - source

`source | body | mov R,dword [R+N]  <>  lea R,[R+N] | same size`  
alike here, but 5 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUITextureAnimationBlock::Save` | 1016 | 5 | 2 | limited | TGuiInterface/TGuiInterface.TGUITextureAnimationBlockSave.txt |

## Group 761: 1 functions - source

`source | body | add R,N  <>  inc R | ours shorter`  
alike here, but 17 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::LoadPPM` | 1029 | 17 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGenerationPPM.txt |

## Group 762: 1 functions - source

`source | body | mov dword [R+N],N  <>  mov R,R | ours longer`  
different code - needs a source change

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASafariNetwork::dtor` | 1063 | 21 | 4 | limited | SimJP/SimJP.ASafariNetworkConstructor.txt |

## Group 763: 1 functions - calls

`calls | only the original: FUN_0056db90, FUN_0056dcd0, FUN_0056dcf0 | only ours: tfree, ?Append@?$TNodeList@VACursorNode@AWallLayingState@@@Toshi@@QAEXAAV12@@Z (no known address), TLString::dtor (no known address)`  
the original calls FUN_0056db90, FUN_0056dcd0, FUN_0056dcf0, ours does not; ours calls tfree, ?Append@?$TNodeList@VACursorNode@AWallLayingState@@@Toshi@@QAEXAAV12@@Z (no known address), TLString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWallLayingState::dtor` | 1113 | 36 | 3 | limited | SimJP/SimJP.AWallLayingStateDestructor.txt |

## Group 764: 1 functions - source

`source | body | push addr  <>  mov R,R | ours shorter`  
alike here, but 78 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWindow::DeserialiseStateSlaves` | 1237 | 78 | 1 | open | TGuiInterface/TGuiInterface.TGUIWindowCalls.txt |

## Group 765: 1 functions - source

`source | body | lea R,[R+N]  <>  lea R,[R+N] | ours shorter`  
alike here, but 39 instructions differ over the whole function

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::SaveAsPPM` | 1278 | 39 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGenerationPPM.txt |

## Group 766: 1 functions - calls

`calls | only ours: PGUIMenuTreeItem::GetStyle`  
ours calls PGUIMenuTreeItem::GetStyle, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIMenuTree::UpdateMenu` | 1417 | 151 | 1 | open | PGUICore/PGUICore.PGUIMenuTreeUpdate.txt |

## Group 767: 1 functions - calls

`calls | only the original: FUN_100057b0, FUN_10005820, FUN_10005900 | only ours: TLString::dtor, ?SetCapacity@?$TArray@VPPropertyValue@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address)`  
the original calls FUN_100057b0, FUN_10005820, FUN_10005900, ours does not; ours calls TLString::dtor, ?SetCapacity@?$TArray@VPPropertyValue@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PPropertyReader::GetValue` | 1590 | 3 | 6 | limited | PPropertyParser/PPropertyParser.PPropertyReader.txt |

## Group 768: 1 functions - sched

`sched | body | fld dword [R+N]  <>  mov dword [R+N],N | same size`  
the whole function has the same instructions in another order

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSysShaderHAL::Flush` | 1803 | 6 | 1 | open | TSysShaderD3D/TSysShaderD3D.TSysShaderHALRender.txt |

## Group 769: 1 functions - calls

`calls | only ours: PPropertyName::ctor`  
ours calls PPropertyName::ctor, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWindow::DeserialiseFocusMap` | 1940 | 315 | 1 | open | TGuiInterface/TGuiInterface.TGUIWindowCalls.txt |

## Group 770: 1 functions - calls

`calls | only the original: iswspace | only ours: TFileLexerUTF16::advance, iswctype`  
the original calls iswspace, ours does not; ours calls TFileLexerUTF16::advance, iswctype, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TFileLexerUTF16::skipWhiteSpace` | 1976 | 236 | 1 | open | TKernelInterface/TKernelInterface.TFileLexerUTF16.txt |

## Group 771: 1 functions - calls

`calls | only the original: iswspace | only ours: TFileLexerUTF8::advance, iswctype`  
the original calls iswspace, ours does not; ours calls TFileLexerUTF8::advance, iswctype, the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TFileLexerUTF8::skipWhiteSpace` | 2008 | 245 | 1 | open | TKernelInterface/TKernelInterface.TFileLexerUTF8.txt |

## Group 772: 1 functions - calls

`calls | only the original: FUN_10003b80, FUN_10003c60, FUN_10003f80, FUN_100040e0, FUN_10004300, FUN_1001c160, FUN_1001c1a0 | only ours: TPooledCString::Delete, ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@VTGUIStateVarInfo@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@VTGUIStateVarInfo@Toshi@@@2@ABVTGUIStateVarInfo@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@VTGUIStateVarInfo@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address)`  
the original calls FUN_10003b80, FUN_10003c60, FUN_10003f80, FUN_100040e0, FUN_10004300, FUN_1001c160, FUN_1001c1a0, ours does not; ours calls TPooledCString::Delete, ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@VTGUIStateVarInfo@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@VTGUIStateVarInfo@Toshi@@@2@ABVTGUIStateVarInfo@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@VTGUIStateVarInfo@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIToggleButton::InitialiseStatic` | 2111 | 231 | 3 | open | PGUICore/PGUICore.PGUIToggleButton.txt |

## Group 773: 1 functions - calls

`calls | only the original: FUN_10003b80, FUN_10003c60, FUN_10004300, FUN_100071c0, FUN_10007200 | only ours: TPooledCString::Delete, ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address)`  
the original calls FUN_10003b80, FUN_10003c60, FUN_10004300, FUN_100071c0, FUN_10007200, ours does not; ours calls TPooledCString::Delete, ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIHorizontalSplit::InitialiseStatic` | 2207 | 140 | 3 | open | PGUICore/PGUICore.PGUIHorizontalSplit.txt |

## Group 774: 1 functions - calls

`calls | only the original: FUN_10003b80, FUN_10003c60, FUN_10004300, FUN_1001d240, FUN_1001d280 | only ours: TPooledCString::Delete, ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address)`  
the original calls FUN_10003b80, FUN_10003c60, FUN_10004300, FUN_1001d240, FUN_1001d280, ours does not; ours calls TPooledCString::Delete, ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIVerticalSplit::InitialiseStatic` | 2223 | 140 | 3 | open | PGUICore/PGUICore.PGUIVerticalSplit.txt |

## Group 775: 1 functions - calls

`calls | only the original: FUN_10028690`  
the original calls FUN_10028690, ours does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIElement::InitialiseStatic` | 2446 | 87 | 1 | open | TGuiInterface/TGuiInterface.TGUIElementSerialise.txt |

## Group 776: 1 functions - calls

`calls | only the original: FUN_10003b80, FUN_10003c60, FUN_10003f80, FUN_100040e0, FUN_10004300, FUN_1001ae30, FUN_1001ae70 | only ours: TPooledCString::Delete, ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@VTGUIStateVarInfo@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@VTGUIStateVarInfo@Toshi@@@2@ABVTGUIStateVarInfo@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@VTGUIStateVarInfo@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address)`  
the original calls FUN_10003b80, FUN_10003c60, FUN_10003f80, FUN_100040e0, FUN_10004300, FUN_1001ae30, FUN_1001ae70, ours does not; ours calls TPooledCString::Delete, ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@VTGUIStateVarInfo@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@VTGUIStateVarInfo@Toshi@@@2@ABVTGUIStateVarInfo@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@VTGUIStateVarInfo@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUITableBox::InitialiseStatic` | 2959 | 339 | 3 | open | PGUICore/PGUICore.PGUITableBox.txt |

## Group 777: 1 functions - stack

`stack | body | lea R,[R+N]  <>  lea R,[R+N] | ours longer`  
same instruction, other stack slot - try reordering local declarations (slots follow declaration order)

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWindow::InitialiseStatic` | 3228 | 111 | 10 | limited | TGuiInterface/TGuiInterface.TGUIWindowCalls.txt |

## Group 778: 1 functions - calls

`calls | only the original: FUN_100153f0, FUN_100154d0, FUN_10019e50, FUN_10019ea0, FUN_10019fe0 | only ours: ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address)`  
the original calls FUN_100153f0, FUN_100154d0, FUN_10019e50, FUN_10019ea0, FUN_10019fe0, ours does not; ours calls ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIStyle::InitialiseStatic` | 4316 | 571 | 8 | limited | TGuiInterface/TGuiInterface.TGUIStyle.txt |

## Group 779: 1 functions - calls

`calls | only the original: FUN_10003b80, FUN_10003c60, FUN_10003f80, FUN_100040e0, FUN_10004300, FUN_1000c260, FUN_1000c2a0 | only ours: TPooledCString::Delete, ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@VTGUIStateVarInfo@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@VTGUIStateVarInfo@Toshi@@@2@ABVTGUIStateVarInfo@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@VTGUIStateVarInfo@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address)`  
the original calls FUN_10003b80, FUN_10003c60, FUN_10003f80, FUN_100040e0, FUN_10004300, FUN_1000c260, FUN_1000c2a0, ours does not; ours calls TPooledCString::Delete, ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@VTGUIStateVarInfo@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@VTGUIStateVarInfo@Toshi@@@2@ABVTGUIStateVarInfo@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@VTGUIStateVarInfo@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIListBox::InitialiseStatic` | 5119 | 581 | 3 | open | PGUICore/PGUICore.PGUIListBox.txt |

## Group 780: 1 functions - calls

`calls | only the original: FUN_100121b0, FUN_10019e50, FUN_10019ea0, FUN_10019fe0, FUN_10021170, FUN_100212d0, FUN_10021350 | only ours: TGUIWidgetInfo::SetConcrete, TGUIWidgetInfo::SetProperties, TGUIWidgetInfo::SetWidgetLabel, tfree, ?Add@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAEXABQAVTGUIPropertySpec@2@@Z (no known address), ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@VTGUIStateVarInfo@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@VTGUIStateVarInfo@Toshi@@@2@ABVTGUIStateVarInfo@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@VTGUIStateVarInfo@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address)`  
the original calls FUN_100121b0, FUN_10019e50, FUN_10019ea0, FUN_10019fe0, FUN_10021170, FUN_100212d0, FUN_10021350, ours does not; ours calls TGUIWidgetInfo::SetConcrete, TGUIWidgetInfo::SetProperties, TGUIWidgetInfo::SetWidgetLabel, tfree, ?Add@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAEXABQAVTGUIPropertySpec@2@@Z (no known address), ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@VTGUIStateVarInfo@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@VTGUIStateVarInfo@Toshi@@@2@ABVTGUIStateVarInfo@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@VTGUIStateVarInfo@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWidget::InitialiseStatic` | 5213 | 1889 | 11 | limited | TGuiInterface/TGuiInterface.TGUIWidget.txt |

## Group 781: 1 functions - calls

`calls | only the original: FUN_10003b80, FUN_10003c60, FUN_10003f80, FUN_100040e0, FUN_10004300, FUN_10017990, FUN_100179d0, FUN_10017ec0, FUN_10017f10, FUN_10018050, FUN_10018080 | only ours: TPooledCString::Delete, ?Add@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAEXABQAVTGUIPropertySpec@2@@Z (no known address), ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@VTGUIStateVarInfo@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@VTGUIStateVarInfo@Toshi@@@2@ABVTGUIStateVarInfo@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@VTGUIStateVarInfo@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address)`  
the original calls FUN_10003b80, FUN_10003c60, FUN_10003f80, FUN_100040e0, FUN_10004300, FUN_10017990, FUN_100179d0, FUN_10017ec0, FUN_10017f10, FUN_10018050, FUN_10018080, ours does not; ours calls TPooledCString::Delete, ?Add@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAEXABQAVTGUIPropertySpec@2@@Z (no known address), ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?FindSorted@?$TSortedArray@VTGUIStateVarInfo@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@VTGUIStateVarInfo@Toshi@@@2@ABVTGUIStateVarInfo@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?InsertAt@?$TArray@VTGUIStateVarInfo@Toshi@@@Toshi@@QAEXHH@Z (no known address), ?SetCapacity@?$TArray@VTPCString@Toshi@@@Toshi@@QAEXH@Z (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUISliderBar::InitialiseStatic` | 6271 | 888 | 3 | open | PGUICore/PGUICore.PGUISliderBar.txt |

## Group 782: 1 functions - calls

`calls | only the original: FUN_10003b80, FUN_10003c60, FUN_10018080, FUN_1001ffc0 | only ours: ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), TPCString::dtor (no known address)`  
the original calls FUN_10003b80, FUN_10003c60, FUN_10018080, FUN_1001ffc0, ours does not; ours calls ?FindSorted@?$TSortedArray@PAVTGUIPropertySpec@Toshi@@UComparator@12@@Toshi@@QAE?AVIterator@?$TArray@PAVTGUIPropertySpec@Toshi@@@2@ABQAVTGUIPropertySpec@2@AA_N@Z (no known address), ?InsertAt@?$TArray@PAVTGUIPropertySpec@Toshi@@@Toshi@@QAEXHH@Z (no known address), TPCString::dtor (no known address), the original does not

| # | Function | Size | Structure | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIDiscLayout::InitialiseStatic` | 7199 | 615 | 3 | open | PGUICore/PGUICore.PGUIDiscLayout.txt |

