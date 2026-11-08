#include "winpux/winpux.h"
#include <iostream>
#include <windows.h>

int main()
{
    if (!wpx::Initialize())
        return -1;

    std::cout << "Initialisation !!!\n";

    if (!wpx::InitWindow(0, 400, 400, "Wnd 1", wpx::WindowSpecs{}))
    {
        wpx::Shutdown();
        return -1;
    }
    // if (!wpx::InitWindow(1, 141, 141, "Wnd 2", wpx::WindowSpecs{}))
    // {
    //     wpx::Shutdown();
    //     return -1;
    // }



    std::cout << "Creation fenetre !!!\n";

    bool running = true;
    while (running)
    {
        wpx::Event ev = wpx::Event{};
        while (wpx::PollEvent(&ev))
        {
            switch (ev.type)
            {   
                case wpx::EventType::WindowClose:
                    std::cout << "close ????????\n";
                    running = false;

                case wpx::EventType::WindowMove:
                    std::cout << "moving ??????\n";

                case wpx::EventType::WindowResize:
                    std::cout << "resizing ??????\n";
            }
        }

        wpx::PollEvents();
    }

    std::cout << "Fenetre fermee !\n";

    wpx::TerminateWindow(0);
    // wpx::TerminateWindow(1);

    std::cout << "Shutting down ??\n";

    wpx::Shutdown();
}