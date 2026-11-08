#include "./g_lib.h"

namespace wpx
{
    bool InitWindow(
        const WindowID wndID, 
        const uint32_t clientWidth, 
        const uint32_t clientHeight, 
        const char* title,
        const WindowSpecs& wndSpecs)
        {
            return g_Lib.pfns.pfn_InitWindow(wndID, clientWidth, clientHeight, title, wndSpecs);
        }

    void TerminateWindow(const WindowID wndID)
    {
        g_Lib.pfns.pfn_TerminateWindow(wndID);
    }

    bool WindowShouldClose(const WindowID wndID)
    {
        return g_Lib.pfns.pfn_WindowShouldClose(wndID);
    }

    void PollEvents()
    {
        g_Lib.pfns.pfn_PollEvents();
    }

    bool PollEvent(Event* evPtr)
    {
        return g_Lib.pfns.pfn_PollEvent(evPtr);
    }
}