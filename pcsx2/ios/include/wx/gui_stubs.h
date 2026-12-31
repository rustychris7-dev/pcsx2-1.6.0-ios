#pragma once
typedef int wxWindowID;
class wxStatusBar;
#pragma once
#include <wx/string.h>
#include <wx/event.h>

class wxWindow {
public:
wxWindow() = default;
wxWindow(wxWindow*, int, const void* = nullptr, const void* = nullptr, long = 0, const wxString& = wxString()) {}
virtual ~wxWindow() = default;
virtual bool Show(bool = true) { return true; }
virtual bool Destroy() { return true; }
virtual void SetTitle(const wxString&) {}
virtual void SetFocus() {}
virtual void Close(bool = false) {}
};

class wxFrame : public wxWindow {
public:
wxFrame() = default;
wxFrame(wxWindow* p, int id, const wxString& t, const void* pos = nullptr, const void* sz = nullptr, long style = 0)
: wxWindow(p, id, pos, sz, style, t) {}
virtual ~wxFrame() = default;
};

class wxTimer {
public:
wxTimer() = default;
wxTimer(void*, int = -1) {}
virtual ~wxTimer() = default;
virtual bool Start(int = -1, bool = false) { return true; }
virtual void Stop() {}
bool IsRunning() const { return false; }
};

class pxActionEvent : public wxEvent {};
class SynchronousActionState {
public:
void SetException() {}
void RethrowException() const {}
};
