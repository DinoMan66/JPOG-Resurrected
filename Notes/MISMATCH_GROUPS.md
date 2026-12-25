# Mismatch groups

Written by Tools/mismatch.py groups. Functions in one group have the same first difference (category and
instruction shapes): usually ONE source-level cause. Fix the representative (smallest member, first in the
list), then apply the same change to the others and score them in one build. Record the result in the
group's line in Notes/MATCHING_NOTES.md when it works for the group.

326 mismatching functions in 155 groups.

## Group 1: 15 functions - regalloc

`regalloc | prologue | push edi  <>  push esi | ours longer`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIStyleRootComponent::FindState` | 60 | insn 0 | 3 | limited | TGuiInterface/TGuiInterface.TGUIStyleRootComponent.txt |
| 2 | `AMission::SetCurrentMiniGameParamList` | 89 | insn 0 | 2 | limited | SimJP/SimJP.AMission.txt |
| 3 | `TSun::SetBiasColour` | 93 | insn 0 | 2 | limited | TRenderInterface/TRenderInterface.TEnvironment.txt |
| 4 | `TVector3::Normalise` | 94 | insn 0 | 1 | open | TKernelInterface/TKernelInterface.TVector3.txt |
| 5 | `TVector4::Normalise` | 94 | insn 0 | 1 | open | TKernelInterface/TKernelInterface.TVector4.txt |
| 6 | `AMission::SetMaximumPhotos` | 95 | insn 0 | 3 | limited | SimJP/SimJP.AMission.txt |
| 7 | `AMission::SendWeather` | 98 | insn 0 | 3 | limited | SimJP/SimJP.AMission.txt |
| 8 | `TIndexBlockResource::CanFit` | 103 | insn 0 | 3 | limited | TRenderD3DInterface/TRenderD3DInterface.TD3DIndexBlockResource.txt |
| 9 | `ASimJPHeightFieldGeneration::IsBuildableArea` | 143 | insn 0 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |
| 10 | `PPropertyWriter::AddDefinitionBlock` | 153 | insn 0 | 2 | limited | PPropertyParser/PPropertyParser.PPropertyWriter.txt |
| 11 | `PPropertyWriter::PutPropertyName` | 172 | insn 0 | 6 | limited | PPropertyParser/PPropertyParser.PPropertyWriterCalls.txt |
| 12 | `PPropertyWriter::Put` | 178 | insn 0 | 5 | limited | PPropertyParser/PPropertyParser.PPropertyWriter.txt |
| | ... 3 more in Notes/mismatch_groups.csv | | | | | |

## Group 2: 15 functions - stack

`stack | prologue | sub R, N  <>  sub R, N | ours shorter`  
Classifier: different stack frame size - a local too many/few, or a temporary the original keeps

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::SetVisibility` | 66 | insn 1 | 2 | open | SimJP/SimJP.AActiveUnit.txt |
| 2 | `AActiveUnit::IsAwayFromFlock` | 68 | insn 1 | 2 | open | SimJP/SimJP.AActiveUnit.txt |
| 3 | `AActiveUnit::IsUnitInsideTerritory` | 68 | insn 1 | 2 | open | SimJP/SimJP.AActiveUnit.txt |
| 4 | `AActiveUnit::SeekRandomPointInsideTerritory` | 68 | insn 1 | 2 | open | SimJP/SimJP.AActiveUnit.txt |
| 5 | `AActiveUnit::SetSpeedModifier` | 68 | insn 1 | 2 | open | SimJP/SimJP.AActiveUnit.txt |
| 6 | `AActiveUnit::SetSpeedModifierWalk` | 68 | insn 1 | 2 | open | SimJP/SimJP.AActiveUnit.txt |
| 7 | `AActiveUnit::SetLookSpeed` | 71 | insn 1 | 3 | limited | SimJP/SimJP.AActiveUnit.txt |
| 8 | `AActiveUnit::SetMass` | 72 | insn 1 | 6 | limited | SimJP/SimJP.AActiveUnit.txt |
| 9 | `AActiveUnit::CanFlock` | 89 | insn 1 | 5 | limited | SimJP/SimJP.AActiveUnit.txt |
| 10 | `AActiveUnit::IAmLarge` | 89 | insn 1 | 5 | limited | SimJP/SimJP.AActiveUnit.txt |
| 11 | `AActiveUnit::IAmSmall` | 89 | insn 1 | 5 | limited | SimJP/SimJP.AActiveUnit.txt |
| 12 | `ASimJPHeightFieldGeneration::SobelDualEdgeMask` | 301 | insn 3 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |
| | ... 3 more in Notes/mismatch_groups.csv | | | | | |

## Group 3: 12 functions - regalloc

`regalloc | prologue | push ebp  <>  push esi | ours longer`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRandom::RandRaw` | 41 | insn 0 | 2 | limited | TKernelInterface/TKernelInterface.TRandomCalls.txt |
| 2 | `AMission::HasMissionTimerElapsed` | 59 | insn 0 | 3 | limited | SimJP/SimJP.AMission.txt |
| 3 | `AUnitFood::StaticGetOrders` | 66 | insn 0 | 1 | open | SimJP/SimJP.AUnitFoodOrders.txt |
| 4 | `AActiveUnit::SetInterpolation` | 90 | insn 0 | 2 | limited | SimJP/SimJP.AActiveUnit.txt |
| 5 | `TMemFile::Seek` | 93 | insn 0 | 3 | limited | TKernelInterface/TKernelInterface.TKernelFiles.txt |
| 6 | `TQuaternion::RotateAroundAxis` | 106 | insn 0 | 2 | limited | TKernelInterface/TKernelInterface.TQuaternion.txt |
| 7 | `TISOFile::LoadBuffer` | 152 | insn 2 | 1 | open | TKernelInterface/TKernelInterface.TKernelFiles.txt |
| 8 | `TTerrainInterface::SafeGetHeight` | 154 | insn 1 | 2 | limited | TTerrainInterface/TTerrainInterface.TTerrainInterface.txt |
| 9 | `TTerrainInterface::SetLightColours` | 156 | insn 0 | 1 | open | TTerrainInterface/TTerrainInterface.TTerrainInterface.txt |
| 10 | `TMath::RayVsCircle2D` | 252 | insn 1 | 3 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 11 | `TRenderInterface::dtor` | 360 | insn 1 | 4 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |
| 12 | `PPropertyReader::LoadPropertyName` | 872 | insn 1 | 2 | limited | PPropertyParser/PPropertyParser.PPropertyReaderCalls.txt |

## Group 4: 12 functions - regalloc

`regalloc | prologue | push esi  <>  push edi | ours longer`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWidget::ValidatePropertyInfo` | 83 | insn 0 | 3 | limited | TGuiInterface/TGuiInterface.TGUIWidgetValidate.txt |
| 2 | `TSkinMesh::dtor` | 94 | insn 0 | 4 | limited | TRenderInterface/TRenderInterface.TDImp.txt |
| 3 | `TMatrix44::RotateY` | 142 | insn 0 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |
| 4 | `TAnimation::SetTime` | 148 | insn 0 | 3 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |
| 5 | `TWString::FindReverse` | 171 | insn 0 | 4 | limited | TKernelInterface/TKernelInterface.TCString.txt |
| 6 | `TMemory::dtor` | 172 | insn 0 | 5 | limited | TKernelInterface/TKernelInterface.TMemory.txt |
| 7 | `PProperties::dtor` | 210 | insn 0 | 5 | limited | PPropertyParser/PPropertyParser.PProperties.txt |
| 8 | `TInputDevice::ProcessRepeats` | 248 | insn 0 | 1 | open | TInputInterface/TInputInterface.TInputDevice.txt |
| 9 | `PPropertyReader::Load` | 267 | insn 0 | 2 | limited | PPropertyParser/PPropertyParser.PPropertyReaderCalls.txt |
| 10 | `?SetCapacity@?$TArray@URepeatInfo@TInputDevice@Toshi@@@Toshi@@QAEXH@Z` | 342 | insn 0 | 1 | open | TInputInterface/TInputInterface.TInputDevice.txt |
| 11 | `TTransformObject::GetLocalMatrix` | 354 | insn 0 | 1 | open | TRenderInterface/TRenderInterface.TTransformObject.txt |
| 12 | `PPropertyWriter::Put` | 630 | insn 0 | 3 | limited | PPropertyParser/PPropertyParser.PPropertyWriter.txt |

