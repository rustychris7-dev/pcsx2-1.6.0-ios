/*  PCSX2 iOS headless shim: wx/event.h */
#pragma once
#include <wx/defs.h>
#include <wx/string.h>

typedef int wxEventType;
class wxEvent { public: virtual ~wxEvent() = default; void Skip(bool = true) {} virtual wxEvent* Clone() const { return new wxEvent(*this); } int GetId() const { return 0; } void SetEventType(wxEventType){} void StopPropagation(){} void ResumePropagation(int){} int StopPropagation_() { return 0; } bool ShouldPropagate() const { return false; } };
class wxCommandEvent : public wxEvent { public: int GetInt() const { return 0; } long GetExtraLong() const { return 0; } wxString GetString() const { return wxString(); } void SetInt(int) {} void SetString(const wxString&) {} void SetExtraLong(long) {} wxEvent* Clone() const override { return new wxCommandEvent(*this); } };
class wxEvtHandler { public: virtual ~wxEvtHandler() = default; void Bind(...){} void Unbind(...){} };

#define wxDECLARE_EVENT_TABLE()
#define wxBEGIN_EVENT_TABLE(a,b)
#define wxEND_EVENT_TABLE()
#define EVT_MENU(id, fn)
#define EVT_BUTTON(id, fn)
#define wxCommandEventHandler(func) nullptr
#define wxDECLARE_DYNAMIC_CLASS_NO_ASSIGN(x)
#define wxIMPLEMENT_DYNAMIC_CLASS(x,y)
#define wxDEFINE_EVENT(name, type) inline wxEventType name = 0;
#define wxDECLARE_EVENT(name, type) extern wxEventType name;

enum { wxEVT_NULL = 0, wxEVT_CLOSE_WINDOW=1, wxEVT_TIMER=2, wxEVT_PAINT=3, wxEVT_SIZE=4, wxEVT_MOVE=5, wxEVT_ACTIVATE=6, wxEVT_SET_FOCUS=7, wxEVT_KILL_FOCUS=8, wxEVT_KEY_DOWN=9, wxEVT_KEY_UP=10, wxEVT_CHAR=11, wxEVT_LEFT_DOWN=12, wxEVT_LEFT_UP=13, wxEVT_MOTION=14 };
inline wxEventType pxEVT_SSE_MXCSR = 0;
inline wxEventType pxEVT_SSE_SAVELOAD = 0;
inline wxEventType pxEVT_OOMEMORY = 0;
inline wxEventType pxEVT_SemaphorePing = 0;
inline wxEventType pxEVT_PingEvent = 0;
inline wxEventType pxEVT_PingResult = 0;
inline wxEventType pxEVT_GenericCommand = 0;
inline wxEventType pxEVT_FreezeThread = 0;
inline wxEventType pxEVT_ResumeThread = 0;
inline wxEventType pxEVT_CancelThread = 0;
inline wxEventType pxEVT_ExecCommand = 0;
inline wxEventType pxEVT_ThreadTermination = 0;
inline wxEventType pxEVT_CoreThreadStatus = 0;
inline wxEventType pxEVT_ExceptionEvent = 0;
inline wxEventType pxEVT_AssertEvent = 0;

class wxCloseEvent : public wxEvent { public: void Veto(bool=true){} bool CanVeto() const { return true; } wxEvent* Clone() const override { return new wxCloseEvent(*this);} };
class wxFocusEvent : public wxEvent { public: wxEvent* Clone() const override { return new wxFocusEvent(*this);} };
class wxKeyEvent : public wxEvent { public: int GetKeyCode() const { return 0; } bool ControlDown() const { return false; } bool ShiftDown() const { return false; } bool AltDown() const { return false; } wxEvent* Clone() const override { return new wxKeyEvent(*this);} };
class wxMouseEvent : public wxEvent { public: wxEvent* Clone() const override { return new wxMouseEvent(*this);} };
class wxSizeEvent : public wxEvent { public: wxEvent* Clone() const override { return new wxSizeEvent(*this);} };
class wxTimerEvent : public wxEvent { public: wxEvent* Clone() const override { return new wxTimerEvent(*this);} };
class wxActivateEvent : public wxEvent { public: bool GetActive() const { return true; } wxEvent* Clone() const override { return new wxActivateEvent(*this);} };
class wxMoveEvent : public wxEvent { public: wxEvent* Clone() const override { return new wxMoveEvent(*this);} };
class wxPaintEvent : public wxEvent { public: wxEvent* Clone() const override { return new wxPaintEvent(*this);} };

class pxActionEvent : public wxEvent { public: wxEvent* Clone() const override { return new pxActionEvent(*this);} };
class BaseMessageBoxEvent : public wxEvent { public: wxEvent* Clone() const override { return new BaseMessageBoxEvent(*this);} };
class pxExceptionEvent : public wxEvent { public: wxEvent* Clone() const override { return new pxExceptionEvent(*this);} };
class pxMessageBoxEvent : public BaseMessageBoxEvent { public: wxEvent* Clone() const override { return new pxMessageBoxEvent(*this);} };
class pxAssertionEvent : public wxEvent { public: wxEvent* Clone() const override { return new pxAssertionEvent(*this);} };
class CoreThreadStatusEvent : public wxEvent { public: wxEvent* Clone() const override { return new CoreThreadStatusEvent(*this);} };
class pxPingEvent : public wxEvent { public: wxEvent* Clone() const override { return new pxPingEvent(*this);} };
class pxRpcEvent : public wxEvent { public: wxEvent* Clone() const override { return new pxRpcEvent(*this);} };
class SysExecEvent : public wxEvent { public: wxEvent* Clone() const override { return new SysExecEvent(*this);} };
