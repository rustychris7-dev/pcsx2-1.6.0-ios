/*  PCSX2 iOS headless shim: wx/fileconf.h */
#pragma once
#include <wx/config.h>

#ifndef wxFileConfig
class wxFileConfig : public wxConfigBase {
public:
    wxFileConfig(const wxString& = wxString(), const wxString& = wxString(),
                 const wxString& = wxString(), const wxString& = wxString(), long = 0) {}
};
#endif
