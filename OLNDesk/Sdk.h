#ifndef Sdk_H
#define Sdk_H

    #define CRT_SECURE_NO_WARNINGS

    //#define NDAPI   __stdcall
    #define NDAPI       STDMETHODCALLTYPE
    #define NDAPIV      STDMETHODVCALLTYPE

    //  enable C-like macros
    #define COBJMACROS
    #define CINTERFACE

    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>

    #include <tchar.h>
    #include <crtdbg.h>
    #include <process.h>
   
    // may need undef STRSAFE_LIB_IMPL
    #include <strsafe.h>

    //  SELFREG_E_CLASS, IConnectionPointContainer, IConnectionPoint
    #pragma warning(disable: 4201)
    #include <olectl.h>
    #pragma warning(default: 4201)

    //  SHDeleteKeyW
    #include <shlwapi.h>

    //  IStream
    #include <ObjIdl.h>

    //  IShellFolder
    #include <Shobjidl.h>
    #include <Shlobj.h>

    //  file dialogs
    #include <commdlg.h>

    //  WIC decoders
    #include <wincodec.h>

    //  MSI
    #include <msi.h>

    //  VARENUM
    #include <WTypes.h>

    //  CreateToolhelp32Snapshot
    #include <TlHelp32.h>

    //  HIMETRIC units per inch
    #define HIMETRIC_INCH   2540

#endif  //  Sdk_H
