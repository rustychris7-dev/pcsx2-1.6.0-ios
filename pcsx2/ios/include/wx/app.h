/*  PCSX2 iOS headless shim: wx/app.h */
#pragma once
#include <wx/defs.h>
#include <wx/string.h>
#include <wx/event.h>

class wxAppConsole
{
public:
    static bool IsMain() { return true; }
    static void Yield() {}
};
class wxApp : public wxAppConsole {};
#define wxTheApp ((wxApp*)nullptr)
#define wxASSERT(cond) ((void)0)
#define wxASSERT_MSG(cond, msg) ((void)0)
#define wxCHECK(cond, ret) do { if (!(cond)) return (ret); } while (0)
#define wxCHECK_MSG(cond, ret, msg) do { if (!(cond)) return (ret); } while (0)
