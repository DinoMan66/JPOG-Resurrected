# SimJP functions that wait for the decision about -Op

Written 2026-12-25, checked with clang and precheck.py, never built. Their original code shows signs of `-Op` (DEFERRED_DECISIONS.md, part B), so
without that option they cannot match and an attempt would only file them as compiler-limited. When the option is decided on: paste each one
back into the file named above it and build. The members and declarations they need are already in the headers.

### Src/SimJP/AActualStaffController.cpp | 0xe7ef0 | signs: jj
```cpp
void AActualStaffController::Imp_UpdateControl(float deltaTime)
{
    AStaffController::Imp_UpdateControl(deltaTime);
    if (AParkManager::GetParkTime()->IsNewQuarterSecond() && m_unk50 > 0)
    {
        m_unk50--;
    }
}
```

### Src/SimJP/AAirSteer.cpp | 0x22d340 | signs: neg
```cpp
void AAirSteer::ClipCoordsToMap(float& x, float& z) const
{
    const Toshi::THeightField* heightField = AParkManager::GetTerrain()->GetHeightField();
    unsigned int sizeX = heightField->GetFieldSizeX();
    unsigned int sizeZ = heightField->GetFieldSizeZ();
    Toshi::TMath::Clip(x, 0.1f, static_cast<float>(sizeX) - 0.1f);
    Toshi::TMath::Clip(z, 0.1f, static_cast<float>(sizeZ) - 0.1f);
}
```

### Src/SimJP/AAirSteer.cpp | 0x22d2b0 | signs: jj
```cpp
void AAirSteer::AttachArrival(const Toshi::TVector3& target, float distance)
{
    m_oArrivalTarget = target;
    ClipCoordsToMap(m_oArrivalTarget.x, m_oArrivalTarget.z);
    m_bHandleArrival = true;
    m_fUnk25C = 15.0f;
    m_fUnk260 = 0.0f;
    if (distance < 0.01f)
    {
        m_fArrivalDist = 0.01f;
    }
    else
    {
        m_fArrivalDist = distance;
    }
}
```

### Src/SimJP/AAnimatableObject.cpp | 0x252730 | signs: jj, neg
```cpp
void AAnimatableObject::SetModelSizeDeltaDecr(float delta, float minimum)
{
    m_pModelInstance->m_fSize -= delta;
    if (m_pModelInstance->m_fSize < minimum)
    {
        m_pModelInstance->m_fSize = minimum;
    }
    SetScaleDirect(m_pModelInstance->m_fSize);
}
```

### Src/SimJP/AAnimatableObject.cpp | 0x2526c0 | signs: jj
```cpp
void AAnimatableObject::SetModelSizeDeltaIncr(float delta, float maximum)
{
    m_pModelInstance->m_fSize += delta;
    if (m_pModelInstance->m_fSize > maximum)
    {
        m_pModelInstance->m_fSize = maximum;
    }
    else if (m_pModelInstance->m_fSize < 0.0001f)
    {
        m_pModelInstance->m_fSize = 0.0001f;
    }
    SetScaleDirect(m_pModelInstance->m_fSize);
}
```

### Src/SimJP/AAnimatableObjectAnimations.cpp | 0x251660 | signs: jj
```cpp
const AAnimationRef* AAnimatableObject::PlayAnimExplicit(OBJECT_ANIM_STATES state, unsigned int id, float weight, float speed, float loop, bool looping, float priority, float blendIn, float blendOut, float start, float end)
{
    if (id != 0)
    {
        AAnimationState* animState = m_pObjectType->GetState(state);
        AAnimationRef* animation = 0;
        PushAnim(m_oAnimations, &animation, animState, id, weight, speed, loop, looping, blendIn, blendOut, AAnimationRef::DEFAULT_LINKED_ANIM);
        return animation;
    }
    return 0;
}
```

### Src/SimJP/ACameraMoveChild.cpp | 0x110f40 | signs: jj
```cpp
void TimeScaleTransition::SetTimeScale(float timeScale)
{
    m_fTimeScale = timeScale;
    if (timeScale > Toshi::TMath::FLOATEPSILON)
    {
        m_fInverseTimeScale = 1.0f / timeScale;
    }
    else
    {
        m_fInverseTimeScale = 0.0f;
    }
}
```

### Src/SimJP/ACommonBuildingComponent.cpp | 0xee250 | signs: jj
```cpp
bool ACommonBuildingComponent::IsPathExitUnlocked(const AUnit& unit, int path)
{
    bool unlocked = true;
    if (path == 1 && (unit.GetUnitFlags() & 0x8000) && m_ucDinosaursInside == 0)
    {
        unlocked = false;
        float time = AParkManager::GetParkTime()->GetTotalParkTime();
        if (m_fCowerTime < 0.0f)
        {
            m_fCowerTime = time + g_8c4c4c;
        }
        else if (m_fCowerTime < time)
        {
            unlocked = true;
        }
    }
    return unlocked;
}
```

### Src/SimJP/ACommonBuildingComponent.cpp | 0xee2c0 | signs: xword
```cpp
void ACommonBuildingComponent::UnitExitedPath(AUnit& unit, int path)
{
    switch (path)
    {
    case 0:
        {
            float dirt = 1.0f - m_fCleanliness;
            CleanBuilding();
            static_cast<AUnitStaff&>(unit).HaveCleanedBuilding(static_cast<AUnitBuilding*>(m_pOwner->m_pUnit), dirt);
        }
        break;
    case 1:
        m_fCowerTime = -1.0f;
        break;
    }
}
```

### Src/SimJP/ACommonBuildingComponent.cpp | 0xee850 | signs: jj
```cpp
void ACommonBuildingComponent::SetToFullHealth()
{
    AUnit* building = m_pOwner->m_pUnit;
    if (building)
    {
        building->HealUnit(GetMaxHealth(), static_cast<AUnit::UnitHealType>(1), m_pOwner->m_pUnit);
    }
    if (m_fCleanliness < 0.5f)
    {
        m_fCleanliness = 0.5f;
    }
}
```

### Src/SimJP/ACommonBuildingComponent.cpp | 0xee4c0 | signs: neg
```cpp
void ACommonBuildingComponent::ObtainProfitFromVisitor(int income, int expense, AVisitorInterface& visitor)
{
    if (!static_cast<ACommonBuildingData*>(GetUnitStaticData())->m_bDelayedThroughput)
    {
        m_iTotalThroughput++;
        m_iNewMonthThroughput++;
        m_iQuarterThroughput++;
    }
    visitor.SpendCash(income);
    Toshi::TVector3 position = visitor.GetSteer().GetPosition();
    position.y -= 3.0f;
    HaveIncomeAndExpenseAtPosition(income, expense, position, static_cast<APlayerInfo::MoneyType>(2), static_cast<APlayerInfo::MoneyType>(5));
}
```

### Src/SimJP/ACommonBuildingComponent.cpp | 0xee550 | signs: neg
```cpp
void ACommonBuildingComponent::HaveIncomeAndExpense(int income, int expense, APlayerInfo::MoneyType incomeType, APlayerInfo::MoneyType expenseType)
{
    AUnit* building = m_pOwner->m_pUnit;
    Toshi::TVector3 position;
    building->GetSteer().GetPosition(position);
    float height = building->GetTrait(0x10) * 2.0f;
    position.y -= height;
    HaveIncomeAndExpenseAtPosition(income, expense, position, incomeType, expenseType);
}
```

### Src/SimJP/ACreatureSteerCommand.cpp | 0x23e080 | signs: jj
```cpp
float ACreatureSteer::GetSpeedRatio()
{
    if (m_pTraits->m_unk20 < Toshi::TMath::FLOATEPSILON)
    {
        return 0.0f;
    }
    float speed = static_cast<float>(sqrt(Toshi::TVector3::DotProduct(m_unkA0, m_unkA0)));
    return speed / m_pTraits->m_unk20;
}
```

### Src/SimJP/ACreatureSteerCommand.cpp | 0x23ca30 | signs: jj
```cpp
void ACreatureSteer::ObjectObstructedPush(unsigned char& obstructed, unsigned char sides, Toshi::TVector2& push)
{
    if (push.x < 0.0f && (sides & 0x22))
    {
        obstructed |= 0x20;
        push.x = 0.0f;
    }
    if (push.y < 0.0f && (sides & 0x88))
    {
        obstructed |= 0x80;
        push.y = 0.0f;
    }
}
```

