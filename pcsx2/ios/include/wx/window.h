/*  PCSX2 iOS headless shim: wx/window.h */
#pragma once
#include <wx/string.h>
#include <wx/event.h>
#include <wx/gdicmn.h>
#include <cstddef>
#include <cstdint>

#ifndef wxID_ANY
#define wxID_ANY (-1)
#endif
#ifndef wxVERTICAL
#define wxVERTICAL 0x0008
#define wxHORIZONTAL 0x0004
#endif
#ifndef wxALL
#define wxALL 0
#endif
#ifndef wxEXPAND
#define wxEXPAND 0
#endif
#ifndef wxALIGN_CENTER
#define wxALIGN_CENTER 0
#define wxALIGN_CENTER_VERTICAL 0
#define wxALIGN_LEFT 0
#define wxALIGN_RIGHT 0
#endif
#ifndef wxDEFAULT_FRAME_STYLE
#define wxDEFAULT_FRAME_STYLE 0
#endif
#ifndef wxST_NO_AUTORESIZE
#define wxST_NO_AUTORESIZE 0
#endif
#ifndef wxTAB_TRAVERSAL
#define wxTAB_TRAVERSAL 0
#endif

class wxWindow;
class wxSizer;
class wxMenuBar;
class wxStatusBar;

class wxWindow {
public:
    wxWindow() = default;
    wxWindow(wxWindow*, int = wxID_ANY, const wxPoint& = wxDefaultPosition, const wxSize& = wxDefaultSize, long = 0, const wxString& = wxString()) {}
    virtual ~wxWindow() = default;
    virtual bool Show(bool = true) { return true; }
    virtual void Hide() {}
    virtual bool IsShown() const { return false; }
    virtual void SetLabel(const wxString&) {}
    virtual wxString GetLabel() const { return wxString(); }
    virtual void SetName(const wxString&) {}
    virtual wxString GetName() const { return wxString(); }
    virtual void Enable(bool = true) {}
    virtual void Disable() {}
    virtual bool IsEnabled() const { return true; }
    virtual void SetId(int id) { m_id = id; }
    virtual int GetId() const { return m_id; }
    virtual void SetClientSize(const wxSize&) {}
    virtual wxSize GetClientSize() const { return wxDefaultSize; }
    virtual void SetSize(const wxSize&) {}
    virtual void Fit() {}
    virtual void Layout() {}
    virtual void SetSizer(wxSizer*) {}
    virtual wxSizer* GetSizer() const { return nullptr; }
    virtual wxWindow* GetParent() const { return nullptr; }
    virtual void Destroy() {}
    virtual bool Close(bool = false) { return true; }
    void Bind(const void*, void*, int = wxID_ANY) {}
protected:
    int m_id = wxID_ANY;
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
class wxCheckBox : public wxControl {
public:
    using wxControl::wxControl;
    bool GetValue() const { return false; }
    bool IsChecked() const { return GetValue(); }
    void SetValue(bool) {}
    wxCheckBoxState Get3StateValue() const { return 0; }
    void Set3StateValue(wxCheckBoxState) {}
};
class wxRadioButton : public wxControl { public: using wxControl::wxControl; bool GetValue() const { return false; } void SetValue(bool) {} };

class wxFont { public: wxFont()=default; wxFont(int, int, int, int) {} };
class wxClientDC { public: explicit wxClientDC(wxWindow*) {} };
class wxTimer { public: void Start(int=-1, bool=false) {} void Stop() {} };

#include <wx/gui_stubs.h>
