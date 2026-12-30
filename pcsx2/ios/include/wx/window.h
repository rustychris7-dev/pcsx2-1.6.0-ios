/*  PCSX2 iOS headless shim: wx/window.h (minimal GUI stubs) */
#pragma once
#include <wx/defs.h>
#include <wx/string.h>
#include <wx/gdicmn.h>
#include <wx/event.h>

typedef int wxWindowID;
typedef int wxAlignment;
enum { wxID_ANY_ = -1 };
#define wxSIZE_AUTO 0
#define wxVERTICAL 0x0008
#define wxHORIZONTAL 0x0004
#define wxALIGN_CENTRE_HORIZONTAL 0x0100
#define wxALIGN_CENTER_HORIZONTAL wxALIGN_CENTRE_HORIZONTAL
#define wxALIGN_CENTRE_VERTICAL 0x0200
#define wxEXPAND 0x2000
#define wxALL 0x0002
#define wxLEFT 0x0010
#define wxRIGHT 0x0020
#define wxTOP 0x0040
#define wxBOTTOM 0x0080
#define wxSTRETCH_NOT 0
#define wxDEFAULT_FRAME_STYLE 0
#define wxTAB_TRAVERSAL 0
#define wxRESIZE_BORDER 0
#define wxCAPTION 0
#define wxSYSTEM_MENU 0
#define wxCLOSE_BOX 0
#define wxMINIMIZE_BOX 0
#define wxMAXIMIZE_BOX 0

class wxWindow : public wxEvtHandler {
public:
    wxWindow() = default;
    wxWindow(wxWindow*, wxWindowID, const wxString& = wxString(), const wxPoint& = wxDefaultPosition, const wxSize& = wxDefaultSize, long = 0) {}
    virtual ~wxWindow() = default;
    virtual bool Show(bool = true) { return true; }
    virtual void Hide() {}
    virtual void Close(bool = false) {}
    virtual void Destroy() {}
    virtual bool IsShown() const { return false; }
    virtual void SetSizer(void*) {}
    virtual void SetClientSize(const wxSize&) {}
    virtual void SetSize(const wxSize&) {}
    virtual wxSize GetSize() const { return wxDefaultSize; }
    virtual wxSize GetClientSize() const { return wxDefaultSize; }
    virtual void SetPosition(const wxPoint&) {}
    virtual wxPoint GetPosition() const { return wxDefaultPosition; }
    virtual void Centre() {}
    virtual bool Enable(bool = true) { return true; }
    virtual void SetFocus() {}
    virtual wxWindow* GetParent() const { return nullptr; }
    virtual void SetName(const wxString&) {}
    virtual void SetLabel(const wxString&) {}
    virtual wxString GetLabel() const { return wxString(); }
    virtual void Fit() {}
    virtual void Layout() {}
    virtual void Refresh() {}
};

class wxControl : public wxWindow { public: using wxWindow::wxWindow; };
class wxPanel : public wxWindow { public: using wxWindow::wxWindow; };
class wxFrame : public wxWindow { public: using wxWindow::wxWindow; void SetStatusBar(void*) {} void SetMenuBar(void*) {} };
class wxStatusBar : public wxWindow { public: using wxWindow::wxWindow; void SetStatusText(const wxString&, int=0) {} };

class wxSizerItem {
public:
    wxWindow* GetWindow() const { return nullptr; }
};
class wxSizer {
public:
    wxSizerItem* Add(wxWindow*, int=0, int=0, int=0, wxWindow* = nullptr) { return nullptr; }
    wxSizerItem* Add(wxSizer*, int=0, int=0, int=0, wxWindow* = nullptr) { return nullptr; }
    wxSizerItem* AddSpacer(int) { return nullptr; }
};
class wxBoxSizer : public wxSizer { public: explicit wxBoxSizer(int = 0) {} };

struct pxWindowAndFlags { wxWindow* window=nullptr; int flags=0; };
class wxPanelWithHelpers : public wxPanel { public: using wxPanel::wxPanel; };

typedef int wxCheckBoxState;
enum { wxCHK_2STATE=0, wxCHK_3STATE=1, wxCHK_UNDETERMINED=2, wxCHK_CHECKED=1, wxCHK_UNCHECKED=0 };
class pxStaticText : public wxControl { public: using wxControl::wxControl; void SetLabel(const wxString&){} };
class pxCheckBox : public wxCheckBox { public: using wxCheckBox::wxCheckBox; };
class wxCheckBox : public wxControl {
public: using wxControl::wxControl; bool GetValue() const { return false; } bool IsChecked() const { return GetValue(); } void SetValue(bool) {} wxCheckBoxState Get3StateValue() const { return 0; } void Set3StateValue(wxCheckBoxState) {} };
class wxRadioButton : public wxControl { public: using wxControl::wxControl; bool GetValue() const { return false; } void SetValue(bool) {} };

class wxFont { public: wxFont()=default; wxFont(int, int, int, int) {} };
class wxClientDC { public: explicit wxClientDC(wxWindow*) {} };
class wxTimer { public: void Start(int=-1, bool=false) {} void Stop() {} };