### Src/SimJP/ACreatureSteerCommand.cpp | 0x239cb0 | signs: jj
```cpp
void ACreatureSteer::HardAvoidWorld(ASteerManager& steerManager, float deltaTime)
{
    if (m_eVehicleType == 0)
    {
        HardAvoidWorldAsSphere(steerManager, m_pTraits->m_unk04);
    }
    else if (m_eVehicleType == 1)
    {
        HardAvoidWorldAsSphere(steerManager, m_pTraits->m_unk04 + m_pTraits->m_unk08);
    }
}
```

### Src/SimJP/ADriveGroupDrives.cpp | 0x8fe80 | signs: jj
```cpp
// The highest of the given drive values
ADriveValue __cdecl ADriveGroup::Max(unsigned int count, ...)
{
    va_list arguments;
    va_start(arguments, count);
    ADriveValue highest = va_arg(arguments, ADriveValue);
    for (int i = 1; i < static_cast<int>(count); i++)
    {
        ADriveValue value = va_arg(arguments, ADriveValue);
        if (value.m_fValue > highest.m_fValue)
        {
            highest = value;
        }
    }
    va_end(arguments);
    return highest;
}
```

### Src/SimJP/ADriveGroupDrives.cpp | 0x8fe30 | signs: jj
```cpp
// Keeps the last value while the new one stays between the two limits
ADriveValue ADriveGroup::Hysteresis(ADrive& drive, float low, float high)
{
    ADriveValue result = drive.GetDriveValue();
    if (result.m_fValue < low || result.m_fValue > high)
    {
        drive.SetLastDriveValue(result.m_fValue);
    }
    else
    {
        result.m_fValue = drive.GetLastDriveValue();
    }
    return result;
}
```

### Src/SimJP/ADriveGroupDrives.cpp | 0x8ffd0 | signs: jj
```cpp
ADriveValue ADriveGroup::Clamp(const ADriveValue& value, float maximum)
{
    ADriveValue result;
    result.m_uiIDX = value.m_uiIDX;
    if (value.m_fValue > maximum)
    {
        result.m_fValue = maximum;
    }
    else
    {
        result.m_fValue = value.m_fValue;
    }
    return result;
}
```

### Src/SimJP/ADriveGroupDrives.cpp | 0x90010 | signs: jj
```cpp
ADriveValue ADriveGroup::Threshold(const ADriveValue& value, float threshold)
{
    ADriveValue result;
    result.m_uiIDX = value.m_uiIDX;
    if (value.m_fValue > threshold)
    {
        result.m_fValue = value.m_fValue;
    }
    else
    {
        result.m_fValue = 0.0f;
    }
    return result;
}
```

### Src/SimJP/AFollowCamera.cpp | 0x113e50 | signs: xword
```cpp
void AFollowCamera::SetFollowDistance()
{
    if (AParkManager::GetUnitSelection()->GetSelectedUnit())
    {
        float distance = GetDesiredDist();
        Toshi::TMath::Clip(distance, ConstMinDistance(), ConstMaxDistance());
        SetDistance(distance, true);
    }
}
```

### Src/SimJP/AFollowCamera.cpp | 0x1140b0 | signs: neg
```cpp
float AFollowCamera::ConstMinAltitude() const
{
    AUnit* unit = AParkManager::GetUnitSelection()->GetSelectedUnit();
    if (unit)
    {
        return 2.0f - unit->GetTrait(9);
    }
    return AWorldCamera::ConstMinAltitude();
}
```

### Src/SimJP/AFossilHuntDigSite.cpp | 0x191a00 | signs: jj
```cpp
void AFossilHuntDigSite::ResetDig()
{
    m_fDigProgress = 0.0f;
    if (m_iAllocatedTeams > 0)
    {
        m_fDigStartTime = AParkManager::GetParkTime()->GetTotalParkTime();
        m_fCompletionTime = m_fDigStartTime + m_fSiteCost / m_iAllocatedTeams;
    }
}
```

### Src/SimJP/AHatcheryComponent.cpp | 0x105de0 | signs: jj
```cpp
void AHatcheryComponent::PlayFeedingAnimation()
{
    float time = AParkManager::GetParkTime()->GetTotalParkTime();
    if (m_bDinoPopControlEnabled)
    {
        return;
    }
    if (time >= m_fLastAuxPlayTime + m_fAuxPlayTimePeriod)
    {
        m_fLastAuxPlayTime = time;
        int item;
        if (m_eCurrentDinoClass == 2 || m_eCurrentDinoClass == 3)
        {
            item = m_iCarnAuxPlayItem;
        }
        else
        {
            item = m_iHerbAuxPlayItem;
        }
        if (item != -1)
        {
            AAuxAestheticComponent* component = static_cast<AAuxAestheticComponent*>(
                static_cast<AVisibleUnit*>(m_pOwner->m_pUnit)->GetComponent(AAuxAestheticComponent::m_sClass));
            if (component)
            {
                component->PlayItem(item);
            }
        }
    }
}
```

### Src/SimJP/AInteriorPath.cpp | 0x2232b0 | signs: jj, neg
```cpp
void AInteriorPath::QueueUser(AUnit& unit, AUserData& user)
{
    if (!(m_pData->m_usFlags & 2) && !user.GetFlag((AUserData::Flag)2) && m_pData->m_pAnimation)
    {
        m_fCurrentQueueStop = m_pData->m_pAnimation->m_fDuration - Toshi::TMath::FLOATEPSILON - m_pData->m_fQueueSpacing;
        m_pQueueUnit = unit.m_oProxy;
        user.SetFlag((AUserData::Flag)2);
        UnitEnqueue(unit, user);
    }
}
```

### Src/SimJP/AInteriorPath.cpp | 0x224190 | signs: jj
```cpp
bool AInteriorPath::IsPathNonFull(AUnitBuilding& building)
{
    if (m_pData->m_pAnimation && m_fCurrentQueueStop < 0.0f)
    {
        return false;
    }
    return !IsPathNumUsersFull(building);
}
```

### Src/SimJP/ALinkedAnimation.cpp | 0xe6860 | signs: jj
```cpp
void ALinkedAnimation::PathUserExit(AUnit&, int)
{
    if (m_fEndWaitPeriod > 0.0f)
    {
        m_fUnk1C = m_fEndWaitPeriod + AParkManager::GetParkTime()->GetTotalParkTime();
    }
    else if (!m_oEndAnimation->IsEmpty() && !IsAnimationPlaying(m_oEndAnimation))
    {
        PlayAnimation(m_oEndAnimation, false, false);
    }
}
```

### Src/SimJP/ALinkedAnimation.cpp | 0xe67b0 | signs: jj
```cpp
void ALinkedAnimation::Update(float)
{
    if (m_fUnk1C >= 0.0f && m_fUnk1C <= AParkManager::GetParkTime()->GetTotalParkTime())
    {
        m_fUnk1C = -1.0f;
        if (!m_oEndAnimation->IsEmpty() && !IsAnimationPlaying(m_oEndAnimation))
        {
            PlayAnimation(m_oEndAnimation, false, true);
        }
    }
}
```

### Src/SimJP/AMessagePopupStatePopup.cpp | 0x18d0f0 | signs: jj, neg, stld
```cpp
bool AMessagePopupState::OnUpdate(float deltaTime)
{
    if (m_unk74 == true)
    {
        m_fTimeOut -= deltaTime;
        if (m_fTimeOut <= 0.0f)
        {
            RemoveSelf();
            return true;
        }
    }
    return AModalDialogState::OnUpdate(deltaTime);
}
```

### Src/SimJP/AMiniGameState.cpp | 0x14c440 | signs: jj, neg, stld
```cpp
float AMiniGameState::GetTimeLeft() const
{
    float time = GetCurTime();
    if (time >= m_fEndTime)
    {
        return 0.0f;
    }
    return m_fEndTime - time;
}
```