## Group 5: 11 functions - branch

`branch | body | je N  <>  je N | ours longer`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGeomIntersectResult::dtor` | 36 | insn 5 | 2 | open | SimJP/SimJP.AGeomIntersectResult.txt |
| 2 | `AUnitBalloon::StaticGetOrders` | 79 | insn 18 | 3 | limited | Units/Units.AUnitStaffUnits.txt |
| 3 | `TThreadManager::FindThread` | 89 | insn 15 | 1 | open | TKernelInterface/TKernelInterface.TThread.txt |
| 4 | `AActiveUnit::IsTargetTerritoryScriptRunning` | 105 | insn 13 | 5 | limited | SimJP/SimJP.AActiveUnitCalls.txt |
| 5 | `TRenderInterface::DeleteResourceAtomic` | 107 | insn 6 | 1 | open | TRenderInterface/TRenderInterface.TRenderInterfaceCalls.txt |
| 6 | `AUnitIcons::CreateIcons` | 228 | insn 14 | 2 | open | SimJP/SimJP.AUnitIcons.txt |
| 7 | `AFlockManager::dtor` | 246 | insn 8 | 4 | limited | SimJP/SimJP.AFlockManagerConstructor.txt |
| 8 | `TMaterialLibrary::LoadSkinMaterial` | 314 | insn 20 | 1 | open | TRenderInterface/TRenderInterface.TMaterialLibrary.txt |
| 9 | `PPropertyWriter::PutPropertyBlock` | 433 | insn 9 | 1 | open | PPropertyParser/PPropertyParser.PPropertyWriter.txt |
| 10 | `TDImp::ReorderAllKeySeqs` | 774 | insn 5 | 7 | limited | TRenderInterface/TRenderInterface.TDImp.txt |
| 11 | `TDImp::ImportKey` | 821 | insn 10 | 1 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 6: 8 functions - regalloc

`regalloc | body | call N  <>  call N | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActualStaffController::Serialise` | 74 | insn 7 | 3 | limited | SimJP/SimJP.AActualStaffControllerSave.txt |
| 2 | `TQuaternion::Lerp` | 154 | insn 9 | 1 | open | TKernelInterface/TKernelInterface.TQuaternion.txt |
| 3 | `ABuildingSteer::Deserialise` | 172 | insn 17 | 1 | open | SimJP/SimJP.ABuildingSteerCalls.txt |
| 4 | `TMath::SphereIntersection` | 205 | insn 17 | 1 | open | TKernelInterface/TKernelInterface.TMath.txt |
| 5 | `TVertexBlockResource::CreateHAL` | 322 | insn 7 | 2 | limited | TRenderD3DInterface/TRenderD3DInterface.TD3DVertexBlockResourceCalls.txt |
| 6 | `TCameraViewportHandler::OnBeginRenderEvent` | 401 | insn 28 | 1 | open | TRenderInterface/TRenderInterface.TCameraObjectCalls.txt |
| 7 | `TLightingNode::Render` | 585 | insn 10 | 1 | open | TRenderInterface/TRenderInterface.TLightingNode.txt |
| 8 | `PPropertyReader::GetValue` | 1569 | insn 33 | 6 | limited | PPropertyParser/PPropertyParser.PPropertyReader.txt |

## Group 7: 8 functions - regalloc

`regalloc | prologue | push edi  <>  push ebx | ours longer`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::IsTargetTerritoryAllowed` | 81 | insn 0 | 7 | limited | SimJP/SimJP.AActiveUnitCalls.txt |
| 2 | `AActiveUnit::StopLoopingSound` | 91 | insn 0 | 2 | limited | SimJP/SimJP.AActiveUnit.txt |
| 3 | `AMission::SetDefaultMiniGameParamList` | 94 | insn 0 | 2 | limited | SimJP/SimJP.AMission.txt |
| 4 | `AMission::GetObjectiveStatus` | 98 | insn 0 | 3 | limited | SimJP/SimJP.AMission.txt |
| 5 | `AMission::GetVisitorSatisfaction` | 105 | insn 0 | 4 | limited | SimJP/SimJP.AMission.txt |
| 6 | `AMission::HasTimerElapsed` | 111 | insn 0 | 3 | limited | SimJP/SimJP.AMission.txt |
| 7 | `AMission::GetParkMode` | 131 | insn 0 | 4 | limited | SimJP/SimJP.AMission.txt |
| 8 | `TRenderInterface::ctor` | 690 | insn 0 | 3 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 8: 7 functions - stack

`stack | prologue | sub R, N  <>  sub R, N | ours longer`  
Classifier: different stack frame size - a local too many/few, or a temporary the original keeps

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMission::StartMissionTimer` | 73 | insn 1 | 4 | limited | SimJP/SimJP.AMission.txt |
| 2 | `AMission::SetCPHIL` | 75 | insn 1 | 3 | limited | SimJP/SimJP.AMission.txt |
| 3 | `??4?$TArray@VTGUIStateVarInfo@Toshi@@@Toshi@@QAEXABV01@@Z` | 207 | insn 3 | 1 | open | TGuiInterface/TGuiInterface.TGUIInterface.txt |
| 4 | `??4?$TArray@VTPCString@Toshi@@@Toshi@@QAEXABV01@@Z` | 220 | insn 3 | 1 | open | TGuiInterface/TGuiInterface.TGUIComponent.txt |
| 5 | `TSun::ComputeAttenuation` | 298 | insn 3 | 2 | limited | TRenderInterface/TRenderInterface.TEnvironment.txt |
| 6 | `TRenderContext::ctor` | 755 | insn 4 | 1 | limited | TRenderInterface/TRenderInterface.TRenderContext.txt |
| 7 | `ASimJPHeightFieldGeneration::SetEdgesZero` | 845 | insn 4 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |

## Group 9: 6 functions - sched

`sched | body | movsx edx, word [edi + N]  <>  xor ecx, ecx | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIPanel::Pack` | 50 | insn 7 | 1 | open | PGUICore/PGUICore.PGUIPanel.txt |
| 2 | `PGUILabel::Pack` | 66 | insn 5 | 3 | limited | PGUICore/PGUICore.PGUILabel.txt |
| 3 | `PGUIListItem::Pack` | 66 | insn 5 | 3 | limited | PGUICore/PGUICore.PGUIListItem.txt |
| 4 | `PGUIMenuDialog::Pack` | 73 | insn 7 | 2 | limited | PGUICore/PGUICore.PGUIMenuDialog.txt |
| 5 | `PGUIDialog::Pack` | 74 | insn 7 | 3 | limited | PGUICore/PGUICore.PGUIDialog.txt |
| 6 | `PGUIPushButton::Pack` | 90 | insn 5 | 3 | limited | PGUICore/PGUICore.PGUIPushButton.txt |

## Group 10: 6 functions - shrink-wrap

`shrink-wrap | prologue | sub esp, N  <>  push ebp | ours shorter`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::ACos` | 67 | insn 0 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 2 | `TMath::ASin` | 67 | insn 0 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 3 | `TMath::ATan` | 67 | insn 0 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 4 | `TMath::Exp` | 67 | insn 0 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 5 | `TMath::Log` | 67 | insn 0 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 6 | `TMath::Pow` | 74 | insn 0 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |

## Group 11: 5 functions - regalloc

