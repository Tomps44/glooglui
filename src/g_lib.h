#pragma once

#include "./platform_impl.h"


#include <vector>
#include <queue>



namespace wpx
{
    struct Lib;

    // The global state of the library, containing everything, and accessed by every function
    extern Lib g_Lib;



    struct FnPointers
    {
        bool (*pfn_InitWindow)(const WindowID, uint32_t, uint32_t, const char*, const WindowSpecs&); // id*, cwidth, cheight, title, specs 
        void (*pfn_TerminateWindow)(const WindowID); // id

        bool (*pfn_WindowShouldClose)(const WindowID);

        void (*pfn_PollEvents)();
        bool (*pfn_PollEvent)(Event*); // event*
        // bool (*pfn_WaitEvent)(Event*); // event*

        bool (*pfn_Initialize)();
        void (*pfn_Shutdown)();
    };



    struct Lib
    {
        FnPointers pfns;

        // Defined in platform_impl.h
        Implementations impl;

        std::queue<Event> eventQ;
    };
}