### Src/SimJP/ARootStateController.cpp | 0x18e840 | signs: jj
```cpp
bool ARootStateController::OnUpdate(float deltaTime)
{
    if (m_pBaseAppState)
    {
        ARootState& state = m_pBaseAppState->GetCurrent();
        AGUIGameHUD& hud = state.m_oHUDState;
        if (hud.m_fHintEndTime > 0.0f && g_oTheApp.GetRootTask()->GetScheduler()->GetCurrentTime() > hud.m_fHintEndTime)
        {
            hud.SetHintMessage(Toshi::TLString(), 0.0f);
        }
        state.OnUpdate(deltaTime);
    }
    if (m_iTransitionSound != -1)
    {
        ASoundManager::GetInstance()->PlaySound(m_iTransitionSound);
        m_iTransitionSound = -1;
    }
    return true;
}
```

### Src/SimJP/ASafariSteer.cpp | 0x241330 | signs: jj, neg
```cpp
void ASafariSteer::IncreaseVelocity(float targetSpeed, float deltaTime)
{
    if (m_fSpeed <= targetSpeed)
    {
        m_fSpeed += deltaTime * m_pTraits->m_unk24;
    }
    else if (m_fSpeed > targetSpeed)
    {
        m_fSpeed -= deltaTime * m_pTraits->m_unk28;
    }
}
```

### Src/SimJP/ASingleAnimInteraction.cpp | 0x249df0 | signs: jj
```cpp
bool ASingleAnimInteraction::IsFinished(ASteer* steer)
{
    return m_iState == 2 && m_unk2C <= 0.0f;
}
```

### Src/SimJP/ASomaAxons.cpp | 0x266a40 | signs: jj
```cpp
void ASoma::AdjustInputWeights(float rate, float momentum)
{
    for (Toshi::TNodeList<AAxonNode>::Iterator it = m_oInputs.Begin(); it != Toshi::TNodeList<AAxonNode>::Iterator(m_oInputs.End()); ++it)
    {
        it->m_pAxon->AdjustWeight(rate, momentum);
    }
}
```

### Src/SimJP/ATacMapCamera.cpp | 0x83550 | signs: jj, neg
```cpp
void ATacMapCamera::InputPushLeft(float amount)
{
    if (amount != 0.0f)
    {
        Toshi::TVector3 focalPoint = GetFocalPoint();
        focalPoint.x -= scm_fPushSpeed * amount;
        SetFocalPoint(focalPoint, false);
    }
}
```

### Src/SimJP/ATacMapCamera.cpp | 0x834f0 | signs: jj
```cpp
void ATacMapCamera::InputPushRight(float amount)
{
    if (amount != 0.0f)
    {
        Toshi::TVector3 focalPoint = GetFocalPoint();
        focalPoint.x += scm_fPushSpeed * amount;
        SetFocalPoint(focalPoint, false);
    }
}
```

### Src/SimJP/ATacMapCamera.cpp | 0x83490 | signs: jj
```cpp
void ATacMapCamera::InputPushBackwards(float amount)
{
    if (amount != 0.0f)
    {
        Toshi::TVector3 focalPoint = GetFocalPoint();
        focalPoint.z += scm_fPushSpeed * amount;
        SetFocalPoint(focalPoint, false);
    }
}
```

### Src/SimJP/ATacMapCamera.cpp | 0x83430 | signs: jj
```cpp
void ATacMapCamera::InputPushForwards(float amount)
{
    if (amount != 0.0f)
    {
        Toshi::TVector3 focalPoint = GetFocalPoint();
        focalPoint.z += scm_fPushSpeed * amount;
        SetFocalPoint(focalPoint, false);
    }
}
```

### Src/SimJP/ATerraformPreset.cpp | 0x165ef0 | signs: jj
```cpp
void ATerraformPreset::GetEndPoint()
{
    m_oEndPoint = g_oTheApp.GetRootTask()->GetGameController()->GetTarget()->GetTargettedTerrain();
    if (m_oEndPoint.x == m_oStartPoint.x)
    {
        m_oEndPoint.x += 7.0f;
    }
    if (m_oEndPoint.z == m_oStartPoint.z)
    {
        m_oEndPoint.z += 7.0f;
    }
}
```

### Src/SimJP/ATreeDistributionRegion.cpp | 0x1d8910 | signs: jj
```cpp
// The point that the last search returned; the squares repeat beyond the edge of the grid
void ATreeDistribution::GetCurType2Pos(Toshi::TVector3& position)
{
    position.x = m_pType2Points[m_usSquarePoint - 1].m_fX;
    position.z = m_pType2Points[m_usSquarePoint - 1].m_fZ;
    if (m_ucSquareX >= m_usNumSquares)
    {
        position.x += (m_usNumSquares << m_usSquareShift) * (m_ucSquareX >> (m_usSquareShift + 1));
    }
    if (m_ucSquareY >= m_usNumSquares)
    {
        position.z += (m_usNumSquares << m_usSquareShift) * (m_ucSquareY >> (m_usSquareShift + 1));
    }
}
```

### Src/SimJP/ATriggerManagerList.cpp | 0x2acc80 | signs: jj
```cpp
bool ATriggerManager::OnUpdate(float)
{
    for (Toshi::TNodeList<ATrigger>::Iterator it = m_oTriggers.Begin(); it != Toshi::TNodeList<ATrigger>::Iterator(m_oTriggers.End()); ++it)
    {
        if (it->IsTriggered())
        {
            ATriggerEvent event;
            it->m_oEventEmitter.Throw(&event);
        }
    }
    return true;
}
```

### Src/SimJP/AUnitBuilding.cpp | 0xc45b0 | signs: stld, xword
```cpp
AUnitBuilding::FacingDirection __stdcall AUnitBuilding::ConvertVectorToFacing(const Toshi::TVector3& direction)
{
    float closest = 0.0f;
    int facing = 0;
    for (int i = 0; i < 8; i++)
    {
        float dot = Toshi::TVector3::DotProduct(direction, ConvertFacingToVector(static_cast<FacingDirection>(i)));
        if (closest < dot)
        {
            facing = i;
            closest = dot;
        }
    }
    return static_cast<FacingDirection>(facing);
}
```

### Src/SimJP/AUnitDinosaur.cpp | 0xcc1b0 | signs: jj
```cpp
void AUnitDinosaur::Vaccinate(unsigned int type)
{
    float months = g_d0e3d4[type].m_fDuration;
    if (months < 0.0f)
    {
        m_afVaccinationEndTime[type] = -1.0f;
    }
    else
    {
        m_afVaccinationEndTime[type] = months * AParkManager::GAMEMONTHS_TO_ACTUALSECONDS + AParkManager::GetParkTime()->GetTotalParkTime();
    }
    if (type == m_uiDisease)
    {
        m_uiDisease = 0;
    }
    m_afVar[8] = 0.0f;
    AUnitManager::GetUnitManager()->GetDiseaseManager()->Update(0.0f);
}
```

### Src/SimJP/AUnitDinosaur.cpp | 0xcc510 | signs: jj
```cpp
bool AUnitDinosaur::IsVaccinated(DISEASE_TYPES type) const
{
    bool vaccinated = false;
    if (type != 0)
    {
        float endTime = m_afVaccinationEndTime[type];
        if (endTime < 0.0f)
        {
            vaccinated = true;
        }
        else
        {
            vaccinated = AParkManager::GetParkTime()->GetTotalParkTime() < endTime;
        }
    }
    return vaccinated;
}
```

### Src/SimJP/AUnitHelicopter.cpp | 0xd17f0 | signs: jj
```cpp
bool AUnitHelicopter::OnWeatherChanged(AWeatherManager*, AWeatherManager::AWeatherChangedEvent* event)
{
    if (event->m_eWeather == 1 || event->m_eWeather == 2 || event->m_eWeather == 3)
    {
        m_pSteer->SetSpeedModifier(g_8c51f0);
    }
    else
    {
        m_pSteer->SetSpeedModifier(1.0f);
    }
    m_bHotWeather = event->m_eWeather == 4;
    return true;
}
```