`regalloc | prologue | push edi  <>  push ebp | ours longer`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TIndexBlockResource::Unlock` | 37 | insn 0 | 2 | limited | TRenderD3DInterface/TRenderD3DInterface.TD3DIndexBlockResource.txt |
| 2 | `AUnitFood::GetOrders` | 66 | insn 0 | 1 | open | SimJP/SimJP.AUnitFoodOrders.txt |
| 3 | `AMission::SetObjectiveStatus` | 104 | insn 0 | 3 | limited | SimJP/SimJP.AMission.txt |
| 4 | `AMission::SetAreaTriggerColour` | 109 | insn 0 | 2 | limited | SimJP/SimJP.AMission.txt |
| 5 | `TAnimation::ChangeToManaged` | 118 | insn 0 | 1 | open | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 12: 5 functions - regalloc

`regalloc | prologue | push ebx  <>  push ebp | ours longer`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AGeomRayIntersectResult::Set` | 44 | insn 0 | 4 | limited | SimJP/SimJP.AGeomRayIntersectResult.txt |
| 2 | `ADinoLureComponent::ModifyEmitState` | 62 | insn 0 | 2 | limited | SimJP/SimJP.ADinoLureComponent.txt |
| 3 | `TGenericPool::AllocBlock` | 82 | insn 1 | 2 | limited | TKernelInterface/TKernelInterface.TPoolCalls.txt |
| 4 | `TSkeletonInstance::RemoveAnimation` | 217 | insn 1 | 3 | limited | TRenderInterface/TRenderInterface.TAnimationCalls.txt |
| 5 | `TSkeletonInstance::UpdateTime` | 255 | insn 2 | 2 | limited | TRenderInterface/TRenderInterface.TAnimationCalls.txt |

## Group 13: 5 functions - branch

`branch | body | je N  <>  jne N | ours shorter`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFollowCamera::InputPushLeft` | 49 | insn 5 | 2 | open | SimJP/SimJP.AFollowCamera.txt |
| 2 | `ATacMapCamera::InputRotateDown` | 49 | insn 5 | 2 | open | SimJP/SimJP.ATacMapCamera.txt |
| 3 | `AFollowCamera::InputRotateRight` | 49 | insn 5 | 2 | open | SimJP/SimJP.AFollowCamera.txt |
| 4 | `ATacMapCamera::InputRotateRight` | 49 | insn 5 | 3 | limited | SimJP/SimJP.ATacMapCamera.txt |
| 5 | `ATacMapCamera::InputRotateUp` | 49 | insn 5 | 3 | limited | SimJP/SimJP.ATacMapCamera.txt |

## Group 14: 5 functions - regalloc

`regalloc | prologue | push ebp  <>  push ebx | ours longer`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TProfilerStarter::ctor` | 72 | insn 0 | 3 | limited | TKernelInterface/TKernelInterface.TProfiler.txt |
| 2 | `TMaterialLibrary::LoadMaterial` | 194 | insn 2 | 1 | limited | TRenderInterface/TRenderInterface.TMaterialLibraryCalls.txt |
| 3 | `TTerrainInterface::SafeGetHeightPositionSet` | 204 | insn 2 | 1 | open | TTerrainInterface/TTerrainInterface.TTerrainInterface.txt |
| 4 | `TGUIPropertySpec::ctor` | 275 | insn 2 | 1 | open | TGuiInterface/TGuiInterface.TGUIPropertySpec.txt |
| 5 | `APerlinNoise::GetCurSectionTextureValue` | 333 | insn 1 | 1 | limited | SimJPTerrain/SimJPTerrain.APerlinNoise.txt |

## Group 15: 4 functions - regalloc

`regalloc | prologue | push esi  <>  push edi | ours shorter`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TLocalisedString::Delete` | 29 | insn 0 | 2 | limited | TKernelInterface/TKernelInterface.TLocalisedStringDelete.txt |
| 2 | `PProperties::GetRequiredProperty` | 69 | insn 0 | 4 | limited | PPropertyParser/PPropertyParser.PPropertiesCalls.txt |
| 3 | `TTransformObject::ctor` | 213 | insn 0 | 2 | limited | TRenderInterface/TRenderInterface.TTransformObject.txt |
| 4 | `TMatrix44::Invert` | 469 | insn 0 | 1 | open | TKernelInterface/TKernelInterface.TMatrix44Calls.txt |

## Group 16: 4 functions - branch

`branch | body | je N  <>  jne N | ours longer`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABuildingExit::IsNormalRoadPoint` | 31 | insn 8 | 9 | limited | SimJP/SimJP.ABuildingExit.txt |
| 2 | `ATarget::OnUpdate` | 41 | insn 7 | 2 | open | SimJP/SimJP.ATarget.txt |
| 3 | `AParams::SetNumParams` | 125 | insn 7 | 1 | open | SimJP/SimJP.AParam.txt |
| 4 | `TMaterialLibrary::LoadSpriteMaterial` | 217 | insn 15 | 2 | open | TRenderInterface/TRenderInterface.TMaterialLibrary.txt |

## Group 17: 4 functions - regalloc

`regalloc | prologue | push edi  <>  push ebp | ours shorter`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRandom::GetInt` | 55 | insn 0 | 2 | limited | TKernelInterface/TKernelInterface.TRandom.txt |
| 2 | `APerlinNoise::GetCurSectionTextureValue` | 152 | insn 0 | 2 | limited | SimJPTerrain/SimJPTerrain.APerlinNoise.txt |
| 3 | `ASimJPTerrain::IsGrass` | 214 | insn 0 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPTerrain.txt |
| 4 | `AParkTime::Deserialise` | 238 | insn 0 | 3 | limited | SimJP/SimJP.AParkTime.txt |

## Group 18: 4 functions - shrink-wrap

`shrink-wrap | prologue | sub esp, N  <>  push ebx | ours longer`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainSection::GetDecalWithMaterial` | 71 | insn 0 | 3 | limited | TTerrainInterface/TTerrainInterface.TTerrainSection.txt |
| 2 | `TGUIWidget::TransformDeviceToWidget` | 73 | insn 3 | 3 | limited | TGuiInterface/TGuiInterface.TGUIWidget.txt |
| 3 | `TGUIWidget::TransformWidgetToDevice` | 73 | insn 3 | 3 | limited | TGuiInterface/TGuiInterface.TGUIWidget.txt |
| 4 | `?SetCapacity@?$TArray@VItem@TResourceNameMap@Toshi@@@Toshi@@QAEXH@Z` | 420 | insn 3 | 1 | open | TRenderInterface/TRenderInterface.TResourceNameMap.txt |

## Group 19: 3 functions - fp

`fp | prologue | fmul dword [N]  <>  fdiv dword [N] | ours longer`  
Classifier: x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `APrimCapsule::GetLengthDiv2` | 10 | insn 1 | 2 | limited | SimJP/SimJP.APrimCapsule.txt |
| 2 | `ADebugCamera::ConstDefaultPitch` | 17 | insn 3 | 3 | limited | SimJP/SimJP.ADebugCamera.txt |
| 3 | `ACamera::SetFieldOfViewDegrees` | 26 | insn 2 | 2 | limited | SimJP/SimJP.ACamera.txt |

## Group 20: 3 functions - regalloc

`regalloc | prologue | mov edx, dword [esp + N]  <>  mov ecx, dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGenericPriList::operator=` | 19 | insn 1 | 4 | limited | TKernelInterface/TKernelInterface.TDList.txt |
| 2 | `TMatrix44::RotateVector` | 95 | insn 0 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |
| 3 | `TMatrix44::TransformVector` | 104 | insn 0 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 21: 3 functions - shrink-wrap

`shrink-wrap | prologue | push esi  <>  sub esp, N | ours longer`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAutoLoadingData::GetVariableAsFloat` | 44 | insn 0 | 2 | limited | SimJP/SimJP.AAutoLoadingDataCalls.txt |
| 2 | `AHelicopterSteer::OverWaypoint` | 45 | insn 0 | 3 | limited | SimJP/SimJP.AHelicopterSteer.txt |
| 3 | `AMission::SetHintFlag` | 84 | insn 1 | 2 | limited | SimJP/SimJP.AMission.txt |

## Group 22: 3 functions - regalloc

`regalloc | prologue | push ebp  <>  push edi | ours longer`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitFactory::GetUnitType` | 45 | insn 0 | 1 | open | SimJP/SimJP.AActualStaffControllerSave.txt |
| 2 | `PGUIListBox::EnsureVisibleImpl` | 118 | insn 0 | 1 | open | PGUICore/PGUICore.PGUIListBoxCalls.txt |
| 3 | `TGUITextureSection::Assign` | 219 | insn 0 | 2 | limited | TGuiInterface/TGuiInterface.TGUITextureSection.txt |

## Group 23: 3 functions - sched

