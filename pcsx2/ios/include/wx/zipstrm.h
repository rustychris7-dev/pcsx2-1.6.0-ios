/*  PCSX2 iOS headless shim: wx/zipstrm.h */
#pragma once
#include <wx/stream.h>
class wxZipInputStream : public wxInputStream { public: explicit wxZipInputStream(wxInputStream*) {} };
class wxZipOutputStream : public wxOutputStream { public: explicit wxZipOutputStream(wxOutputStream*) {} };
