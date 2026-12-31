// ABINKMoviePlayer::BinkSleep: waits with Sleep in whole milliseconds and keeps the rest of the time, and what
// Sleep took too long, for the next call.
#include <windows.h>
#include "ABINKMoviePlayer.h"

extern int g_853a64;            // set once the frequency of the counter is known
extern int g_853a68;            // the microseconds still to wait
extern int g_853a6c;            // the microseconds that the last Sleep took too long
extern LARGE_INTEGER g_8431a0;  // the frequency of the performance counter

namespace Toshi
{

void ABINKMoviePlayer::BinkSleep(int microseconds)
{
    if (!g_853a64)
    {
        g_853a64 = 1;
        QueryPerformanceFrequency(&g_8431a0);
    }
    g_853a68 += microseconds;
    if (g_853a68 - g_853a6c > 1000)
    {
        g_853a68 -= g_853a6c;
        LARGE_INTEGER start;
        LARGE_INTEGER end;
        QueryPerformanceCounter(&start);
        Sleep(g_853a68 / 1000);
        QueryPerformanceCounter(&end);
        g_853a6c = static_cast<int>(1000000 * (end.QuadPart - start.QuadPart) / g_8431a0.QuadPart) - g_853a68;
        g_853a68 %= 1000;
    }
}

} // namespace Toshi