### Src/SimJP/AUnitTerritory.cpp | 0xa4c50 | signs: jj, neg, stld
```cpp
float AUnitTerritory::GetTerritoryRating(const Toshi::TVector3& position)
{
    float rating = 0.0f;
    if (m_fRadiusSq > 0.0f)
    {
        Toshi::TVector3 offset = m_oCentre;
        offset.Subtract(position);
        float distanceSq = Toshi::TVector3::DotProduct(offset, offset);
        if (distanceSq < m_fRadiusSq)
        {
            rating = 1.0f - distanceSq * m_unk34;
        }
        else
        {
            rating = 0.0f;
        }
    }
    return rating;
}
```

### Src/SimJP/AUnitVehicle.cpp | 0xd6cb0 | signs: jj
```cpp
bool AUnitVehicle::BeepHorn()
{
    if (m_fTimeSinceHorn >= m_fHornInterval && !IsUnitDead())
    {
        PlaySound_Horn();
        m_fTimeSinceHorn = 0.0f;
        m_fHornInterval = g_oTheApp.GetRootTask()->GetRandom().GetFloat() * m_fMinHornBeepDelta + m_fMinHornBeepDelta;
        static_cast<ASafariSteer*>(m_pSteer)->SetFlag(static_cast<ASafariSteer::JeepFlags>(0x100));
        return true;
    }
    return false;
}
```

### Src/SimJP/AVisComponent.cpp | 0xf7e60 | signs: xword
```cpp
void AVisComponent::Imp_UpdateControl(float deltaTime)
{
    float rate = static_cast<AVisData*>(GetUnitStaticData())->GetDegTimeRate();
    if (rate > Toshi::TMath::FLOATEPSILON)
    {
        GetOwnerBuilding()->GetCommonBuildingComponent()->AddDirtiness(rate * deltaTime);
    }
}
```

### Src/SimJP/AVisSafariComponent.cpp | 0xfe700 | signs: jj
```cpp
void AVisSafariComponent::GetNonviolentExperience(PPropertyValue& value)
{
    value = m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(static_cast<AQualities::QualityTypes>(1));
}
```

### Src/SimJP/AVisSafariComponent.cpp | 0xfe6a0 | signs: jj
```cpp
void AVisSafariComponent::GetViolentExperience(PPropertyValue& value)
{
    value = m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(static_cast<AQualities::QualityTypes>(0));
}
```

### Src/SimJP/AVisSafariComponent.cpp | 0xfe640 | signs: jj
```cpp
void AVisSafariComponent::GetEnvironmentExperience(PPropertyValue& value)
{
    value = m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(static_cast<AQualities::QualityTypes>(2));
}
```

### Src/SimJP/AVisSafariComponent.cpp | 0xd9780 | signs: jj
```cpp
float AVisSafariComponent::GetDinoQuality(AQualities::QualityTypes type) const
{
    return m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(type);
}
```

### Src/SimJP/AWeatherManager.cpp | 0x1f4bd0 | signs: neg
```cpp
void AWeatherManager::ReInit()
{
    if (m_eFadeIn < 0)
    {
        m_eFadeIn = m_eCurrentWeather;
    }
    UpdateFadeLighting();
    if (m_pSky && m_pSky->GetClouds())
    {
        m_pSky->GetClouds()->m_fFarDistance = ARootTask::GetFarClip() - 70.0f;
    }
}
```

### Src/SimJP/AWindowsSoundOptionsDialogVolume.cpp | 0x17f9d0 | signs: xword
```cpp
bool __stdcall AWindowsSoundOptionsDialog::OnAmbientVolumeValueChange(AWindowsSoundOptionsDialog* dialog, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event)
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    g_oTheApp.GetRootTask()->GetSoundSystem()->SetAmbientVolume(event->m_oValue.GetFloat());
    soundManager->SetVolume(dialog->m_iSFXSample, 1.0f);
    soundManager->SerialiseOptions(*AOptions::GetOptions());
    return true;
}
```

### Src/SimJP/AWorldCamera.cpp | 0x128c70 | signs: xword
```cpp
// The same speed at every distance: both ends of the range are 2
float AWorldCamera::GetRotateSpeed() const
{
    return Toshi::TMath::LERP(2.0f, 2.0f, (GetDistance() - ConstMinDistance()) / (ConstMaxDistance() - ConstMinDistance()));
}
```

### Src/SimJP/AWorldCamera.cpp | 0x128090 | signs: xword
```cpp
const ACamera& AWorldCamera::operator=(const ACamera& other)
{
    const ACamera& copy = ACamera::operator=(other);
    SetCameraFlags();
    SetFieldOfView(other.GetFieldOfView());
    Toshi::TMath::Clip(m_fTargetDistance, ConstMinDistance(), ConstMaxDistance());
    return copy;
}
```

## Written and built, but waiting all the same (round 980)

Their original has `fstp xword [esp+n]` / `fld xword [esp+n]` (a 10-byte spill of a float). That is a sign of `-Op` as well: 461 unwritten SimJP functions
have it and only 1 matched one. The source stays in `Src\SimJP`; do not spend a second attempt on these before the decision:
SetWeapon, Imp_UpdateControl, UnitExitedPath (both), SetFollowDistance, AWorldCamera::operator=, DoScopeCameraZoom, ShootWeapon, ReloadWeapon,
OnAmbientVolumeValueChange, Imp_Command_SetPushed. SetRender divides by a constant with `fdiv` (the sign found earlier).

### Src/SimJP/ASafariSteerSpeed.cpp (new file; needs `extern AApplication g_oTheApp;` and fabs) | 0x23e830 | signs: jj, neg, strong
```cpp
void ASafariSteer::Brake()
{
    float deltaTime = g_oTheApp.GetRootTask()->GetScheduler()->GetCurrentTimeDelta();
    if (m_fSpeed < 0.0f)
    {
        m_fSpeed += m_pTraits->m_fDeceleration * deltaTime;
    }
    else if (m_fSpeed > 0.0f)
    {
        m_fSpeed -= m_pTraits->m_fDeceleration * deltaTime;
    }
    if (static_cast<float>(fabs(m_fSpeed)) <= m_pTraits->m_fDeceleration)
    {
        m_fSpeed = 0.0f;
    }
}
```

### Src/SimJP/ASafariSteerSpeed.cpp | 0x241390 | signs: jj, neg, strong
```cpp
// the same as IncreaseVelocity, driving backwards
void ASafariSteer::DecreaseVelocity(float targetSpeed, float deltaTime)
{
    if (m_fSpeed >= -targetSpeed)
    {
        m_fSpeed -= m_pTraits->m_fAcceleration * deltaTime;
    }
    else if (m_fSpeed < -targetSpeed)
    {
        m_fSpeed += m_pTraits->m_fDeceleration * deltaTime;
    }
}
```

### Src/SimJP/AHQualities.cpp (declare `virtual float GetValue(QualityTypes) const;` protected in AHQualities; externs g_8c4f0c, g_8c4f10) | 0x26f3a0 | signs: jj
```cpp
// with a specialised quality set, that one is scaled up and the others are capped and scaled
float AHQualities::GetValue(QualityTypes type) const
{
    if (m_iSpecialisedQuality == -1)
    {
        return m_afValues[type];
    }
    if (m_iSpecialisedQuality != type)
    {
        return Toshi::TMath::Min(m_afValues[type], 1.0f) * g_8c4f10;
    }
    return g_8c4f0c * m_afValues[type];
}
```

### Src/SimJP/AUnitAestheticBoostEffect.cpp (friend in AVisitorInterface; includes AParkManager.h, AVisitorInterface.h, AWeatherManager.h) | 0x99660 | signs: jj
```cpp
// no boost in rain (1) or storms (2), and only to visitors in state 0
void AUnitAestheticBoostEffect::ApplyEffect(AVisitorInterface* visitor, bool requireFlag2)
{
    if (!IsActive())
    {
        return;
    }
    if (requireFlag2 && !(m_ucFlags & 2))
    {
        return;
    }
    if (m_fAestheticBoost > 0.0f && visitor->m_cState == 0)
    {
        int weather = AParkManager::GetWeatherManager()->GetCurrentWeather();
        if (weather != 1 && weather != 2)
        {
            visitor->ApplyAestheticBoost(m_fAestheticBoost);
        }
    }
}
```

<!-- added by the cloud session, round 996 (Dec 26): written, prechecked, then taken out of the round for their -Op signs -->

