// CyberGuard | CPSC 362 | Windows API declarations for freestanding cross-build.
// Prevent this header from being included more than once in the same source file.
#pragma once
// Use the official Windows SDK headers when building normally with Visual Studio.
#ifdef _MSC_VER
#ifndef CYBERGUARD_CROSS
// Leave out Windows header features that the project does not need.
#define WIN32_LEAN_AND_MEAN
// Include the standard Windows API for windows, buttons, and messages.
#include <windows.h>
// Include the Windows cryptography API for secure random numbers.
#include <bcrypt.h>
#else
#define CG_MINIMAL
#endif
#else
#define CG_MINIMAL
#endif
// For the cross-build, declare only the Windows types and functions the project needs.
#ifdef CG_MINIMAL
// Define Windows number types and handles, which identify system objects.
using DWORD=unsigned long; using UINT=unsigned int; using BOOL=int; using BYTE=unsigned char; using WORD=unsigned short; using LONG=long; using ULONG=unsigned long; using WPARAM=unsigned long long; using LPARAM=long long; using LRESULT=long long; using HANDLE=void*; using HWND=void*; using HINSTANCE=void*; using HICON=void*; using HCURSOR=void*; using HBRUSH=void*; using HMENU=void*; using HGLOBAL=void*; using HFONT=void*; using ATOM=unsigned short;
// Define how Windows API functions receive arguments and return results.
#define WINAPI __stdcall
// Use the Windows calling convention for callback functions.
#define CALLBACK __stdcall
// Mark functions imported from Windows system libraries.
#define API extern "C" __declspec(dllimport)
// Store screen coordinates and the details of a Windows message.
struct POINT {LONG x,y;}; struct MSG {HWND hwnd;UINT message;WPARAM wParam;LPARAM lParam;DWORD time;POINT pt;DWORD lPrivate;};
// Define the type of function that handles window messages.
using WNDPROC=LRESULT(CALLBACK*)(HWND,UINT,WPARAM,LPARAM);
// Describe a window class, including its message handler and appearance.
struct WNDCLASSA {UINT style;WNDPROC lpfnWndProc;int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HICON hIcon;HCURSOR hCursor;HBRUSH hbrBackground;const char* lpszMenuName;const char* lpszClassName;};
// Get a handle to the running program.
API HINSTANCE WINAPI GetModuleHandleA(const char*);
// End the program and return an exit code.
API void WINAPI ExitProcess(UINT);
// Load the mouse cursor used by the application.
API HCURSOR WINAPI LoadCursorA(HINSTANCE,const char*);
// Register the window class before creating a window.
API ATOM WINAPI RegisterClassA(const WNDCLASSA*);
// Create a window or a control such as a button or text box.
API HWND WINAPI CreateWindowExA(DWORD,const char*,const char*,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,void*);
// Show and update windows, receive messages, and close the message loop.
API BOOL WINAPI ShowWindow(HWND,int); API BOOL WINAPI UpdateWindow(HWND); API BOOL WINAPI GetMessageA(MSG*,HWND,UINT,UINT); API BOOL WINAPI TranslateMessage(const MSG*); API LRESULT WINAPI DispatchMessageA(const MSG*); API LRESULT WINAPI DefWindowProcA(HWND,UINT,WPARAM,LPARAM); API void WINAPI PostQuitMessage(int);
// Send messages to controls, read or change their text, and manage keyboard focus.
API LRESULT WINAPI SendMessageA(HWND,UINT,WPARAM,LPARAM); API BOOL WINAPI SetWindowTextA(HWND,const char*); API int WINAPI GetWindowTextA(HWND,char*,int); API int WINAPI GetWindowTextLengthA(HWND); API BOOL WINAPI DestroyWindow(HWND); API HWND WINAPI SetFocus(HWND); API BOOL WINAPI IsDialogMessageA(HWND,MSG*);
// Create a font and release system drawing objects when they are no longer needed.
API HFONT WINAPI CreateFontA(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,const char*); API BOOL WINAPI DeleteObject(void*);
// Access the clipboard and allocate memory for copied text.
API BOOL WINAPI OpenClipboard(HWND); API BOOL WINAPI EmptyClipboard(); API HANDLE WINAPI SetClipboardData(UINT,HANDLE); API BOOL WINAPI CloseClipboard(); API HGLOBAL WINAPI GlobalAlloc(UINT,unsigned long long); API void* WINAPI GlobalLock(HGLOBAL); API BOOL WINAPI GlobalUnlock(HGLOBAL); API HGLOBAL WINAPI GlobalFree(HGLOBAL);
// Request cryptographically secure random bytes from Windows.
API LONG WINAPI BCryptGenRandom(void*,BYTE*,ULONG,ULONG);
// Tell Windows to use its preferred system random-number generator.
#define BCRYPT_USE_SYSTEM_PREFERRED_RNG 2
// Window style flags control visibility, keyboard focus, borders, and title-bar buttons.
#define WS_CHILD 0x40000000L
#define WS_VISIBLE 0x10000000L
#define WS_TABSTOP 0x00010000L
#define WS_BORDER 0x00800000L
#define WS_OVERLAPPEDWINDOW 0x00CF0000L
#define WS_CAPTION 0x00C00000L
#define WS_SYSMENU 0x00080000L
#define WS_MINIMIZEBOX 0x00020000L
// Text box flags control password masking, scrolling, multiple lines, and read-only output.
#define ES_PASSWORD 0x0020L
#define ES_AUTOHSCROLL 0x0080L
#define ES_MULTILINE 4L
#define ES_READONLY 0x0800L
// Allow a checkbox to change its own checked state when clicked.
#define BS_AUTOCHECKBOX 3L
// Message IDs tell the program when a window is created, destroyed, or receives a command.
#define WM_CREATE 1
#define WM_DESTROY 2
#define WM_COMMAND 0x111
#define WM_SETFONT 0x30
// Text box message IDs set the input limit and password masking character.
#define EM_SETLIMITTEXT 0xC5
#define EM_SETPASSWORDCHAR 0xCC
// Checkbox message IDs read or change the checked state.
#define BM_GETCHECK 0xF0
#define BM_SETCHECK 0xF1
#define BST_CHECKED 1
// Values for showing or hiding windows.
#define SW_SHOW 5
#define SW_HIDE 0
// Use the standard Windows background color.
#define COLOR_WINDOW 5
// Allow Windows to choose the starting position of the window.
#define CW_USEDEFAULT ((int)0x80000000)
// Allocate movable memory for clipboard data.
#define GMEM_MOVEABLE 2
// Identify plain ANSI text on the clipboard.
#define CF_TEXT 1
// Extract the lower 16 bits of a message value to get the control ID.
#define LOWORD(x) ((WORD)(x))
#endif
