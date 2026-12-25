// ARenderer: the options of the picture.
#include "ARenderer.h"
#include "AApplication.h"
#include "AOptionLogic.h"
#include "AOptions.h"
#include "ARootTask.h"
#include "TRenderInterface.h"

extern AApplication g_oTheApp;

bool ARenderer::SerialiseOptions(AOptions& options)
{
    const Toshi::TRenderInterface::DisplayParams* display = g_oTheApp.GetRootTask()->GetRenderInterface()->GetCurrentDisplayParams();
    options.PutOption("ScreenWidth", display->iWidth);
    options.PutOption("ScreenHeight", display->iHeight);
    options.PutOption("ScreenWindowed", display->bWindowed);
    AOptionLogic logic;
    AOptionLogic::LMH level;
    bool enabled;
    if (logic.GetOption(static_cast<AOptionLogic::OPTION>(0), level))
    {
        options.PutOption("ScreenResolution", static_cast<int>(level));
    }
    if (logic.GetOption(static_cast<AOptionLogic::OPTION>(1), level))
    {
        options.PutOption("TextureQuality", static_cast<int>(level));
    }
    if (logic.GetOption(static_cast<AOptionLogic::OPTION>(2), level))
    {
        options.PutOption("TerrainDetail", static_cast<int>(level));
    }
    if (logic.GetOption(static_cast<AOptionLogic::OPTION>(3), level))
    {
        options.PutOption("TerrainQuality", static_cast<int>(level));
    }
    if (logic.GetOption(static_cast<AOptionLogic::OPTION>(4), level))
    {
        options.PutOption("ModelQuality", static_cast<int>(level));
    }
    if (logic.GetOption(static_cast<AOptionLogic::OPTION>(5), level))
    {
        options.PutOption("Effects", static_cast<int>(level));
    }
    if (logic.GetOption(static_cast<AOptionLogic::OPTION>(6), level))
    {
        options.PutOption("DrawDistance", static_cast<int>(level));
    }
    if (logic.GetOption(static_cast<AOptionLogic::OPTION>(7), enabled))
    {
        options.PutOption("Grass", enabled);
    }
    if (logic.GetOption(static_cast<AOptionLogic::OPTION>(8), enabled))
    {
        options.PutOption("WaterReflection", enabled);
    }
    return true;
}

bool ARenderer::DeserialiseOptions(AOptions& options)
{
    AOptionLogic logic;
    int level;
    bool enabled;
    if (options.GetOption("ScreenResolution", level))
    {
        logic.SetOption(static_cast<AOptionLogic::OPTION>(0), static_cast<AOptionLogic::LMH>(level));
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
    return true;
}