### SimJP/AUnitTerritorySave.cpp | 0xa4f60 | signs: fstp/fld
```cpp
bool AUnitTerritory::Deserialise(ASaveData& data)
{
    data.StartSubSection("Territory");
    data.GetValue("Pos", m_oCentre);
    data.GetValue("Radius", m_fRadius);
    float radiusSq = m_fRadius * m_fRadius;
    m_fRadiusSq = radiusSq;
    m_unk34 = (radiusSq == 0.0f) ? 1.0f : 1.0f / radiusSq;
    data.GetValue("Rating", m_fRating);
    data.GetValue("LastPos", m_oDecalCentre);
    int count;
    data.GetValue("NumFactors", count);
    m_oFactors.DeleteAll();
    for (int i = 0; i < count; i++)
    {
        ATerritoryFactor* factor = new ATerritoryFactor;
        unsigned int type;
        data.GetValue("Type", type);
        factor->m_eFactor = static_cast<TERRITORY_FACTORS>(type);
        data.GetValue("Pos", factor->m_oPosition);
        data.GetValue("Radius", factor->m_fWeight);
        data.GetValue("Rating", factor->m_fRating);
        InsertFactorSorted(factor);
    }
    data.EndSubSection("Territory");
    return true;
}
```

### SimJP/AActiveUnit.cpp | 0xa7340 | signs: jj
```cpp
bool AActiveUnit::SerialiseTest()
{
    AParams params;
    if (m_pAttachLocator)
    {
        m_pAttachLocator->ReleaseLocator();
        m_pAttachLocator = 0;
    }
    ResetBehaviours();
    m_pAnimatableObject->ClearAll();
    SetSimLOD(static_cast<AUnitLOD>(0));
    m_uiUnitFlags = 0x1E0;
    DeleteAllCommands(params);
    m_oTargetPosition.x = 1.0f;
    m_oTargetPosition.y = 1.0f;
    m_oTargetPosition.z = 1.0f;
    m_iRand = 0;
    m_oTargetedUnit = 0;
    m_pSteer->ClearTarget();
    m_pSteer->StopSteeringEffect();
    m_pSteer->Command_StandStill();
    m_pSteer->Imp_Command_None();
    m_pSteer->SetSpeed(0.0f);
    m_oActionUnit = 0;
    m_unk148 = Toshi::TVector3::VEC_ZERO;
    m_unk154 = Toshi::TVector3::VEC_ZERO;
    m_iSteerEffect = 0;
    m_uiActiveFlags &= ~0x1F;
    return true;
}
```

### SimJP/AActiveUnitTargets.cpp | 0xa7c00 | signs: fnstcw, xword spill, jj
```cpp
bool AActiveUnit::JoinFlock(AUnit& unit)
{
    if (!unit.IsA(AActiveUnit::m_sClass))
    {
        return false;
    }
    AActiveUnit* other = static_cast<AActiveUnit*>(&unit);
    AFlock* flock = other->GetFlock();
    if (flock && GetFlock() == flock)
    {
        return true;
    }
    LeaveFlock();
    AFlockManager* manager = m_pUnitManager->GetFlockManager();
    // The other unit has no flock yet: it starts one and leads it
    if (!flock)
    {
        flock = manager->CreateFlock();
        flock->Create(static_cast<AFlock::FLOCK_MODES>(1), other->GetTrait(0x2A), other->GetTrait(0x2B), other->GetTrait(0x2C), static_cast<int>(other->GetTrait(0x29)));
        other->SetFlock(flock);
        manager->JoinFlock(flock, other->m_uiUID);
        flock->SetAlpha(other->m_uiUID);
    }
    bool joined = manager->JoinFlock(flock, m_uiUID);
    if (joined == true)
    {
        SetFlock(flock);
        const AUnit* alpha = flock->GetAlphaUnit();
        if (alpha)
        {
            const float* inputs = GetNNPerception()->GetInputs();
            float difference = -alpha->GetNNPerception()->GetInputs()[8] + inputs[8];
            if (difference > 0.05f)
            {
                flock->SetAlpha(m_uiUID);
            }
        }
    }
    return joined;
}
```

### SimJP/AActiveUnitTargets.cpp | 0xa7e20 | signs: fstp/fld, xword spill, jj
```cpp
bool AActiveUnit::IsAwayFromFlock(float value)
{
    if (GetFlock())
    {
        Toshi::TVector3 offset = GetFlock()->GetCentreMass();
        offset.Subtract(m_pSteer->GetPosition());
        float radius = GetFlock()->GetFlockRadius() * value;
        float radiusSq = radius * radius;
        if (radiusSq < offset.MagnitudeSq())
        {
            return true;
        }
    }
    return false;
}
```

### SimJP/AActiveUnitTargets.cpp | 0xa80b0 | signs: xword spill, jj
```cpp
bool AActiveUnit::IsUnitInsideTerritory(float distance)
{
    if (m_pTerritory)
    {
        const Toshi::TVector3& centre = m_pTerritory->GetTerritoryCentre();
        Toshi::TVector3 offset = centre - m_pSteer->GetPosition();
        if (offset.MagnitudeSq() < m_pTerritory->GetTerritoryRadiusSq() * distance)
        {
            return true;
        }
    }
    return false;
}
```

### SimJP/AActiveUnitTargets.cpp | 0xa7f90 | signs: xword spill, jj
```cpp
bool AActiveUnit::SeekRandomPointInsideTerritory(float speed)
{
    if (m_pSteer && m_pTerritory)
    {
        float range = m_pTerritory->GetTerritoryRadius() * speed;
        ASimJPTerrain* terrain = AParkManager::GetTerrain();
        m_oTargetedUnit = 0;
        m_pSteer->ClearTarget();
        m_oTargetPosition = m_pTerritory->GetTerritoryCentre();
        m_oTargetPosition.x += g_oTheApp.GetRootTask()->GetRandom().GetFloat2() * range;
        m_oTargetPosition.z += g_oTheApp.GetRootTask()->GetRandom().GetFloat2() * range;
        terrain->SafeGetHeightPositionSet(m_oTargetPosition);
        return m_pSteer->Command_SetTargetPoint(m_oTargetPosition, 0);
    }
    return false;
}
```

### SimJP/AActiveUnitTargets.cpp | 0xa8300 | signs: fchs/fadd, xword spill, jj
```cpp
void AActiveUnit::InterpolatePos(Toshi::TVector3& result, const Toshi::TVector3& from, const Toshi::TVector3& to, const Toshi::TVector3& direction, float a, float b)
{
    Toshi::TVector3 offset = to - from;
    float height = offset.y;
    offset.y = 0.0f;
    float length = offset.Magnitude();
    // Too short a step has no direction of its own
    if (static_cast<float>(fabs(length)) < 0.0001f)
    {
        offset = direction;
    }
    else
    {
        offset.Normalise();
    }
    float distance = length - a;
    result = offset;
    result.Multiply(distance * b);
    result.Add(from);
    result.y += height * b;
}
```

### SimJP/AActiveUnitScript.cpp | 0xa78b0 | signs: jj
```cpp
// The base rate of each drive comes from the unit type
bool AActiveUnit::LoadBaseDriveRates()
{
    AUnitFactoryUnitType* type = m_pTypeInfo;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString name;
    Toshi::TPCString section = pool->Get("Drives");
    for (int i = 0; i < 7; i++)
    {
        name.Format("%s%s", "Drive_", g_83db88[i]);
        type->GetUnitAttribute(m_afDriveRate[i], section, pool->Get(name.GetString(0)));
        if (m_afDriveRate[i] > 0.0f && 1.0f > m_afDriveRate[i])
        {
            m_afDriveRate[i] = 1.0f / ((1.0f - m_afDriveRate[i]) * 0.2f * 60.0f * 60.0f);
        }
    }
    return true;
}
```

