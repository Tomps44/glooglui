#include "../g_lib.h"

#include <math.h>
#include <string.h>
#include <stdio.h>

#include <unordered_map>

namespace wpx
{
    // A "counter" of windows. It represents the length of the std::vector storing all the windows.
    static WindowID s_CurrentWndID = UINT16_MAX;
    // ^^^^^^^^^^^^^^^^^
    // We initialize it to the max, so that when we increment it for the first time, it wraps to 0

    bool Win32_InitWindow(const WindowID wndID, uint32_t cWidth, uint32_t cHeight, const char* title, const WindowSpecs& specs)
    {
        // If the ID is already in the map
        if (g_Lib.impl.wnd.map.find(wndID) != g_Lib.impl.wnd.map.end())
            return false;


        Win32_WindowImpl wnd{};


        // This looks horrible, but it gets the number of digits of the wndID,
        // and allocates that much bytes
        // If the ID is 0, the log10 is not defined, so we force the malloc to one
        char* userIDstr;
        if (wndID == 0)
            userIDstr = (char*)malloc( sizeof(char) * (size_t)1 );
        else
            userIDstr = (char*)malloc( sizeof(char) * (size_t)log10((double)wndID) );
        
        sprintf(userIDstr, "%d", wndID);
        // And then it creates a char* like that : WPX_WND_CLASS_NAME_%userID%
        const char* baseClassName = "WPX_WND_CLASS_NAME_";
        char* className = (char*)malloc(strlen(userIDstr) + strlen(baseClassName) + 1);
        strcat(className, baseClassName);
        strcat(className, userIDstr);

        



        ::WNDCLASSEXW wc;
        wc.cbSize = sizeof(WNDCLASSEXW);       
        wc.style = 0; // since each window has its own WNDCLASSEXW, CS_OWNDC is not required
        wc.lpfnWndProc = WindowProc;
        wc.cbClsExtra = 0;
        wc.cbWndExtra = 0;
        wc.hInstance = g_Lib.impl.lib.hInstance;
        wc.hIcon = nullptr;
        wc.hCursor = nullptr;
        wc.hbrBackground = (HBRUSH)COLOR_3DFACE;
        wc.lpszMenuName = nullptr;
        wc.lpszClassName = Win32_CharToWideChar(className);
        wc.hIconSm = nullptr;

        ::RegisterClassExW(&wc);
        wnd.wndClass = wc;



        wnd.handle = CreateWindowExW(
            0, 
            wnd.wndClass.lpszClassName, Win32_CharToWideChar(title),
            WS_OVERLAPPEDWINDOW, 
            CW_USEDEFAULT, CW_USEDEFAULT, static_cast<int>(cWidth), static_cast<int>(cHeight),
            nullptr, nullptr, g_Lib.impl.lib.hInstance, nullptr
        );

        if (!wnd.handle)
            return false;

        wnd.cWidth = cWidth; 
        wnd.cHeight = cHeight; 

        g_Lib.impl.wnd.map.insert(std::pair<WindowID, Win32_WindowImpl>{wndID, wnd});
        
        // Sets the window client area to the correct values (the ones asked by the user)
        ::SetWindowPos(wnd.handle, nullptr, 0, 0, cWidth, cHeight, SWP_NOMOVE | SWP_NOZORDER);

        // Sets the properties of the HWND of the WindowImpl to the WindowImpl itself
        ::SetPropW(wnd.handle, g_Lib.impl.lib.WND_PROP_NAME, reinterpret_cast<HANDLE>(&wnd));

        // Forces the window to be displayed on the screen (at least it works on my machine...),
        // otherwise the window is not shown, and the user has to click on the icon in the taskbar
        ::ShowWindow(wnd.handle, SW_MINIMIZE);
        ::ShowWindow(wnd.handle, SW_RESTORE);
        ::UpdateWindow(wnd.handle);

        
        g_Lib.impl.wnd.map[wndID].cHeight      = wnd.cHeight;
        g_Lib.impl.wnd.map[wndID].cWidth       = wnd.cWidth;
        g_Lib.impl.wnd.map[wndID].cxPos        = wnd.cxPos;
        g_Lib.impl.wnd.map[wndID].cyPos        = wnd.cyPos;
        g_Lib.impl.wnd.map[wndID].handle       = wnd.handle;
        g_Lib.impl.wnd.map[wndID].shouldClose  = wnd.shouldClose;
        g_Lib.impl.wnd.map[wndID].wndClass     = wnd.wndClass;


        return true;
    }

    void Win32_TerminateWindow(WindowID wndID)
    {
        if (g_Lib.impl.wnd.map.find(wndID) == g_Lib.impl.wnd.map.end())
            return;

        Win32_WindowImpl& impl = g_Lib.impl.wnd.map[wndID];

        // We remove all the win32-specific things
        ::RemovePropW(impl.handle, g_Lib.impl.lib.WND_PROP_NAME);
        ::DestroyWindow(impl.handle);
        ::UnregisterClassW(impl.wndClass.lpszClassName, g_Lib.impl.lib.hInstance);

        g_Lib.impl.wnd.map.erase(wndID);
    }



    void Win32_PollEvents()
    {
        MSG msg{};

        while (::PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            ::TranslateMessage(&msg);
            ::DispatchMessageW(&msg);
        }
    }

    bool Win32_PollEvent(Event* evPtr)
    {
        if (g_Lib.eventQ.empty())
            return false;

        Event currentEv = g_Lib.eventQ.front();
        g_Lib.eventQ.pop();

        if (evPtr)
            *evPtr = currentEv;

        return true;
    }


    bool Win32_WindowShouldClose(const WindowID wndID)
    {
        // If the ID doesn't exist, the window should close
        if (g_Lib.impl.wnd.map.find(wndID) == g_Lib.impl.wnd.map.end())
        {
            return true;
        }

        return g_Lib.impl.wnd.map[wndID].shouldClose;
    };



    LRESULT CALLBACK WindowProc(HWND hwnd, UINT msgID, WPARAM wParam, LPARAM lParam)
    {
        Win32_WindowImpl* impl = reinterpret_cast<Win32_WindowImpl*>(::GetPropW(hwnd, g_Lib.impl.lib.WND_PROP_NAME));
            
        if (!impl)
        {
            return ::DefWindowProcW(hwnd, msgID, wParam, lParam);
        }

        switch (msgID)
        {
            case WM_DESTROY:
            {            
                PostQuitMessage(0);
                return 0;
            }

            case WM_CLOSE:
            {
                // printf("Wnd ID : %d", impl->userID);
                // impl->shouldClose = true;
                Event ev = wpx::Event{};

                ev.type = EventType::WindowClose;

                g_Lib.eventQ.push(ev);

                return 0;
            }

            case WM_MOVE:
            {           
                Event ev = wpx::Event{};

                ev.type = EventType::WindowMove;
                // ...
                g_Lib.eventQ.push(ev);

                return 0;
            }

            case WM_SIZE:
            {
                Event ev = wpx::Event{};

                ev.type = EventType::WindowResize;
                // ...
                g_Lib.eventQ.push(ev);

                return 0;
            }

        }

        return ::DefWindowProcW(hwnd, msgID, wParam, lParam);
    };
}