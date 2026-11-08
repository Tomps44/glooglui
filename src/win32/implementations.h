#pragma once

#include "winpux/winpux.h" 
#include "./lightweight_windows.h"

namespace wpx
{
    struct Win32_WindowImpl
    {
        bool shouldClose = false;

        // The user-chosen ID of the window
        // It's stored here so that we don't to search trough the entirety of the window map
        WindowID userID{};

        ::HWND handle;
        // Each window will have its own WNDCLASSEXW, so that we can create multiple ones, 
        // and that when one window is destroyed, the other ones aren't
        ::WNDCLASSEXW wndClass;

        
        uint32_t cWidth{}, cHeight{}; // width and height of the client area
        uint32_t cxPos{}, cyPos{}; // x and y position of the client area
    };

    


    struct Win32_Lib
    {
        // The one HINSTANCE used for the entirety of the lifetime of the library
        ::HINSTANCE hInstance;

        // The name used by all windows to get the properties associated to a HWND
        const WCHAR* WND_PROP_NAME = L"WPX_WND_PROP_NAME";
        // ^^^^^^^^^^^^^^^^^^^^^^^^
        // When a window is created, we set the properties (the Win32_WindowImpl) and attach it the HWND, 
        // and at the start of every WindowProc, we can modify the struct by getting the properties 
        // with this name
    }; 



    LRESULT CALLBACK WindowProc(HWND, UINT, WPARAM, LPARAM);

    WCHAR* Win32_CharToWideChar(const char* source);
    char* Win32_WideCharToChar(const WCHAR* source);


    bool Win32_InitWindow(const WindowID wndID, uint32_t cWidth, uint32_t cHeight, const char* title, const WindowSpecs& specs);
    void Win32_TerminateWindow(const WindowID wndID);

    bool Win32_WindowShouldClose(const WindowID wndID);

    void Win32_PollEvents();
    bool Win32_PollEvent(Event* pEvent); 
    bool Win32_WaitEvent(Event* pEvent); 

    bool Win32_Initialize();
    void Win32_Shutdown();

} // namespace wpx