### SimJP/AOptionLogic.cpp | 0x73cc0 | signs: fstp/fld
```cpp
// The current value of an option, and whether it can be changed
bool AOptionLogic::AttemptOptionSet(AOptionSetting& setting, AOptionSetting& result)
{
    bool success = false;
    Toshi::TTerrainShader* terrainShader;
    Toshi::TGrassShader* grassShader;
    Toshi::TSkinShader* skinShader;
    GetShaders(terrainShader, grassShader, skinShader);
    result.m_eOption = setting.m_eOption;
    switch (setting.m_eOption)
    {
    case 0:
        result = setting;
        success = true;
        m_oScreenRes = setting.m_oScreenRes;
        break;
    case 1:
        result = setting;
        success = true;
        m_eTextureQuality = setting.m_eLevel;
        break;
    case 2:
        result = setting;
        success = true;
        m_eTerrainDetail = setting.m_eLevel;
        break;
    case 3:
    {
        if (setting.m_eLevel == LMH_LOW)
        {
            terrainShader->EnableHighEndTerrain(false);
            terrainShader->EnableTerrainDetailPass(false);
            terrainShader->EnableHighEndWater(false);
            skinShader->SetAlphaBlendMaterial(false);
        }
        else if (setting.m_eLevel == LMH_MEDIUM)
        {
            terrainShader->EnableHighEndTerrain(false);
            terrainShader->EnableTerrainDetailPass(true);
            terrainShader->EnableHighEndWater(false);
            skinShader->SetAlphaBlendMaterial(false);
        }
        else if (setting.m_eLevel == LMH_HIGH)
        {
            terrainShader->EnableHighEndTerrain(true);
            skinShader->SetAlphaBlendMaterial(true);
        }
        bool highEnd = terrainShader->IsHighEndTerrain();
        bool detail = terrainShader->IsTerrainDetailPass();
        if (!detail && !highEnd)
        {
            result.m_eLevel = LMH_LOW;
        }
        if (detail && !highEnd)
        {
            result.m_eLevel = LMH_MEDIUM;
        }
        if (highEnd)
        {
            result.m_eLevel = LMH_HIGH;
        }
        if (result.m_eLevel == setting.m_eLevel)
        {
            success = true;
        }
        m_eTerrainQuality = result.m_eLevel;
        break;
    }
    case 4:
        result = setting;
        success = true;
        m_eModelQuality = setting.m_eLevel;
        break;
    case 5:
        result = setting;
        success = true;
        m_eEffects = setting.m_eLevel;
        break;
    case 6:
        result = setting;
        success = true;
        m_eDrawDistance = setting.m_eLevel;
        break;
    case 7:
        grassShader->EnableGrass(setting.m_bValue);
        result.m_bValue = grassShader->IsGrass();
        if (result.m_bValue == setting.m_bValue)
        {
            success = true;
        }
        break;
    case 8:
        terrainShader->EnableHighEndWater(setting.m_bValue);
        result.m_bValue = terrainShader->IsHighEndWater();
        if (result.m_bValue == setting.m_bValue)
        {
            success = true;
        }
        break;
    case 9:
        result = setting;
        success = true;
        m_bWindowed = setting.m_bValue;
        break;
    case 10:
    {
        Toshi::TRenderD3DInterface* renderer = static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer());
        renderer->SetBrightness(setting.m_fValue);
        result.m_fValue = renderer->GetBrightness();
        success = result.m_fValue == setting.m_fValue;
        break;
    }
    case 11:
    {
        Toshi::TRenderD3DInterface* renderer = static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer());
        renderer->SetContrast(setting.m_fValue);
        result.m_fValue = renderer->GetContrast();
        success = result.m_fValue == setting.m_fValue;
        break;
    }
    case 12:
    {
        Toshi::TRenderD3DInterface* renderer = static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer());
        renderer->SetGamma(setting.m_fValue);
        result.m_fValue = renderer->GetGamma();
        success = result.m_fValue == setting.m_fValue;
        break;
    }
    case 13:
    {
        Toshi::TRenderD3DInterface* renderer = static_cast<Toshi::TRenderD3DInterface*>(Toshi::TRenderInterface::GetRenderer());
        renderer->EnableColourCorrection(setting.m_bValue);
        result.m_bValue = renderer->IsColourCorrection();
        success = result.m_bValue == setting.m_bValue;
        break;
    }
    }
    return success;
}
```

## Round 996: read and left unwritten (signs of -Op found by reading the code; next.py's tests miss them)
These have a sign of -Op a few instructions apart, which next.py's tests (adjacent instructions only) do not see:
- AUnitHelicopterCommon::GetCurrentThought 0xd2be0 (`jne L; jmp L2; L:` around the MAXFLOAT ternary)
- ATurretComponent::PitchTurret 0x1071c0 (`fchs` then `fadd` with a load between them)
- ARootTask::EndLoadingProgress 0x7adc0 (`fchs` then `fadd`: the progress still to show)
- ATriggerPlaceState::PlaceDecal 0x167a90 (`fstp [esp+0x50]` then `fld [esp+0x50]` with a move between them)

## Round 997: written in round 996, then found to need -Op (taken out of Src)
Their round-996 builds differ only where the original divides by a constant (`fdiv [const]`): without -Op our ICC multiplies by the
reciprocal. The cloud helper opscan.py now counts `fdiv` by a constant from .rdata/.data1 as a sign of -Op.

### AUnitBuilding::Deserialise 0xc47a0
`fdiv` by 180.0f where ours multiplies (`PI / 180.0f * 90.0f`)
```cpp
bool AUnitBuilding::Deserialise(ASaveData& data)
{
    m_bDeserialising = true;
    int version = data.GetClassVersionMajor(m_sClass);
    AVisibleUnit::Deserialise(data);
    Toshi::TVector3 position;
    Toshi::TVector3 direction;
    data.GetValue("Pos", position);
    data.GetValue("Dir", direction);
    data.GetValue("BuildingClosed", m_bClosed);
    data.GetValue("UpdateTempTime", m_fUpdateTempTime);
    m_ucOverrideFlags = 0;
    signed char status;
    if (version <= 2)
    {
        data.GetValue("UIStatus", status);
        if (status == 1)
        {
            SetOverrideFlag(static_cast<OverrideStatus>(1));
        }
    }
    else
    {
        data.GetValue("OverrideStatus", m_ucOverrideFlags);
    }
    if (version <= 3)
    {
        data.GetValue("Status", status);
    }
    bool aestheticEffect = false;
    if (version >= 5)
    {
        data.GetValue("AestheticEffectOn", aestheticEffect);
    }
    AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, m_oLinkedBuilding);
    direction.RotateY(Toshi::TMath::PI / 180.0f * 90.0f);
    InitialiseUnit(position, direction);
    for (int i = 0; i < m_iNumInteriorNetworks; i++)
    {
        data.StartSubSection("InteriorNetwork");
        GetInteriorNetworkForIndex(i).Deserialise(data);
        data.EndSubSection("InteriorNetwork");
    }
    // Saves before version 2 have every animation
    for (int animation = 0; animation < m_iNumBuildingAnimations; animation++)
    {
        ABuildingAnimation& buildingAnimation = GetBuildingAnimation(animation);
        if (version < 2 || buildingAnimation.DoesSerialise())
        {
            data.f4c9670(&buildingAnimation);
        }
    }
    DeserialiseExistingComponents(data);
    m_bDeserialising = false;
    if (m_pAestheticBoostEffect)
    {
        PPropertyValue value;
        value.SetBoolean(aestheticEffect);
        SetAestheticEffectActive(value);
    }
    ChangeHealth(0);
    return true;
}
```

### AVisSafariComponent::CreatePath 0xfcd30
`fdiv` by a constant where ours multiplies
```cpp
void AVisSafariComponent::CreatePath(const PPropertyValue&)
{
    Toshi::TVector3 target;
    ACameraManager::GetCameraManager()->GetActiveCamera()->GetTargetPosition(target);
    Toshi::TVector2 start = m_oSafariStart;
    Toshi::TVector2 end = m_oSafariStart;
    Toshi::TVector3 focalPoint = start.GetVector3XZ();
    focalPoint.y = 0.0f;
    ACameraManager::GetCameraManager()->GetActiveCamera()->SetFocalPoint(focalPoint, true);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    m_pNetwork->ResetNetwork();
    Toshi::TVector2 facing(GetOwnerBuilding()->GetSteer().GetFacingDir().x, GetOwnerBuilding()->GetSteer().GetFacingDir().z);
    facing.Rotate(Toshi::TMath::PI / 2.0f);
    unsigned int direction = ASafariPath::DetermineDirectionFromFacing(facing);
    ARootStateController* controller = g_oTheApp.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ASafariLayingState(m_pNetwork, start, end, direction));
}
```

