/*  PCSX2 iOS headless shim: wx/dynlib.h
 *  Dynamic .dll/.so loading is forbidden on iOS; all operations fail cleanly.
 */

#pragma once

#include <wx/string.h>

#define wxDLLIMPEXP_CORE

class wxDynamicLibrary
{
public:
    enum LoadFlags
    {
       dlLAZY_LOAD = 1,
        dlLOAD_AND_UNLOAD = 2
    };

    wxDynamicLibrary() = default;
    explicit wxDynamicLibrary(const wxString&, int = 0) {}
    ~wxDynamicLibrary() { Unload(); }

    bool Load(const wxString&, int = 0) { return false; }
    bool IsLoaded() const { return false; }
    void Unload() {}
    void* GetSymbol(const wxString&) const { return nullptr; }
    bool HasSymbol(const wxString&) const { return false; }

    static wxString GetDllExt() { return wxString(".dylib"); }
    static wxString CanonicalizeName(const wxString& name, int = 0) { return name; }
    static void* GetModuleHandleFromSymbol(void*) { return nullptr; }
};
