// Export macro for TTerrainInterface.dll (Toshi terrain: height field, terrain sections, decals).
// Every class is exported whole (the accessors written in the class bodies are exported functions).
#ifndef TTERRAINAPI_H
#define TTERRAINAPI_H
#ifdef TTERRAININTERFACE_EXPORTS
#define TTERRAIN_API __declspec(dllexport)
#else
#define TTERRAIN_API __declspec(dllimport)
#endif
#endif
