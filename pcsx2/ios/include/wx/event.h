/*  PCSX2 iOS headless shim: wx/event.h */
#pragma once
#include <wx/defs.h>
#include <wx/string.h>

typedef int wxEventType;
class wxEvent { public: virtual ~wxEvent() = default; void Skip(bool = true) {} };
class wxCommandEvent : public wxEvent { public: int GetInt() const { return 0; } wxString GetString() const { return wxString(); } void SetInt(int) {} void SetString(const wxString&) {} };
class wxEvtHandler { public: virtual ~wxEvtHandler() = default; };
#define wxDECLARE_EVENT_TABLE()
#define wxBEGIN_EVENT_TABLE(a,b)
#define wxEND_EVENT_TABLE()
#define EVT_MENU(id, fn)
#define EVT_BUTTON(id, fn)
#define wxCommandEventHandler(func) nullptr
