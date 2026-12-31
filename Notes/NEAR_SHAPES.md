# Near shapes: bodies that come closest, not in the source yet

Each function here has one attempt left. Do not apply a body as it is: it is known not to match. Test an idea as a shape first.

## APathLayingState::ProcessCommand 0x157410 (registers of playerInfo, camera and roadNetwork)
```cpp
bool APathLayingState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x87:
        TransferControl(new ATacMapState());
        return true;
    case 0x71:
        if (!ARoadNetwork::AreUnderRoadLimit())
        {
            g_oTheApp.GetRootTask()->GetGUISystem();
            Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
            GetHUDState().SetHintMessage(locale->Get(0x203C), 0.0f);
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
            return true;
        }
        if ((m_usFlags & 1) == 1)
        {
            APlayerInfo* playerInfo = AParkManager::GetPlayerInfo();
            ACamera* camera = g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera();
            ARoadNetwork* roadNetwork = ARoadNetwork::GetRoadNetwork();
            switch (m_usFlags & 0xA)
            {
            case 0xA:
                // A road that ends where it starts would be a single piece in the middle of nowhere
                if (m_oCursorPosition.IsEqual(m_oStartPosition)
                    && roadNetwork->GetRoadPoint(static_cast<unsigned int>(m_oCursorPosition.x), static_cast<unsigned int>(m_oCursorPosition.y)) == 0)
                {
                    ASoundManager::GetInstance()->PlaySound(11);
                }
                else
                {
                    g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(10);
                    playerInfo->HaveCost(m_sCost, static_cast<APlayerInfo::MoneyType>(8));
                    AParkManager::GetRoadNetwork()->CreateRoad(m_oStartPosition, m_oCursorPosition);
                    m_oStartPosition = m_oCursorPosition;
                    m_usFlags = 5;
                    DestroyAllPathDecals();
                    LockToCenter(camera->GetFocalPoint(), 100.0f);
                    if (m_unkE0)
                    {
                        m_unkE0 = false;
                        GetHUDState().SetContextCommands(
                            static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0x8C),
                            static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0x72));
                    }
                }
                break;
            default:
                if (m_sCost > playerInfo->GetPlayerMoney())
                {
                    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
                    GetHUDState().SetHintMessage(locale->Get(0x1407), 3.0f);
                    g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
                    ASoundManager::GetInstance()->PlaySound(542);
                }
                else if (m_oCursorPosition.IsEqual(m_oStartPosition)
                         && roadNetwork->GetRoadPoint(static_cast<unsigned int>(m_oCursorPosition.x), static_cast<unsigned int>(m_oCursorPosition.y)) == 0)
                {
                    g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(10);
                    playerInfo->HaveCost(g_8c54fc, static_cast<APlayerInfo::MoneyType>(8));
                    ARoadPoint* roadPoint = AParkManager::GetRoadNetwork()->CreateRoadPoint(m_oStartPosition, true);
                    g_oTheApp.GetRootTask()->GetGameController()->GetParkManager();
                    static_cast<ASimJPHeightField*>(AParkManager::GetTerrain()->GetHeightField())->LevelSquareRegion(
                        Toshi::TVector2(roadPoint->m_oPosition.m_sX, roadPoint->m_oPosition.m_sY), 8, 8,
                        AParkManager::GetParkManager()->GetBuildingFlattenHeight(), ASimJPHeightField::sm_fDefaultDeformRatio, 0.0f);
                    AParkManager::GetRoadNetwork()->ConnectRoadPointToNeighbours(roadPoint);
                    roadPoint->BuildDecals();
                    m_usFlags = 5;
                    DestroyAllPathDecals();
                    LockToCenter(camera->GetFocalPoint(), 100.0f);
                }
                else
                {
                    ASoundManager::GetInstance()->PlaySound(11);
                }
                break;
            }
        }
        else if ((m_usFlags & 4) == 4)
        {
            m_oStartPosition = m_oCursorPosition;
            m_usFlags |= 1;
        }
        else
        {
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
        }
        return true;
    case 0x72:
        m_usFlags &= ~1;
        DestroyAllPathDecals();
        return true;
    case 0x8C:
        m_usFlags &= ~1;
        DestroyAllPathDecals();
        TransferControl(new ADemolishState(8, false));
        return true;
    case 0x2B:
        RemoveSelf();
        return true;
    }
    return AGameState::ProcessCommand(command, widget);
}
```

## AFloraPlacementState::PlaceFlora 0x136ec0 (order of the loads at the two Clip calls)
```cpp
bool AFloraPlacementState::PlaceFlora(AGUICommands::eSimJPCommandEnum command)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    Toshi::TMath::Clip(m_oPosition.x, 0, static_cast<float>(terrain->GetHeightField()->GetFieldSizeX()));
    Toshi::TMath::Clip(m_oPosition.y, 0, static_cast<float>(terrain->GetHeightField()->GetFieldSizeZ()));
    unsigned int x = static_cast<unsigned int>(m_oPosition.x);
    unsigned int z = static_cast<unsigned int>(m_oPosition.y);
    if (x >= terrain->GetHeightField()->GetFieldSizeX() || z >= terrain->GetHeightField()->GetFieldSizeZ())
    {
        return false;
    }
    Toshi::TVector3 position;
    position.z = m_oPosition.y;
    position.x = m_oPosition.x;
    terrain->GetHeight(position);
    unsigned int flags = terrain->GetUIFlags(x, z);
    if (command == 0x8E)
    {
        PlaceTrees(x, z, TREETYPE_PALEO);
        return true;
    }
    if (command == 0x8F)
    {
        PlaceTrees(x, z, TREETYPE_MODERN);
        return true;
    }
    if (command == 0x91)
    {
        if (flags != ASimJPTerrain::s_uiPaleoTree && flags != ASimJPTerrain::s_uiModernTree)
        {
            return true;
        }
        {
            PlayTreeRemovalSound(position);
            for (unsigned int removeX = x - 8; removeX <= x + 8; removeX += 8)
            {
                if (removeX >= terrain->GetHeightField()->GetFieldSizeX())
                {
                    continue;
                }
                for (unsigned int removeZ = z - 8; removeZ <= z + 8; removeZ += 8)
                {
                    if (removeZ >= terrain->GetHeightField()->GetFieldSizeZ())
                    {
                        continue;
                    }
                    if (terrain->IsTree(removeX, removeZ))
                    {
                        AParkManager::GetTreeManager()->RemoveTrees(removeX, removeZ);
                    }
                }
            }
            RefreshSteerManager(x, z);
        }
        return true;
    }
    return false;
}
```
