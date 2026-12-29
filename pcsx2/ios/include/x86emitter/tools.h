/*  PCSX2 iOS headless shim: x86emitter/tools.h
 *  Replaces the x86 CPU capability/emit header with an Apple A12 (NEON + SIMDE)
 *  description. No x86 opcode emitter or inline assembly.
 */

#pragma once

#include "Pcsx2Defs.h"
#include "Utilities/Dependencies.h"
#include "Utilities/Assertions.h"
#include <wx/filename.h>

enum x86VendorType
{
    x86Vendor_Intel = 0,
    x86Vendor_AMD = 1,
    x86Vendor_Unknown = 2
};

class x86capabilities
{
public:
    bool isIdentified = true;
    x86VendorType VendorID = x86Vendor_Unknown;
    uint FamilyID = 12;
    uint Model = 0;
    uint TypeID = 0;
    uint StepID = 0;

    u32 Flags = 0;
    u32 Flags2 = 0;
    u32 EFlags = 0;
    u32 EFlags2 = 0;
    u32 SEFlag = 0;

    char VendorName[16];
    char FamilyName[50];

    union
    {
        struct
        {
            u32 hasFloatingPointUnit : 1;
            u32 hasVirtual8086ModeEnhancements : 1;
            u32 hasDebuggingExtensions : 1;
            u32 hasPageSizeExtensions : 1;
            u32 hasTimeStampCounter : 1;
            u32 hasModelSpecificRegisters : 1;
            u32 hasPhysicalAddressExtension : 1;
            u32 hasCOMPXCHG8BInstruction : 1;
            u32 hasAdvancedProgrammableInterruptController : 1;
            u32 hasSEPFastSystemCall : 1;
            u32 hasMemoryTypeRangeRegisters : 1;
            u32 hasPTEGlobalFlag : 1;
            u32 hasMachineCheckArchitecture : 1;
            u32 hasConditionalMoveAndCompareInstructions : 1;
            u32 hasFGPageAttributeTable : 1;
            u32 has36bitPageSizeExtension : 1;
            u32 hasProcessorSerialNumber : 1;
            u32 hasCFLUSHInstruction : 1;
            u32 hasDebugStore : 1;
            u32 hasACPIThermalMonitorAndClockControl : 1;
            u32 hasFastStreamingSIMDExtensionsSaveRestore : 1;
            u32 hasStreamingSIMDExtensions : 1;
            u32 hasStreamingSIMD2Extensions : 1;
            u32 hasSelfSnoop : 1;
            u32 hasMultiThreading : 1;
            u32 hasThermalMonitor : 1;
            u32 hasIntel64BitArchitecture : 1;
            u32 hasStreamingSIMD3Extensions : 1;
            u32 hasSupplementalStreamingSIMD3Extensions : 1;
            u32 hasStreamingSIMD4Extensions : 1;
            u32 hasStreamingSIMD4Extensions2 : 1;
            u32 hasAVX : 1;
            u32 hasAVX2 : 1;
            u32 hasBMI1 : 1;
            u32 hasBMI2 : 1;
            u32 hasFMA : 1;
            u32 hasAMD64BitArchitecture : 1;
            u32 hasStreamingSIMD4ExtensionsA : 1;
        };
        u64 AllCapabilities;
    };

    u32 PhysicalCores = 6; // Apple A12: 2 performance + 4 efficiency cores
    u32 LogicalCores = 6;

    x86capabilities()
    {
        AllCapabilities = 0;
        VendorName[0] = FamilyName[0] = '\0';
        std::strcpy(VendorName, "Apple");
        std::strcpy(FamilyName, "Apple A12 Bionic");
        hasFloatingPointUnit = 1;
        hasMultiThreading = 1;
        // SIMDE maps SSE1-4.2 intrinsics onto NEON on arm64.
        hasStreamingSIMDExtensions = 1;
        hasStreamingSIMD2Extensions = 1;
        hasStreamingSIMD3Extensions = 1;
        hasSupplementalStreamingSIMD3Extensions = 1;
        hasStreamingSIMD4Extensions = 1;
        hasStreamingSIMD4Extensions2 = 1;
    }

    void Identify() {}
    void CountCores() {}
    wxString GetTypeName() const { return wxString("Apple A12 Bionic (NEON/SIMDE)"); }
    u32 CalculateMHz() const { return 0; }
    void SIMD_EstablishMXCSRmask() {}

protected:
    s64 _CPUSpeedHz(u64) const { return 0; }
    void CountLogicalCores() {}
};

enum SSE_RoundMode
{
    SSE_RoundMode_FIRST = 0,
    SSEround_Nearest = 0,
    SSEround_NegInf,
    SSEround_PosInf,
    SSEround_Chop,
    SSE_RoundMode_COUNT
};

ImplementEnumOperators(SSE_RoundMode);

union SSE_MXCSR
{
    u32 bitmask;
    struct
    {
        u32 InvalidOpFlag : 1,
            DenormalFlag : 1,
            DivideByZeroFlag : 1,
            OverflowFlag : 1,
            UnderflowFlag : 1,
            PrecisionFlag : 1,
            DenormalsAreZero : 1,
            InvalidOpMask : 1,
            DenormalMask : 1,
            DivideByZeroMask : 1,
            OverflowMask : 1,
            UnderflowMask : 1,
            PrecisionMask : 1,
            RoundingControl : 2,
            FlushToZero : 1;
    };

    SSE_MXCSR() : bitmask(0x1f80) {}

    SSE_RoundMode GetRoundMode() const { return SSEround_Nearest; }
    SSE_MXCSR& SetRoundMode(SSE_RoundMode) { return *this; }
    SSE_MXCSR& ClearExceptionFlags() { return *this; }
    SSE_MXCSR& EnableExceptions() { return *this; }
    SSE_MXCSR& DisableExceptions() { return *this; }
    SSE_MXCSR& ApplyReserveMask() { return *this; }

    bool operator==(const SSE_MXCSR& right) const { return bitmask == right.bitmask; }
    bool operator!=(const SSE_MXCSR& right) const { return bitmask != right.bitmask; }
};

extern __aligned16 x86capabilities x86caps;
extern SSE_MXCSR MXCSR_Mask;