`sched | body | fchs  <>  fxch st(N) | ours longer`  
Classifier: same 5 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVector2::Rotate` | 75 | insn 19 | 3 | limited | TKernelInterface/TKernelInterface.TVector2.txt |
| 2 | `TVector3::RotateY` | 75 | insn 19 | 3 | limited | TKernelInterface/TKernelInterface.TVector3.txt |
| 3 | `TVector4::RotateY` | 75 | insn 19 | 3 | limited | TKernelInterface/TKernelInterface.TVector4.txt |

## Group 24: 3 functions - branch

`branch | body | jl N  <>  jl N | ours longer`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPSingleTendril::GetNext` | 78 | insn 13 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPTendrilsGeneration.txt |
| 2 | `TInputDXDeviceKeyboard::EnumObjectCallback` | 212 | insn 12 | 1 | open | TInputDXInterface/TInputDXInterface.TInputDXDeviceKeyboardCalls.txt |
| 3 | `TInputDXDeviceMouse::ProcessEvents` | 906 | insn 31 | 1 | open | TInputDXInterface/TInputDXInterface.TInputDXDeviceMouse.txt |

## Group 25: 3 functions - sched

`sched | body | mov eax, dword [eax + N]  <>  mov dword [esp + N], edx | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::ClosestPointOnLine2D` | 98 | insn 11 | 6 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 2 | `TMath::DistancePointToLineSq` | 158 | insn 12 | 5 | limited | TKernelInterface/TKernelInterface.TMath.txt |
| 3 | `TMath::LineVsLine2D` | 213 | insn 17 | 3 | limited | TKernelInterface/TKernelInterface.TMath.txt |

## Group 26: 3 functions - regalloc

`regalloc | body | call N  <>  call N | ours shorter`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PProperties::GetRequiredProperty` | 101 | insn 10 | 4 | limited | PPropertyParser/PPropertyParser.PPropertiesCalls.txt |
| 2 | `PPropertyWriter::Put` | 309 | insn 30 | 4 | limited | PPropertyParser/PPropertyParser.PPropertyWriter.txt |
| 3 | `TDImpMaterial::FileRead` | 582 | insn 9 | 1 | open | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 27: 3 functions - regalloc

`regalloc | prologue | push esi  <>  push ebp | ours shorter`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::SetSpeedDirect` | 102 | insn 0 | 2 | limited | SimJP/SimJP.AActiveUnit.txt |
| 2 | `TKeySequence::GenerateKey` | 320 | insn 1 | 5 | limited | TRenderInterface/TRenderInterface.TDBase.txt |
| 3 | `TTextureFactory::Dump` | 378 | insn 1 | 1 | open | TRenderInterface/TRenderInterface.TTextureFactory.txt |

## Group 28: 3 functions - regalloc

`regalloc | body | mov bx, word [ebp + N]  <>  movzx ebx, word [ebp + N] | ours longer`  
Classifier: mov vs movzx of the same value (register width choice)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TResource::ctor` | 116 | insn 27 | 1 | open | TRenderInterface/TRenderInterface.TAnimation.txt |
| 2 | `TNullResource::ctor` | 122 | insn 27 | 1 | open | TRenderInterface/TRenderInterface.TAnimation.txt |
| 3 | `TShader::ctor` | 122 | insn 27 | 1 | open | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 29: 3 functions - regalloc

`regalloc | prologue | push esi  <>  push ebp | ours longer`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMission::StartTimer` | 116 | insn 1 | 4 | limited | SimJP/SimJP.AMission.txt |
| 2 | `TCString::FindReverse` | 154 | insn 1 | 3 | limited | TKernelInterface/TKernelInterface.TCString.txt |
| 3 | `TGUIElement::Assign` | 170 | insn 1 | 3 | limited | TGuiInterface/TGuiInterface.TGUIElement.txt |

## Group 30: 3 functions - regalloc

`regalloc | body | mov ebp, ecx  <>  mov esi, ecx | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIDisplayContext::PushClip` | 125 | insn 5 | 3 | limited | TGuiInterface/TGuiInterface.TGUIDisplayContext.txt |
| 2 | `TRenderInterface::SetAsLastChild` | 235 | insn 5 | 2 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |
| 3 | `TRandom::Isaac` | 589 | insn 5 | 4 | limited | TKernelInterface/TKernelInterface.TRandom.txt |

## Group 31: 3 functions - shrink-wrap

`shrink-wrap | prologue | sub esp, N  <>  push esi | ours longer`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSequence::dtor` | 169 | insn 4 | 5 | limited | TRenderInterface/TRenderInterface.TDBaseCalls2.txt |
| 2 | `TSequence::DeleteData` | 174 | insn 4 | 6 | limited | TRenderInterface/TRenderInterface.TDBaseCalls.txt |
| 3 | `TDImp::dtor` | 342 | insn 4 | 6 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 32: 3 functions - regalloc

`regalloc | body | mov edi, dword [esp + N]  <>  mov esi, dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TKeyframeLibrary::Create` | 170 | insn 6 | 2 | limited | TRenderInterface/TRenderInterface.TAnimationCalls.txt |
| 2 | `PPropertyValueArray::ctor` | 173 | insn 6 | 5 | limited | PPropertyParser/PPropertyParser.PPropertyValueCalls.txt |
| 3 | `TInputDXInterface::EnumerateDeviceCallback` | 688 | insn 5 | 1 | open | TInputDXInterface/TInputDXInterface.TInputDXInterface.txt |

## Group 33: 3 functions - branch

`branch | body | jne N  <>  jne N | ours longer`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIStyle::IsCompatibleWith` | 185 | insn 13 | 3 | limited | TGuiInterface/TGuiInterface.TGUIStyleCalls.txt |
| 2 | `TMaterialLibrary::LoadTexture` | 221 | insn 42 | 4 | limited | TRenderInterface/TRenderInterface.TMaterialLibrary.txt |
| 3 | `TNativeFile::Write` | 241 | insn 23 | 2 | open | TKernelInterface/TKernelInterface.TNativeFileCalls.txt |

## Group 34: 3 functions - shrink-wrap

`shrink-wrap | prologue | ret  <>  push edi | ours shorter`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIWindow::InitialiseStatic` | 3173 | insn 0 | 1 | open | TGuiInterface/TGuiInterface.TGUIWindowCalls.txt |
| 2 | `TGUIStyle::InitialiseStatic` | 4240 | insn 0 | 1 | open | TGuiInterface/TGuiInterface.TGUIStyle.txt |
| 3 | `TGUIWidget::InitialiseStatic` | 5213 | insn 0 | 1 | open | TGuiInterface/TGuiInterface.TGUIWidget.txt |

## Group 35: 2 functions - fp

`fp | prologue | fld dword [N]  <>  fld dword [R] | ours longer`  
Classifier: x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADynamics::SetFriction` | 20 | insn 1 | 2 | limited | SimJP/SimJP.ADynamics.txt |
| 2 | `TMatrix44::SetFromQuaternion` | 239 | insn 3 | 4 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 36: 2 functions - fp

`fp | prologue | fadd st(N)  <>  fmul dword [N] | ours longer`  
Classifier: x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFreeCamera::InputRotateRight` | 26 | insn 3 | 1 | open | SimJP/SimJP.AFreeCamera.txt |
| 2 | `AFreeCamera::InputRotateUp` | 26 | insn 3 | 1 | open | SimJP/SimJP.AFreeCamera.txt |

## Group 37: 2 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  fld dword [esp + N] | ours longer`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::CeilToInt` | 31 | insn 0 | 1 | open | TKernelInterface/TKernelInterface.TMath.txt |
| 2 | `TMath::FloorToInt` | 31 | insn 0 | 1 | open | TKernelInterface/TKernelInterface.TMath.txt |

## Group 38: 2 functions - regalloc

`regalloc | prologue | push ebx  <>  push ebp | same size`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TCString::MakeLower` | 32 | insn 0 | 2 | limited | TKernelInterface/TKernelInterface.TCString.txt |
| 2 | `TCString::MakeUpper` | 32 | insn 0 | 2 | limited | TKernelInterface/TKernelInterface.TCString.txt |

## Group 39: 2 functions - branch

