#pragma once
#include <wx/string.h>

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

class wxEvent {
public:
virtual ~wxEvent() = default;
void Skip(bool = true) {}
};

class wxCommandEvent : public wxEvent {};
class wxCloseEvent : public wxEvent { public: bool CanVeto() const { return false; } void Veto(bool = true) {} };
class wxSizeEvent : public wxEvent {};
class wxKeyEvent : public wxEvent { public: int GetKeyCode() const { return 0; } bool ShiftDown() const { return false; } bool ControlDown() const { return false; } bool AltDown() const { return false; } };
class wxMouseEvent : public wxEvent { public: int GetX() const { return 0; } int GetY() const { return 0; } };
class wxFocusEvent : public wxEvent {};
class wxTimerEvent : public wxEvent {};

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