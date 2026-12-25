// AFrontEndSplashState: the legal screens and the way to the main menu.
#include "AFrontEndSplashState.h"
#include "AStateClasses.h"
#include "AMoviePlayer.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGUISystem.h"
#include "TGUIScreen.h"
#include "TMemory.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

AFrontEndSplashState::AFrontEndSplashState(bool showLicence, float time)
    : m_unk48(0.0f), m_unk4C(0.75f), m_unk50(false), m_unk54(time), m_unk5C(false), m_unk60(0), m_bShowLicence(showLicence), m_unk68(0), m_unk6C(0.0f),
      m_unk70(false)
{
    SetAllowExit(false);
    m_unk51 = false;
    m_unk58 = 120.0f;
}

bool AFrontEndSplashState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    Toshi::AMoviePlayer* moviePlayer = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (m_unk5C == true && event->GetEventType() == 0)
    {
        int doodad = event->GetDoodad();
        if (doodad == 0x10006 || doodad == 0x10005 || doodad == 0x10009 || doodad == 0x1000A || doodad == 0x1000B || doodad == 0x1000C ||
            doodad == 0x30001 || doodad == 0x2003D || doodad == 0x20020)
        {
            if (moviePlayer)
            {
                moviePlayer->StopMovie();
                moviePlayer->ShutdownMoviePlayer();
            }
            TransferControl(new AFrontEndMainMenuState());
            return true;
        }
    }
    return ARootState::ProcessInput(event, map);
}

bool AFrontEndSplashState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    Toshi::AMoviePlayer* moviePlayer = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (m_unk5C == true && (command == 3 || command == 4 || command == 5 || command == 6 || command == 7))
    {
        if (moviePlayer)
        {
            moviePlayer->StopMovie();
            moviePlayer->ShutdownMoviePlayer();
        }
        TransferControl(new AFrontEndMainMenuState());
        AGUISystem::GetGUISystem()->GetScreen()->SetPointerVisible(true);
        return true;
    }
    return ARootState::ProcessCommand(command, widget);
}

void AFrontEndSplashState::OnInsertion()
{
    AFrontEndState::OnInsertion();
    if (m_bShowLicence == true)
    {
        m_oHUDState.SetBackgroundMatLib("Data/Matlibs/bkg_Lic_pc.tml");
    }
}

void AFrontEndSplashState::OnRemoval()
{
    AFrontEndState::OnRemoval();
    Toshi::AMoviePlayer* moviePlayer = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (moviePlayer)
    {
        moviePlayer->StopMovie();
    }
}

void AFrontEndSplashState::OnDeactivate()
{
    Toshi::TMemory::MemInfo info;
    Toshi::TMemory::GetMemInfo(info, 0);
    Toshi::AMoviePlayer* moviePlayer = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (moviePlayer)
    {
        moviePlayer->StopMovie();
    }
    ARootState::OnDeactivate();
}