`branch | prologue | jbe N  <>  ja N | ours longer`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AVisitorInterface::CanCheckForSteerInteraction` | 35 | insn 4 | 2 | open | SimJP/SimJP.AVisitorInterface.txt |
| 2 | `ATurretComponent::CanFireGun` | 38 | insn 4 | 3 | open | SimJP/SimJP.ATurretComponent.txt |

## Group 40: 2 functions - regalloc

`regalloc | prologue | push ebx  <>  push edi | ours longer`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitBuilding::GetHealthRatio` | 47 | insn 0 | 5 | limited | SimJP/SimJP.AUnitBuilding.txt |
| 2 | `TVector2::Normalise` | 76 | insn 0 | 1 | open | TKernelInterface/TKernelInterface.TVector2.txt |

## Group 41: 2 functions - shrink-wrap

`shrink-wrap | prologue | push ebx  <>  sub esp, N | ours longer`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AStaffController::GetWagesPerMonth` | 47 | insn 0 | 2 | limited | SimJP/SimJP.AStaffController.txt |
| 2 | `AParam::GetInt32` | 56 | insn 0 | 3 | limited | SimJP/SimJP.AActiveUnit.txt |

## Group 42: 2 functions - source

`source | prologue | fld dword [R + N]  <>  sub R, N | ours shorter`  
Classifier: different code - needs a source change

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASafariSteer::GetNormalisedFuelLeft` | 54 | insn 0 | 4 | limited | SimJP/SimJP.ASafariSteer.txt |
| 2 | `AUnitDinosaur::DecreaseRampageTime` | 71 | insn 0 | 2 | open | SimJP/SimJP.AUnitDinosaurRampage.txt |

## Group 43: 2 functions - fp

`fp | body | fld dword [R + N]  <>  fstp dword [R] | ours longer`  
Classifier: x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVector3::SetUnitVectorProjection` | 69 | insn 10 | 4 | limited | TKernelInterface/TKernelInterface.TVectorCalls.txt |
| 2 | `TVector3::SetVectorProjection` | 69 | insn 10 | 3 | limited | TKernelInterface/TKernelInterface.TVector3Calls.txt |

## Group 44: 2 functions - shrink-wrap

`shrink-wrap | prologue | sub esp, N  <>  push edi | ours longer`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TScheduler::dtor` | 74 | insn 0 | 2 | limited | TKernelInterface/TKernelInterface.TScheduler.txt |
| 2 | `TRenderInterface::FindDevice` | 504 | insn 0 | 2 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 45: 2 functions - regalloc

`regalloc | body | fld dword [esp + N]  <>  fld dword [ebp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TVector3::RotateX` | 75 | insn 12 | 3 | limited | TKernelInterface/TKernelInterface.TVector3.txt |
| 2 | `TVector4::RotateX` | 75 | insn 12 | 3 | limited | TKernelInterface/TKernelInterface.TVector4.txt |

## Group 46: 2 functions - regalloc

`regalloc | body | lea eax, [ebx + N]  <>  lea edx, [ebx + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TKeySequence::dtor` | 89 | insn 6 | 4 | limited | TRenderInterface/TRenderInterface.TDBase.txt |
| 2 | `TSkeleton::dtor` | 89 | insn 6 | 4 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 47: 2 functions - shrink-wrap

