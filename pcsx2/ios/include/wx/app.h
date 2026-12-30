/*  PCSX2 iOS headless shim: wx/app.h */
#pragma once
#include <wx/defs.h>
#include <wx/string.h>
#include <wx/event.h>

class wxAppConsole
{
public:
    static bool IsMain() { return true; }
    void Yield(bool = false) {}
};
class wxApp : public wxAppConsole {
public:
    void ProcessPendingEvents() {}
};
extern wxApp* wxTheApp;
inline wxApp* wxTheApp = nullptr;
#define wxASSERT(cond) ((void)0)
#define wxASSERT_MSG(cond, msg) ((void)0)
#define wxCHECK(cond, ret) do { if (!(cond)) return (ret); } while (0)
#define wxCHECK_MSG(cond, ret, msg) do { if (!(cond)) return (ret); } while (0)
#define wxEntryStart(argc, argv) (true)
#define wxEntryCleanup() ((void)0)
