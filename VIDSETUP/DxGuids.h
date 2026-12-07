// DxGuids.h : the DirectX 5 interface and device GUIDs the program uses (the compiler's own headers are DirectX 3).
// Their values are not in the source: the build copies them from the user's VIDSETUP.EXE (tools/setup_build.py),
// in the order below, linked where StdAfx.cpp's definitions were.
#include <objbase.h>

EXTERN_C const GUID IID_IDirect3D2;
EXTERN_C const GUID IID_IDirect3D;
EXTERN_C const GUID IID_IDirectDraw2;
EXTERN_C const GUID IID_IDirect3DMMXDevice;
EXTERN_C const GUID IID_IDirect3DRampDevice;
EXTERN_C const GUID IID_IDirect3DRGBDevice;
EXTERN_C const GUID IID_IDirect3DHALDevice;