`shrink-wrap | prologue | push esi  <>  sub esp, N | ours shorter`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::FlushShadersRecurse` | 94 | insn 0 | 1 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |
| 2 | `TScheduler::CreateTask` | 233 | insn 4 | 1 | open | TKernelInterface/TKernelInterface.TSchedulerCalls.txt |

## Group 48: 2 functions - regalloc

`regalloc | body | lea edi, [ebp + N]  <>  lea edi, [ebp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderContext::GetWorldPlanes` | 118 | insn 12 | 1 | limited | TRenderInterface/TRenderInterface.TRenderContext.txt |
| 2 | `TRenderContext::GetWorldGuardPlanes` | 121 | insn 12 | 1 | limited | TRenderInterface/TRenderInterface.TRenderContext.txt |

## Group 49: 2 functions - regalloc

`regalloc | prologue | mov ebp, ecx  <>  mov esi, ecx | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIComponentInfo::AddElementName` | 126 | insn 4 | 5 | limited | TGuiInterface/TGuiInterface.TGUIComponentInfo.txt |
| 2 | `ASimJPHeightFieldGeneration::HeightBasedSmooth` | 500 | insn 4 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |

## Group 50: 2 functions - regalloc

`regalloc | prologue | push ebx  <>  push esi | ours longer`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSun::SetTheta` | 191 | insn 1 | 1 | limited | TRenderInterface/TRenderInterface.TEnvironment.txt |
| 2 | `TMath::SphereIntersectionPlanar` | 191 | insn 1 | 1 | open | TKernelInterface/TKernelInterface.TMath.txt |

## Group 51: 2 functions - regalloc

`regalloc | body | mov esi, dword [esp + N]  <>  mov ebx, dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrain::SetUIFlags` | 193 | insn 6 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPTerrain.txt |
| 2 | `ASimJPHeightFieldGeneration::CopyRegion` | 462 | insn 7 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGenerationCalls.txt |

## Group 52: 2 functions - sched

`sched | body | lea eax, [ebx + N]  <>  mov ecx, dword [ebx + N] | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIMenuBar::dtor` | 198 | insn 5 | 7 | limited | PGUICore/PGUICore.PGUIMenuBarCalls.txt |
| 2 | `PGUIMenuDialog::dtor` | 198 | insn 5 | 7 | limited | PGUICore/PGUICore.PGUIMenuDialog.txt |

## Group 53: 2 functions - regalloc

`regalloc | prologue | push ebp  <>  push esi | ours shorter`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSun::Set` | 212 | insn 1 | 1 | limited | TRenderInterface/TRenderInterface.TEnvironment.txt |
| 2 | `TMath::RayVsCircle3D` | 259 | insn 1 | 3 | limited | TKernelInterface/TKernelInterface.TMath.txt |

## Group 54: 2 functions - regalloc

`regalloc | body | mov ecx, dword [ebx + N]  <>  mov eax, dword [ebx + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIListBox::dtor` | 275 | insn 6 | 5 | limited | PGUICore/PGUICore.PGUIListBox.txt |
| 2 | `PGUITableBox::dtor` | 291 | insn 6 | 6 | limited | PGUICore/PGUICore.PGUITableBoxCalls.txt |

## Group 55: 2 functions - regalloc

`regalloc | body | mov ebx, ecx  <>  mov edi, ecx | ours shorter`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::CreateResource` | 278 | insn 5 | 2 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |
| 2 | `TRenderInterface::CreateResourceInPlace` | 299 | insn 5 | 2 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 56: 1 functions - regalloc

`regalloc | prologue | fld dword [ecx + N]  <>  fld dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMiniGameState::TimePenalty` | 21 | insn 0 | 2 | limited | SimJP/SimJP.AMiniGameState.txt |

## Group 57: 1 functions - regalloc

`regalloc | prologue | fld dword [eax + N]  <>  fld dword [edx + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AInteriorPath::GetTimeToEnd` | 21 | insn 3 | 2 | limited | SimJP/SimJP.AInteriorPath.txt |

## Group 58: 1 functions - branch

`branch | prologue | je N  <>  jne N | ours longer`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAxon::SetWeight` | 22 | insn 4 | 3 | open | SimJP/SimJP.AAxon.txt |

## Group 59: 1 functions - sched

`sched | prologue | fld dword [ecx + N]  <>  mov edx, N | ours longer`  
Classifier: same 6 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACorporateInfo::GetCurrentCEO` | 26 | insn 0 | 3 | limited | SimJP/SimJP.ACorporateInfo.txt |

## Group 60: 1 functions - sched

`sched | prologue | mov al, byte [ecx + N]  <>  fld dword [N] | ours longer`  
Classifier: same 4 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AFollowCamera::ConstMaxPitch` | 27 | insn 0 | 3 | limited | SimJP/SimJP.AFollowCamera.txt |

## Group 61: 1 functions - fp

`fp | prologue | fstp qword [R + N]  <>  fstp xword [R + N] | ours longer`  
Classifier: x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AAirSteer::GetMaxSpeed` | 28 | insn 3 | 2 | limited | SimJP/SimJP.AAirSteer.txt |

## Group 62: 1 functions - source

`source | prologue | mov R, dword [R + N]  <>  mov dword [R], N | ours longer`  
Classifier: different code - needs a source change

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnit::Imp_GetScreenName` | 29 | insn 2 | 1 | open | SimJP/SimJP.AUnit.txt |

## Group 63: 1 functions - branch

`branch | body | ja N  <>  jbe N | ours longer`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWeatherManager::GetWeatherInterp` | 29 | insn 5 | 3 | open | SimJP/SimJP.AWeatherManager.txt |

## Group 64: 1 functions - fp

`fp | prologue | fld dword [N]  <>  fmul st(N) | ours longer`  
Classifier: x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkinShaderHAL::QuickExp` | 31 | insn 2 | 1 | open | TSkinShaderD3D/TSkinShaderD3D.TSkinShaderHAL.txt |

## Group 65: 1 functions - fp

`fp | prologue | fld dword [R + N]  <>  fld dword [N] | ours longer`  
Classifier: x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ACommonBuildingComponent::AddSatChange` | 31 | insn 1 | 2 | limited | SimJP/SimJP.ACommonBuildingComponent.txt |

## Group 66: 1 functions - regalloc

`regalloc | prologue | push esi  <>  push ebp | same size`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRandom::GetInt` | 32 | insn 0 | 2 | limited | TKernelInterface/TKernelInterface.TRandom.txt |

## Group 67: 1 functions - sched

`sched | prologue | mov edx, dword [esp + N]  <>  shl eax, N | ours shorter`  
Classifier: same 6 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkinShaderHAL::SetTextureStages` | 35 | insn 1 | 1 | open | TSkinShaderD3D/TSkinShaderD3D.TSkinShaderHAL.txt |

## Group 68: 1 functions - branch

`branch | body | jae N  <>  jb N | ours longer`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AWeatherManager::GetWindStrengthAsMag` | 35 | insn 5 | 3 | open | SimJP/SimJP.AWeatherManager.txt |

## Group 69: 1 functions - sched

`sched | prologue | mov eax, dword [N]  <>  mov dword [ecx + N], N | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATurretComponent::SetState_UserControlled` | 36 | insn 1 | 2 | limited | SimJP/SimJP.ATurretComponent.txt |

## Group 70: 1 functions - source

`source | prologue | mov R, dword [R]  <>  sub R, N | ours shorter`  
Classifier: different code - needs a source change

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASteer::GetSpeedFromModifier` | 37 | insn 0 | 3 | open | SimJP/SimJP.ASteer.txt |

## Group 71: 1 functions - branch

`branch | prologue | je N  <>  je N | ours longer`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrainPreview::ShowTrees` | 41 | insn 3 | 1 | open | SimJP/SimJP.ASimJPTerrainPreview.txt |

## Group 72: 1 functions - shrink-wrap

`shrink-wrap | prologue | push esi  <>  mov edx, ecx | ours longer`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnitDinosaur::GetSpeciesRating` | 41 | insn 0 | 3 | limited | SimJP/SimJP.AUnitDinosaur.txt |

## Group 73: 1 functions - sched

`sched | prologue | mov dword [ebp], N  <>  mov dword [N], ebp | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARootStateController::ctor` | 42 | insn 4 | 1 | open | SimJP/SimJP.ARootStateControllerConstructor.txt |

## Group 74: 1 functions - fp

`fp | body | fmul dword [N]  <>  fdiv dword [N] | same size`  
Classifier: x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ADinoInfo::GetCommonRatingFromWorth` | 48 | insn 7 | 4 | limited | SimJP/SimJP.ADinoInfo.txt |

## Group 75: 1 functions - regalloc

`regalloc | prologue | fcom dword [N]  <>  fcom dword [N] | ours shorter`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATacMapCamera::InputRotateLeft` | 49 | insn 2 | 2 | open | SimJP/SimJP.ATacMapCamera.txt |

## Group 76: 1 functions - shrink-wrap

`shrink-wrap | prologue | push esi  <>  fld dword [esp + N] | ours longer`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::TruncToInt` | 52 | insn 0 | 4 | limited | TKernelInterface/TKernelInterface.TMath.txt |

## Group 77: 1 functions - regalloc

`regalloc | prologue | push ebx  <>  push edi | ours shorter`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TLineMeshHAL::ctor` | 53 | insn 0 | 1 | open | TLineShaderD3D/TLineShaderD3D.TLineShader.txt |

## Group 78: 1 functions - sched

`sched | body | inc ecx  <>  lea edx, [ebp + N] | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ResourceName::Compare` | 54 | insn 6 | 3 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 79: 1 functions - fp

`fp | body | fxch st(N)  <>  fld dword [N] | ours longer`  
Classifier: x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TAtmosphere::SetAtmHGg` | 62 | insn 12 | 1 | limited | TRenderInterface/TRenderInterface.TEnvironment.txt |

## Group 80: 1 functions - shrink-wrap

`shrink-wrap | prologue | push edi  <>  sub esp, N | ours longer`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AStaffController::GetMonthlyCost` | 62 | insn 0 | 2 | limited | SimJP/SimJP.AStaffController.txt |

## Group 81: 1 functions - regalloc

`regalloc | body | jmp N  <>  jmp N | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMemFile::Read` | 63 | insn 15 | 2 | limited | TKernelInterface/TKernelInterface.TKernelFiles.txt |

## Group 82: 1 functions - regalloc

`regalloc | body | mov ebp, dword [ecx]  <>  mov esi, dword [ecx] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGenericPool::ResetBlock` | 66 | insn 9 | 3 | limited | TKernelInterface/TKernelInterface.TPool.txt |

## Group 83: 1 functions - source

`source | prologue | inc R  <>  lea R, [R + N] | ours shorter`  
Classifier: different code - needs a source change

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainInterface::IncreaseVertexCacheTStamp` | 75 | insn 1 | 1 | open | TTerrainInterface/TTerrainInterface.TTerrainInterface.txt |

## Group 84: 1 functions - regalloc

`regalloc | prologue | push edi  <>  push esi | same size`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSphere::ComparePlane` | 80 | insn 0 | 3 | limited | TKernelInterface/TKernelInterface.TSphere.txt |

## Group 85: 1 functions - sched

`sched | body | mov edx, dword [ebx + N]  <>  fild qword [ebx] | ours longer`  
Classifier: same 5 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `THPTimer::Update` | 84 | insn 14 | 4 | limited | TKernelInterface/TKernelInterface.THPTimer.txt |

## Group 86: 1 functions - sched

`sched | body | mov eax, dword [eax + N]  <>  mov dword [esp + N], ecx | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::PointVsPlane3D` | 86 | insn 8 | 6 | limited | TKernelInterface/TKernelInterface.TMath.txt |

## Group 87: 1 functions - sched

`sched | body | xor edx, edx  <>  mov eax, dword [esi + N] | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGenericFifo::Create` | 89 | insn 20 | 1 | open | TKernelInterface/TKernelInterface.TFifo.txt |

## Group 88: 1 functions - regalloc

`regalloc | body | call N  <>  call N | same size`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PProperties::GetRequiredProperty` | 96 | insn 8 | 4 | limited | PPropertyParser/PPropertyParser.PPropertiesCalls.txt |

## Group 89: 1 functions - regalloc

`regalloc | prologue | push edi  <>  push ebx | ours shorter`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainInterface::DiscardSectionList` | 100 | insn 0 | 3 | limited | TTerrainInterface/TTerrainInterface.TTerrainInterface.txt |

## Group 90: 1 functions - sched

`sched | body | fxch st(N)  <>  mov edx, dword [ecx + N] | ours longer`  
Classifier: same 6 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::RotateVector` | 101 | insn 32 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 91: 1 functions - regalloc

`regalloc | body | mov eax, dword [ecx]  <>  mov edx, dword [ecx] | ours shorter`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ATarget::ctor` | 101 | insn 6 | 1 | open | SimJP/SimJP.ATargetConstructor.txt |

## Group 92: 1 functions - regalloc

`regalloc | prologue | mov edx, dword [esp + N]  <>  mov eax, dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::DestroyDyingResources` | 106 | insn 1 | 1 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 93: 1 functions - regalloc

`regalloc | prologue | push esi  <>  push ebx | ours longer`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::EnableScratchPad` | 107 | insn 0 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |

## Group 94: 1 functions - sched

`sched | body | mov edx, dword [ebx + N]  <>  mov dword [esp], eax | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::GetCapsuleZone` | 114 | insn 8 | 2 | limited | TKernelInterface/TKernelInterface.TMathCalls.txt |

## Group 95: 1 functions - shrink-wrap

`shrink-wrap | prologue | push ebp  <>  sub esp, N | ours longer`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AMission::TriggerConditionMet` | 121 | insn 1 | 2 | limited | SimJP/SimJP.AMission.txt |

## Group 96: 1 functions - regalloc

`regalloc | body | mov ebp, dword [esp + N]  <>  mov ebp, dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIHorizontalTripletComponent::GetPreferredSize` | 122 | insn 7 | 3 | limited | TGuiInterface/TGuiInterface.TGUIHorizontalTripletComponent.txt |

## Group 97: 1 functions - sched

`sched | body | fld dword [N]  <>  fld qword [esp + N] | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TAABox::ComparePlane` | 123 | insn 19 | 2 | limited | TKernelInterface/TKernelInterface.TAABox.txt |

## Group 98: 1 functions - regalloc

`regalloc | prologue | mov ebx, dword [esp + N]  <>  mov eax, dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::DestroyResourceTypeRecurse` | 127 | insn 4 | 1 | limited | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 99: 1 functions - sched

`sched | body | lea ebx, [ebp + N]  <>  mov bl, byte [ebp + N] | ours longer`  
Classifier: same 5 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AUnit::Deserialise` | 127 | insn 15 | 3 | limited | SimJP/SimJP.AUnitLoad.txt |

## Group 100: 1 functions - stack

`stack | prologue | sub R, N  <>  sub R, N | same size`  
Classifier: different stack frame size - a local too many/few, or a temporary the original keeps

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AActiveUnit::SetVariable` | 128 | insn 2 | 2 | open | SimJP/SimJP.AActiveUnit.txt |

## Group 101: 1 functions - sched

`sched | body | mov ecx, dword [ebx + N]  <>  lea eax, [ebx + N] | ours longer`  
Classifier: same 4 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TInputInterface::dtor` | 129 | insn 9 | 2 | limited | TInputInterface/TInputInterface.TInputInterface.txt |

## Group 102: 1 functions - sched

`sched | body | mov ecx, edx  <>  fld dword [eax + N] | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TScene::Update` | 132 | insn 13 | 1 | open | TRenderInterface/TRenderInterface.TScene.txt |

## Group 103: 1 functions - regalloc

`regalloc | body | mov ecx, ebp  <>  mov eax, ebp | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUITableBox::EnsureVisibleImpl` | 132 | insn 15 | 1 | open | PGUICore/PGUICore.PGUITableBoxCalls.txt |

## Group 104: 1 functions - regalloc

`regalloc | body | mov bx, word [edi + N]  <>  movzx ebx, word [edi + N] | ours longer`  
Classifier: mov vs movzx of the same value (register width choice)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMesh::ctor` | 133 | insn 27 | 1 | open | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 105: 1 functions - sched

`sched | body | lea edi, [edx + edx]  <>  mov ebx, dword [eax + N] | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::CalcPercentageLand` | 135 | insn 16 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |

## Group 106: 1 functions - sched

`sched | body | xor edi, edi  <>  mov edx, ebx | ours longer`  
Classifier: same 6 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainInterface::CacheSectionHeights` | 136 | insn 13 | 2 | limited | TTerrainInterface/TTerrainInterface.TTerrainInterface.txt |

## Group 107: 1 functions - sched

`sched | body | inc eax  <>  mov edx, dword [edi + N] | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSumOfMinterms::ctor` | 137 | insn 23 | 7 | limited | TKernelInterface/TKernelInterface.TSumOfMinterms.txt |

## Group 108: 1 functions - regalloc

`regalloc | body | fld dword [esp + N]  <>  fld dword [edi + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::RotateZ` | 138 | insn 11 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 109: 1 functions - regalloc

`regalloc | body | fstp st(N)  <>  fstp st(N) | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderContext::CullSphereToFrustum` | 139 | insn 50 | 1 | limited | TRenderInterface/TRenderInterface.TRenderContext.txt |

## Group 110: 1 functions - regalloc

`regalloc | body | mov bx, word [esi + N]  <>  movzx ebx, word [esi + N] | ours shorter`  
Classifier: mov vs movzx of the same value (register width choice)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMaterial::ctor` | 145 | insn 27 | 1 | open | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 111: 1 functions - source

`source | body | lea R, [R + N]  <>  mov R, dword [R + N] | ours longer`  
Classifier: different code - needs a source change

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ABuildingSteer::Serialise` | 147 | insn 37 | 1 | open | SimJP/SimJP.ABuildingSteer.txt |

## Group 112: 1 functions - regalloc

`regalloc | body | fld dword [esp + N]  <>  fld dword [edi + N] | ours shorter`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::RotateX` | 151 | insn 10 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 113: 1 functions - fp

`fp | body | fld dword [R]  <>  fmul dword [R] | ours longer`  
Classifier: x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::RaySegmentVsLine2D` | 152 | insn 9 | 1 | open | TKernelInterface/TKernelInterface.TMath.txt |

## Group 114: 1 functions - regalloc

`regalloc | prologue | mov eax, dword [esp + N]  <>  mov ecx, dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::TransformVector` | 152 | insn 0 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 115: 1 functions - sched

`sched | body | mov eax, dword [esp]  <>  mov edi, dword [esi + N] | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TProfiler::Stop` | 153 | insn 14 | 3 | limited | TKernelInterface/TKernelInterface.TProfiler.txt |

## Group 116: 1 functions - regalloc

`regalloc | prologue | push esi  <>  push ebx | ours shorter`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainDecalSection::dtor` | 154 | insn 0 | 4 | limited | TTerrainInterface/TTerrainInterface.THeightField.txt |

## Group 117: 1 functions - branch

`branch | body | je N  <>  jne N | same size`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMaterialLibrary::LoadTerrainMaterial` | 160 | insn 15 | 1 | limited | TRenderInterface/TRenderInterface.TMaterialLibrary.txt |

## Group 118: 1 functions - regalloc

`regalloc | body | mov ebp, ecx  <>  mov ebx, ecx | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PPropertyWriter::Put` | 164 | insn 5 | 2 | limited | PPropertyParser/PPropertyParser.PPropertyWriter.txt |

## Group 119: 1 functions - sched

`sched | body | mov ebp, dword [ecx + N]  <>  lea esi, [ebx*N] | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TInputDevice::StopRepeat` | 169 | insn 41 | 6 | limited | TInputInterface/TInputInterface.TInputDevice.txt |

## Group 120: 1 functions - sched

`sched | body | mov eax, dword [eax + N]  <>  mov dword [esp + N], edx | same size`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::LineVsLine2D` | 176 | insn 15 | 7 | limited | TKernelInterface/TKernelInterface.TMath.txt |

## Group 121: 1 functions - branch

`branch | body | jb N  <>  jae N | ours longer`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrain::GetUIFlags` | 177 | insn 9 | 3 | open | SimJPTerrain/SimJPTerrain.ASimJPTerrain.txt |

## Group 122: 1 functions - branch

`branch | body | je N  <>  je N | ours shorter`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TISOFile::ReadUnbuffered` | 180 | insn 16 | 4 | limited | TKernelInterface/TKernelInterface.TKernelFiles.txt |

## Group 123: 1 functions - regalloc

`regalloc | prologue | mov ebx, ecx  <>  mov esi, ecx | ours shorter`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::FindResource` | 181 | insn 4 | 1 | open | TRenderInterface/TRenderInterface.TRenderInterface.txt |

## Group 124: 1 functions - regalloc

`regalloc | body | mov dword [esp + N], ebx  <>  mov dword [esp + N], ebx | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ARangerControllerList::Deserialise` | 184 | insn 23 | 1 | open | SimJP/SimJP.ARangerControllerList.txt |

## Group 125: 1 functions - regalloc

`regalloc | prologue | mov ebp, dword [esp + N]  <>  mov edx, dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkeletonInstance::GetBoneTransformCurrent` | 190 | insn 4 | 1 | open | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 126: 1 functions - sched

`sched | body | mov edx, dword [esi + N]  <>  mov dword [esp], eax | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMath::ClosestPointOnLineOverTime2D` | 194 | insn 10 | 2 | limited | TKernelInterface/TKernelInterface.TMath.txt |

## Group 127: 1 functions - regalloc

`regalloc | body | mov ebx, dword [esp + N]  <>  mov ebp, dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TPile::RawAlloc` | 197 | insn 7 | 2 | limited | TKernelInterface/TKernelInterface.TPile.txt |

## Group 128: 1 functions - sched

`sched | body | inc esi  <>  movsx ebp, word [ecx + N] | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::EmphasizeCenter` | 201 | insn 54 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |

## Group 129: 1 functions - regalloc

`regalloc | prologue | fld st(N)  <>  fld st(N) | same size`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::Determinant4` | 208 | insn 3 | 2 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 130: 1 functions - sched

`sched | body | mov edx, dword [ebp + N]  <>  mov dword [esp], eax | ours longer`  
Classifier: same 5 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TQuaternion::RotateVector` | 209 | insn 8 | 4 | limited | TKernelInterface/TKernelInterface.TQuaternion.txt |

## Group 131: 1 functions - sched

`sched | body | mov eax, N  <>  mov dword [esp + N], ecx | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TInputDevice::StartRepeat` | 231 | insn 12 | 5 | limited | TInputInterface/TInputInterface.TInputDevice.txt |

## Group 132: 1 functions - regalloc

`regalloc | body | mov ebp, dword [esp + N]  <>  mov esi, dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPHeightFieldGeneration::AveragePoint` | 231 | insn 7 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPHeightFieldGeneration.txt |

## Group 133: 1 functions - regalloc

`regalloc | body | movzx edi, word [ebp + N]  <>  movzx esi, word [ebp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TSkeleton::CreateInstance` | 240 | insn 7 | 2 | limited | TRenderInterface/TRenderInterface.TAnimationCalls.txt |

## Group 134: 1 functions - regalloc

`regalloc | body | mov bx, word [esi + N]  <>  movzx ebx, word [esi + N] | ours longer`  
Classifier: mov vs movzx of the same value (register width choice)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TBone::ctor` | 247 | insn 27 | 1 | open | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 135: 1 functions - regalloc

`regalloc | body | mov edi, dword [esp + N]  <>  mov eax, dword [esp + N] | ours shorter`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TScheduler::DeleteTaskAtomic` | 248 | insn 6 | 2 | limited | TKernelInterface/TKernelInterface.TSchedulerDelete.txt |

## Group 136: 1 functions - sched

`sched | body | mov edx, dword [esp + N]  <>  lea ecx, [esp + N] | ours longer`  
Classifier: same 6 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTerrainObject::Render` | 249 | insn 16 | 1 | open | TRenderInterface/TRenderInterface.TTerrainObject.txt |

## Group 137: 1 functions - regalloc

`regalloc | body | mov edx, dword [ebx]  <>  mov ecx, dword [ebx] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::TransformPlane` | 259 | insn 7 | 3 | limited | TKernelInterface/TKernelInterface.TMatrix44Calls.txt |

## Group 138: 1 functions - regalloc

`regalloc | body | mov eax, dword [esp + N]  <>  mov edx, dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPRiverGeneration::Split` | 281 | insn 5 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPRiverGeneration.txt |

## Group 139: 1 functions - regalloc

`regalloc | prologue | push edi  <>  push esi | ours shorter`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrain::IsCoast` | 288 | insn 0 | 1 | open | SimJPTerrain/SimJPTerrain.ASimJPTerrain.txt |

## Group 140: 1 functions - branch

`branch | body | jle N  <>  jle N | ours longer`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIPropertySpec::ctor` | 290 | insn 49 | 1 | open | TGuiInterface/TGuiInterface.TGUIPropertySpec.txt |

## Group 141: 1 functions - source

`source | body | je N  <>  mov dword [R + N], N | ours shorter`  
Classifier: different code - needs a source change

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PGUIMenuTree::dtor` | 298 | insn 7 | 5 | limited | PGUICore/PGUICore.PGUIMenuTree.txt |

## Group 142: 1 functions - fp

`fp | body | fld dword [N]  <>  fld dword [R + N] | ours longer`  
Classifier: x87 difference (constant size / fadd vs fmul / spill)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `AParkTime::Serialise` | 305 | insn 71 | 2 | limited | SimJP/SimJP.AParkTime.txt |

## Group 143: 1 functions - shrink-wrap

`shrink-wrap | prologue | sub esp, N  <>  push edi | ours shorter`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::MakeRGBA` | 329 | insn 0 | 3 | limited | TRenderInterface/TRenderInterface.TAnimation.txt |

## Group 144: 1 functions - regalloc

`regalloc | prologue | mov edi, ecx  <>  mov esi, ecx | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TGUIPropertySpec::operator=` | 336 | insn 4 | 2 | limited | TGuiInterface/TGuiInterface.TGUIPropertySpec.txt |

## Group 145: 1 functions - sched

`sched | prologue | fld dword [edx + N]  <>  fld dword [edx] | ours longer`  
Classifier: same 3 instructions, different order/registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TMatrix44::MatToQuat` | 336 | insn 2 | 3 | limited | TKernelInterface/TKernelInterface.TMatrix44.txt |

## Group 146: 1 functions - branch

`branch | body | jae N  <>  jae N | ours shorter`  
Classifier: condition inverted - swap the if/else bodies (write the fall-through path first)

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrain::IsInRegion` | 337 | insn 22 | 2 | open | SimJPTerrain/SimJPTerrain.ASimJPTerrain.txt |

## Group 147: 1 functions - regalloc

`regalloc | body | mov ebx, esi  <>  mov ebp, ecx | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `ASimJPTerrain::PlaceRegion` | 354 | insn 35 | 2 | limited | SimJPTerrain/SimJPTerrain.ASimJPTerrain.txt |

## Group 148: 1 functions - regalloc

`regalloc | body | movzx eax, byte [N]  <>  movzx eax, byte [N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `PPropertyReader::Token2Value` | 394 | insn 6 | 1 | open | PPropertyParser/PPropertyParser.PPropertyReader.txt |

## Group 149: 1 functions - shrink-wrap

`shrink-wrap | prologue | sub esp, N  <>  push ebx | ours shorter`  
Classifier: callee-saved register saved in a different place

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TInputDevice::Latch` | 422 | insn 3 | 5 | limited | TInputInterface/TInputInterface.TInputDevice.txt |

## Group 150: 1 functions - regalloc

`regalloc | body | mov edi, dword [esi + N]  <>  mov ecx, dword [esi + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TTransformObject::Push` | 463 | insn 7 | 1 | open | TRenderInterface/TRenderInterface.TTransformObject.txt |

## Group 151: 1 functions - regalloc

`regalloc | body | lea ecx, [eax + N]  <>  lea ebx, [eax + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TKeySequence::GenerateCloseKey` | 491 | insn 9 | 5 | limited | TRenderInterface/TRenderInterface.TDBase.txt |

## Group 152: 1 functions - source

`source | body | mov dword [R + N], R  <>  mov R, R | ours longer`  
Classifier: different code - needs a source change

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TRenderInterface::CreateSystemResources` | 724 | insn 86 | 1 | open | TRenderInterface/TRenderInterface.TRenderInterfaceCalls.txt |

## Group 153: 1 functions - regalloc

`regalloc | body | fstp dword [esp + N]  <>  fstp dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TInputDeviceController::UpdateVirtualButtons` | 870 | insn 18 | 1 | open | TInputInterface/TInputInterface.TInputDeviceController.txt |

## Group 154: 1 functions - regalloc

`regalloc | prologue | push esi  <>  push edi | same size`  
Classifier: different callee-saved register pushed

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TDImp::MarkMeshSet` | 1040 | insn 0 | 4 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

## Group 155: 1 functions - regalloc

`regalloc | body | mov esi, dword [esp + N]  <>  mov ebp, dword [esp + N] | ours longer`  
Classifier: same instruction, different registers

| # | Function | Size | Diff at | Attempts | Status | Source |
|---|---|---|---|---|---|---|
| 1 | `TDImp::ImportKeySequence` | 1793 | insn 6 | 3 | limited | TRenderInterface/TRenderInterface.TDImp.txt |