### AVisSafariComponent::SpawnJeep 0xfda80
`fchs` then `fdiv` (-PI / 2.0f) where ours multiplies
```cpp
// The jeep stands four units behind the building, at its left, on the ground; the ride starts sixteen units in front of it
void AVisSafariComponent::SpawnJeep()
{
    Toshi::TVector3 facing = GetOwnerBuilding()->GetSteer().GetFacingDir();
    facing.RotateY(-Toshi::TMath::PI / 2.0f);
    Toshi::TVector3 position = GetOwnerBuilding()->GetSteer().GetPosition();
    position.Subtract(facing * 4.0f);
    position.y = -AParkManager::GetTerrain()->GetHeightField()->GetHeight(position.x, position.z);
    AUnit* jeep = AUnitManager::GetUnitManager()->CreateUnit("jeep", position, Toshi::TVector3::VEC_POSY);
    m_oRideUnit = jeep->m_oProxy;
    AUnitVehicle* vehicle = static_cast<AUnitVehicle*>(m_oRideUnit->GetUnit());
    vehicle->SetDepot(GetOwner());
    vehicle->SetOwnerComponent(this);
    ASafariSteer& steer = static_cast<ASafariSteer&>(vehicle->GetSteer());
    steer.AssignSafariNetwork(m_pNetwork);
    steer.SetRestPoint(position);
    m_vRestPoint = position;
    m_oSafariStart.SetXZFromVector3(position + facing * 16.0f);
}
```

### AHelicopterSteer::AHelicopterSteer 0x2301b0
`fdiv` for `PI / 16.0f` where ours multiplies; the whole file AHelicopterSteerConstructor.cpp
```cpp
// AHelicopterSteer: construction. The vectors are copied from the constants in the initialiser list.
#define TVECTOR_IMPLICIT_COPY
#include "AHelicopterSteer.h"
#include "TMath.h"

AHelicopterSteer::AHelicopterSteer()
    : m_eCommandMode(static_cast<CommandMode>(0)), m_eState(static_cast<State>(0)), m_oOrientation(Toshi::TVector2::VEC_ZERO),
      m_bArrived(false), m_fFlightHeight(22.0f), m_bTargetDirValid(false), m_bTargetAngleValid(false), m_fTargetAngle(0.0f),
      m_fTargetDist(0.0f), m_unk2C8(Toshi::TMath::PI / 16.0f), m_fStrafeAngle(0.0f), m_fTargetMaxStrafeDist(100.0f),
      m_fTargetMinStrafeDist(25.0f), m_fElevateControl(0.0f), m_fRotateControl(0.0f), m_oTranslateControl(Toshi::TVector2::VEC_ZERO),
      m_fAestheticYaw(0.0f), m_fRollAesthetic(0.0f), m_fPitchAesthetic(0.0f), m_fAestheticRotorSpeed(1.0f), m_unk2F8(1.0f),
      m_unk2FC(0.2f), m_fSwayModifier(1.0f), m_bAvoidCollisions(false), m_fTimeSinceLastCollision(-1.0f),
      m_oLastCollisionSteerControl(Toshi::TVector3::VEC_ZERO), m_bOnGround(false), m_iLandingHelipad(-1), m_bTakingOff(false),
      m_oLastLandingPad(Toshi::TVector3::VEC_ZERO)
{
    ClipCoordsToMap(m_oPosition.x, m_oPosition.z);
}
```

## Written and built, sign of -Op found afterwards (rounds 1001-1003)
Their source is in Src\SimJP. Leave them until the option is decided on:
- AFloatHudElement::AddFloat, SortTimedFloats; AGameController::LoadGameController (0x7b160); ADNAManager::AddInitialDNA (0x1ff370, ebp frame);
  SetFacing (0x10b720); IsJeepStationary (0x154e20); AWeather InitLightRain and InitHeatwave.
- Two signs that opscan.py does not know: `fdiv` or `fmul` by 2.0 with a constant operand, and calls to 0x730f70 (fabs) and 0x730f7c (atan2).

## ARoadAddonPlacementState::CalculateBlockFlags (0x159200, 608): written 2026-12-30, not built; it calls atan2 (0x730f7c)
`ABuildPlacementState::BLOCKFLAGS_ALL_BLOCKED` (protected static const unsigned int) is already in the header.

```cpp
// ARoadAddonPlacementState::CalculateBlockFlags: whether the thing can stand at the road under the mouse pointer.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#include "ARoadAddonPlacementState.h"
#include "AInstanceNode.h"
#include "AParkManager.h"
#include "ARoadNetwork.h"
#include "ARoadPoint.h"
#include "ASimJPTerrain.h"
#include "TGFXFileInstanceObject.h"
#include "TMath.h"
#include "TSystem.h"
#include "TTransformObject.h"

extern "C" double __cdecl atan2(double y, double x);

void ARoadAddonPlacementState::CalculateBlockFlags()
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    unsigned int halfBlock = ASimJPTerrain::s_uiTerrainUIBlockSize / 2;
    int x = (m_pPlacement->m_iMinX << ASimJPTerrain::s_uiTerrainUIShift) + halfBlock;
    int z = (m_pPlacement->m_iMinZ << ASimJPTerrain::s_uiTerrainUIShift) + halfBlock;
    if (terrain->IsRoad(x, z))
    {
        m_unk64 = Toshi::TLString();
        m_pPlacement->m_iBlocked = 0;
        if (m_pModel)
        {
            // Show the model where it would stand
            ARoadPoint* point = ARoadNetwork::GetRoadNetwork()->GetRoadPoint(x, z);
            ARoadAddonType::PositionStyle style = ARoadNetwork::GetRoadNetwork()->GetRoadAddonType(m_iAddonType)->GetPositionStyle();
            int offset[2];
            Toshi::TVector3 direction;
            point->DetermineAddonPosition(offset, direction, style);
            Toshi::TVector3 position;
            position.x = offset[0] + x;
            position.z = offset[1] + z;
            AParkManager::GetTerrain()->SafeGetHeight(position);
            SetModelVisible(true, false);
            Toshi::TTransformObject* transform = m_pModel->GetInstance()->GetTransformObject();
            transform->SetTranslate(position);
            float angle = static_cast<float>(atan2(direction.x, direction.z));
            transform->SetEuler(Toshi::TVector3(Toshi::TMath::HALF_PI, angle + Toshi::TMath::PI, 0.0f));

            // Say so when something that the player placed already stands there
            int addonIndex = point->GetAddonIndex();
            if (addonIndex != -1)
            {
                if (addonIndex == m_iAddonType)
                {
                    m_unk64 = Toshi::TSystem::GetLocale()->Get(0x1469);
                }
                else if (point->GetAddonType()->GetAutoWeight() == 0)
                {
                    m_unk64 = Toshi::TSystem::GetLocale()->Get(0x146A);
                }
            }
        }
    }
    else
    {
        SetModelVisible(false, false);
        m_pPlacement->m_iBlocked = BLOCKFLAGS_ALL_BLOCKED;
        m_unk64 = Toshi::TSystem::GetLocale()->Get(0x1465);
    }
}
```

## Found with a sign of -Op on 2026-12-30 (not written)
- fistp, `fdiv` by a constant, ebp frame or 10-byte spill: ABuildingCamState::OnActivate, AGameMenuState::DoMenuChange, AMiniSafariState::SetState_TakePhoto
  (0x1557b0) and SetState_UserDriveVehicle (0x1554c0), ATurretComponent::PitchTurret (0x1071c0), ARootTask::EndLoadingProgress (0x7adc0),
  AWorldCamera::ClipFocalPoint (0x128450), ATriggerPlaceState::PlaceDecal (0x167a90), AGUIRenderObject constructor (0x278340), ASeparateAnimation::Create
  (0xe6d50), ADinoSummaryDialog::OnUpdate (0x16e160), ALoadSaveStateWin::UpdateHeaderInfo (0x1401f0), ADinoAnalyserComponent::LoadAnalyserSettings
  (0x1ba660, only its last value), AArtifactPlacementState::IsPositionValid (0x129660). In a DLL: TTerrainShaderHAL::LoadVolumeTextures.
