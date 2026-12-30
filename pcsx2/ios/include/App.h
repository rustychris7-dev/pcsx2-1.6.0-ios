/*  PCSX2 iOS stub: App.h */
#pragma once
#include <wx/defs.h>
#include <wx/string.h>

class Pcsx2App {
public:
    static bool isShuttingDown;
    static void PostAppMethod(void*) {}
    void ClearPendingSave() {}
    void StartPendingSave() {}
    void DeleteThread(void*) {}
};
extern Pcsx2App& wxGetApp();
inline Pcsx2App& wxGetApp() { static Pcsx2App a; return a; }
#define pxGetApp() wxGetApp()