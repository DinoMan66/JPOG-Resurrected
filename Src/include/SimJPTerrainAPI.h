// Export macro for SimJPTerrain.dll (the park terrain: generation, height field, UI flags).
// Every class is exported whole (the accessors written in the class bodies are exported functions).
#ifndef SIMJPTERRAINAPI_H
#define SIMJPTERRAINAPI_H
#ifdef SIMJPTERRAIN_EXPORTS
#define SIMJPTERRAIN_API __declspec(dllexport)
#else
#define SIMJPTERRAIN_API __declspec(dllimport)
#endif
#endif