- Two constants added at run time (`fld [c1]; fadd [c2]`): ACreatureSteer::GetFlockImpulses (0x23bfb0), ASafariSteer::CreateGarageColliders (0x241bf0).
- Possible new sign, not proven: the address of the same imported vector constant loaded twice for two copies in a row. No matched function has it;
  APrimBox, ABuildingExit, ABuildingSteer, ASteerKinematicsSimple2D, ADynamics, ATarget, ASoundManager, AGUIRenderModel, AHelicopterSteer and
  ASecurityCameraComponent (default constructors) do, and three of those have other signs as well.

## Built in round 1009, one attempt each: only `fdiv` by a constant differs (removed from Src in round 1011)
### ABuildingCamState::OnActivate
```cpp
// The type of the building sets how far the camera can turn, in degrees. The building is closed while its camera is used.
void ABuildingCamState::OnActivate()
{
    AMiniGameState::OnActivate();
    AScopeCamera* camera = static_cast<AScopeCamera*>(ACameraManager::GetCameraManager()->GetActiveCamera());
    AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitType(GetOwner()->GetTypeInfo()->GetName());
    float angle = 0.0f;
    if (type->GetUnitAttribute(angle, "CamAngleHoriz", "UnitSpecific") == true)
    {
        camera->SetHorizBoundAngle(Toshi::TMath::PI / 180.0f * angle);
    }
    if (type->GetUnitAttribute(angle, "CamAngleUp", "UnitSpecific") == true)
    {
        camera->SetVertBoundAngleUp(Toshi::TMath::PI / 180.0f * angle);
    }
    if (type->GetUnitAttribute(angle, "CamAngleDown", "UnitSpecific") == true)
    {
        camera->SetVertBoundAngleDown(Toshi::TMath::PI / 180.0f * angle);
    }
    static_cast<AUnitBuilding*>(GetOwner())->SetBuildingClosed(true);
    UpdateContextButtons();
}
```
### AMiniSafariState::SetState_TakePhoto
```cpp
void AMiniSafariState::SetState_TakePhoto()
{
    AMiniGameState::SetState_TakePhoto();
    HideAllHUDElements();
    m_oTimeLeftHud.SetVisible(true);
    AUnitVehicle* vehicle = static_cast<AUnitVehicle*>(GetOwner());
    vehicle->SoundState_StopEngine();
    AScopeCamera* camera = GetScopeCamera();
    camera->SetHorizBoundAngle(0.0f);
    camera->SetVertBoundAngleUp(Toshi::TMath::HALF_PI / 2.0f);
    camera->SetVertBoundAngleDown(Toshi::TMath::HALF_PI / 1.25f);
    camera->SetFacing(vehicle->GetSteer().GetFacingDir());
    SetCurrentTarget(static_cast<Target*>(0));
    SetScopeZoomScale(0.5f);
    SetScopeZoomLevel(GetScopeZoomLevel(), false, true);
    GetMessageHUD()->SetLocalisedMessage(ALocale::FormatTags(0x1417, PPropertyValue(0)), 3);
    m_bUnk5A = false;
    ResetMoneyPaidHUD();
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0x18), static_cast<AGUICommands::eSimJPCommandEnum>(5));
}
```
### AGameMenuState::DoMenuChange
```cpp
// Shows the unit that the selected entry builds: its own preview scene, or its model seen from the side. Buildings get
// trees around them.
void AGameMenuState::DoMenuChange(AGUIMenuItem* item)
{
    if (IsPreviewTypeItem(item))
    {
        PositionInfoPanel(m_pBuildPreviewPopup->GetGUIDialog());
        m_pBuildPreviewPopup->GetGUIDialog()->Layout(-1, -1);
        m_pBuildPreviewPopup->GetGUIDialog()->Pack();
        m_pBuildPreviewPopup->GetGUIDialog()->SetState(4u, 4u);
        AGUIRenderModel* preview = m_pBuildPreviewPopup->m_pPreviewRenderer;
        preview->Clear();
        Toshi::TPCString command = item->GetCommand();
        AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitType(command);
        if (type->GetSubSection("PreviewScene"))
        {
            preview->Load(type);
        }
        else
        {
            Toshi::TPCString model;
            type->GetUnitAttribute(model, "Model", "Animations");
            Toshi::TVector3 position(0.0f, 0.0f, 0.0f);
            type->GetUnitAttribute(position.y, "CenterHeight", "Traits");
            Toshi::TQuaternion facing = Toshi::TQuaternion::IDENTITY;
            facing.RotateAroundAxis(Toshi::TVector3::VEC_POSX, Toshi::TMath::HALF_PI);
            AAnimatableObject* object = preview->InsertAnimatable(model.GetCString().GetString(0), position, facing, 0, 0);
            float radius;
            type->GetUnitAttribute(radius, "CamRadius", "Traits");
            preview->SetViewRadius(radius);
            preview->SetViewAngle(Toshi::TMath::PI / 180.0f * 45.0f);
            unsigned int flags;
            if (type->GetUnitAttribute(flags, "UnitFlags", "Flags") == true && (flags & AUnit::UNITFLAG_BUILDING))
            {
                preview->AddTreesToPreview(object);
            }
        }
        UpdateStatus(item);
    }
    else
    {
        m_pBuildPreviewPopup->GetGUIDialog()->SetState(4u, 0u);
    }
}
```
- AUnitHelicopter::SetRender (0.5f and 0.2f are `fdiv` of two constants) and AVisitorInterface::StopPanic (store and reload) have a sign too; they stay in Src.

## Unwritten functions found with a sign of -Op in rounds 1013-1016 (2026-12-30, third session; not written)
- SimJP: ATreeManager and AWallManager constructors, AMiniSafariState::SetState_UserDriveVehicle (store and reload), ADinoAnalyserComponent::LoadAnalyserSettings,
  ASeparateAnimation::Create, AGUIRenderObject constructor (fdiv by a constant), AAnimatableObject::PlayAnims (`jcc L; jmp M`), AGUIRenderModel::Load,
  AMiniRgrAttackState::ProcessCommand, AVisibleUnit::LoadBreakPointDataFromIni (fdiv by a constant), LoadSoundBreakPointsFromINX,
  ACreatureSteer::GetFlockImpulses, ALocale::FormatTags, ARoadAddonPlacementState::CalculateBlo..., ARootTask::EndLoadingProgress,
  ASafariSteer::CreateGarageColliders, ATriggerPlaceState::PlaceDecal, ATurretComponent::PitchTurret, AWorldCamera::ClipFocalPoint.
- CORRECTION 2026-12-30: the DLL functions below do NOT wait for -Op: the 18 DLLs contain their command lines, and none has -Op (DEFERRED_DECISIONS.md B), so there
  these shapes come from the source (matched DLL functions contain them too). The 21 DLL functions are workable and stand in FOR_OPUS.md, first entry.
- Units: AUnitTornado::CheckForUnitsInRange and Imp_UpdateControl, AUnitBalloon::Imp_UpdateAesthetics.
- The same shapes in DLLs (workable, see the correction above): TSkinShaderHAL Flush and Render, TGrassShaderHAL Flush and Render, TTerrainShaderHAL
  LoadVolumeTextures, InitSkyMesh and RenderToTexture, TGrassMeshHAL::ComputeHeightStream, TTerrainDecalSection::Tesselate, ASimJPHeightField CalcBlendArea,
  LevelCircleRegion, LevelSquareRegion, CreateMountain and CreateTerrain, ASimJPTerrain::IsSafeToLevelSquareRegion, ASimJPHeightFieldGeneration AddDeepOcean,
  AddHills and CreateRivers. The others of ASimJPHeightFieldGeneration have none and were written for round 1017.
- SimJP: AUnitVehicle::UpdateExplodeState (0xd81f0): readable (ten jeep states with one timer), but `ja L; jmp M` and store-and-reload in every case.
- AAnimatableObject::PlayAnims 0x253200: written, in Src\SimJP\AAnimatableObjectPlayAnims.cpp (one attempt used, 2026-12-31). The original has `jcc L; jmp X` with
  padding in front of L. It stays in the source; build it again when -Op is decided.
