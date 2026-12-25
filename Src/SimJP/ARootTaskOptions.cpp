// ARootTask: the options that the game keeps.
#include "ARootTask.h"
#include "AApplication.h"
#include "AOptionLogic.h"
#include "AOptions.h"
#include "TRenderInterface.h"

extern AApplication g_oTheApp;

void __stdcall ARootTask::DeserialiseOptions()
{
    g_oTheApp.GetRootTask()->GetRenderInterface()->GetCurrentDisplayParams();
    AOptions& options = *g_oTheApp.GetRootTask()->m_pOptions;
    AOptionLogic logic;
    int width;
    int height;
    int depth;
    if (options.GetOption("ScreenWidth", width) && options.GetOption("ScreenHeight", height) && options.GetOption("ScreenDepth", depth))
    {
        AOptionLogic::AScreenRes resolution;
        logic.GetOption(static_cast<AOptionLogic::OPTION>(0), resolution);
        resolution.m_unk00 = width;
        resolution.m_unk04 = height;
        resolution.m_unk08 = depth;
        logic.SetOption(static_cast<AOptionLogic::OPTION>(0), resolution);
    }
    bool enabled;
    int level;
    float value;
    if (options.GetOption("ScreenWindowed", enabled))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(9), enabled);
    }
    if (options.GetOption("TextureQuality", level))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(1), static_cast<AOptionLogic::LMH>(level));
    }
    if (options.GetOption("TerrainDetail", level))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(2), static_cast<AOptionLogic::LMH>(level));
    }
    if (options.GetOption("TerrainQuality", level))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(3), static_cast<AOptionLogic::LMH>(level));
    }
    if (options.GetOption("ModelQuality", level))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(4), static_cast<AOptionLogic::LMH>(level));
    }
    if (options.GetOption("Effects", level))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(5), static_cast<AOptionLogic::LMH>(level));
    }
    if (options.GetOption("DrawDistance", level))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(6), static_cast<AOptionLogic::LMH>(level));
    }
    if (options.GetOption("Grass", enabled))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(7), enabled);
    }
    if (options.GetOption("WaterReflection", enabled))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(8), enabled);
    }
    if (options.GetOption("ScreenBrightess", value))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(10), value);
    }
    if (options.GetOption("ScreenContrast", value))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(11), value);
    }
    if (options.GetOption("ScreenGamma", value))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(12), value);
    }
}

void __stdcall ARootTask::SerialiseOptions()
{
    g_oTheApp.GetRootTask()->GetRenderInterface()->GetCurrentDisplayParams();
    AOptions& options = *g_oTheApp.GetRootTask()->m_pOptions;
    AOptionLogic logic;
    AOptionLogic::AScreenRes resolution;
    if (logic.GetOption(static_cast<AOptionLogic::OPTION>(0), resolution))
    {
        options.PutOption("ScreenWidth", resolution.m_unk00);
        options.PutOption("ScreenHeight", resolution.m_unk04);
        options.PutOption("ScreenDepth", resolution.m_unk08);
    }
    AOptionLogic::LMH level;
    bool enabled;
    float value;
    logic.GetOption(static_cast<AOptionLogic::OPTION>(1), level);
    options.PutOption("TextureQuality", static_cast<int>(level));
    logic.GetOption(static_cast<AOptionLogic::OPTION>(2), level);
    options.PutOption("TerrainDetail", static_cast<int>(level));
    logic.GetOption(static_cast<AOptionLogic::OPTION>(3), level);
    options.PutOption("TerrainQuality", static_cast<int>(level));
    logic.GetOption(static_cast<AOptionLogic::OPTION>(4), level);
    options.PutOption("ModelQuality", static_cast<int>(level));
    logic.GetOption(static_cast<AOptionLogic::OPTION>(5), level);
    options.PutOption("Effects", static_cast<int>(level));
    logic.GetOption(static_cast<AOptionLogic::OPTION>(6), level);
    options.PutOption("DrawDistance", static_cast<int>(level));
    logic.GetOption(static_cast<AOptionLogic::OPTION>(7), enabled);
    options.PutOption("Grass", enabled);
    logic.GetOption(static_cast<AOptionLogic::OPTION>(8), enabled);
    options.PutOption("WaterReflection", enabled);
    logic.GetOption(static_cast<AOptionLogic::OPTION>(10), value);
    options.PutOption("ScreenBrightness", value);
    logic.GetOption(static_cast<AOptionLogic::OPTION>(11), value);
    options.PutOption("ScreenContrast", value);
    logic.GetOption(static_cast<AOptionLogic::OPTION>(12), value);
    options.PutOption("ScreenGamma", value);
}
