// Simple2DPlatformLevelEditor.cpp : Defines the entry point for the application.
//
#include <windowsx.h>
#include "framework.h"
#include "Simple2DPlatformLevelEditor.h"
#include "SimpleEditorProgram.h"
#include "herrors.h"

#define MAX_LOADSTRING 100

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name
SimpleEditorProgram gSimpleEditor;

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Place code here.
    // 
    // Initialize debug file
    InitDebugFile();

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_SIMPLE2DPLATFORMLEVELEDITOR, szWindowClass, MAX_LOADSTRING);

    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_SIMPLE2DPLATFORMLEVELEDITOR));

    MSG msg = { 0 };
    gSimpleEditor.SetWindowName(L"SimplePlatformer Level Editor by Katy Coe");
    gSimpleEditor.SetBackgroundColour(Colour::Black);
    gSimpleEditor.SetResizableWindow(false);
    //gSimpleEditor.SetupResources();

    // Main message loop:
#if 0
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        gSimpleEditor.DebugLoop(1);
    }
#endif
    while (WM_QUIT != msg.message)
    {
       // Process all pending Windows messages using PeekMessage
       if (::PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
       {
          ::TranslateMessage(&msg); // Translate virtual-key messages into character messages
          ::DispatchMessage(&msg);   // Dispatch the message to the window procedure (WndProc)
       }
       else
       {
          // Execute the main game logic when the message queue is empty
          gSimpleEditor.DebugLoop(1);
       }
    }
    CloseDebugFile();

    return (int) msg.wParam;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_SIMPLE2DPLATFORMLEVELEDITOR));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_SIMPLE2DPLATFORMLEVELEDITOR);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}
//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   //NOTE: We use system metrics to get the exact client area we want
   int w_x = CW_USEDEFAULT;
   int w_w = 800 + (GetSystemMetrics(SM_CXFIXEDFRAME) * 2);
   int w_y = CW_USEDEFAULT;
   int w_h = 600 + GetSystemMetrics(SM_CYCAPTION) + (GetSystemMetrics(SM_CYFIXEDFRAME) * 2) + GetSystemMetrics(SM_CYMENU);


   RECT rcOwner;

   HWND hwndOwner = GetDesktopWindow();
   GetWindowRect(hwndOwner, &rcOwner);

   w_x = (rcOwner.right / 2) - (w_w / 2);
   w_y = (rcOwner.bottom / 2) - (w_h / 2);

   // WS_CLIPCHILDREN: the scene is BitBlt'd over the whole client area in WM_PAINT,
   // so child windows (toolbar, properties panel and its controls) must be clipped
   // out or they get painted over and only reappear when they repaint themselves.
   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
      w_x, w_y, w_w, w_h, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   //gSimpleEditor.WindowHandle = hWnd;

   return TRUE;
}

//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
   if (gSimpleEditor.OnWindowsMessage(hWnd, message, wParam, lParam))
   {
      return 0;
   }

    switch (message)
    {
    case WM_NOTIFY:
       gSimpleEditor.Notify(((LPNMHDR)lParam));
    break;
    case WM_CREATE:
      // TRACE("WM_CREATE CALLED -Initializing Editor");
      // spapp.Init(0);
      // HandleMainMenuEnables(hWnd);
      // SetMenuDefault(hWnd);
       gSimpleEditor.Init(hWnd, hInst);
    break;
    case WM_CLOSE:
       //TRACE("WM_CLOSE: Shutting down editor");
       //spapp.Close();
       gSimpleEditor.Close();
       //Could ask used if they 'really' want to close this window
       DestroyWindow(hWnd);
    break;
       // Mouse clicks
    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_MBUTTONDOWN:
    case WM_MBUTTONUP:
    case WM_RBUTTONDOWN:
    case WM_RBUTTONUP:
    case WM_XBUTTONDOWN:
    case WM_XBUTTONUP:
    {

       // Get absolute mouse co-ordinates relative to top-left corner of application window
       int x = GET_X_LPARAM(lParam);
       int y = GET_Y_LPARAM(lParam);

       // Convert them to co-ordinates relative to the render target child window
       //x -= pSimple2D->RenderTargetX;
       //y -= pSimple2D->RenderTargetY;
       //x = static_cast<int>(static_cast<float>(x) / (static_cast<float>(pSimple2D->RenderTargetW) / pSimple2D->ResolutionX));
       //y = static_cast<int>(static_cast<float>(y) / (static_cast<float>(pSimple2D->RenderTargetH) / pSimple2D->ResolutionY));

       gSimpleEditor.OnMouseButton(message, x, y, wParam);
    }
    break;
    case WM_MOUSEMOVE:
    {
       // Get absolute mouse co-ordinates relative to top-left corner of application window
       int x = GET_X_LPARAM(lParam);
       int y = GET_Y_LPARAM(lParam);

       // Convert them to co-ordinates relative to the render target child window
       //x -= pSimple2D->RenderTargetX;
       //y -= pSimple2D->RenderTargetY;
       //x = static_cast<int>(static_cast<float>(x) / (static_cast<float>(pSimple2D->RenderTargetW) / pSimple2D->ResolutionX));
       //y = static_cast<int>(static_cast<float>(y) / (static_cast<float>(pSimple2D->RenderTargetH) / pSimple2D->ResolutionY));

       gSimpleEditor.OnMouseMove(x, y, wParam);
    }
    break;
    case WM_KEYDOWN:
          {
             gSimpleEditor.OnKeyDown(static_cast<int>(wParam), LOWORD(lParam), static_cast<bool>((lParam >> 30) & 1));
          }
    break;
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);

            gSimpleEditor.OnPaint(hdc);
            // TODO: Add any drawing code that uses hdc here...
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_SIZE:
    {
       UINT width = LOWORD(lParam);
       UINT height = HIWORD(lParam);
      // pSimple2D->OnWindowResize(width, height);
       bool init_resize = (SIZE_RESTORED == wParam || SIZE_MAXIMIZED == wParam);
       gSimpleEditor.OnWindowResize(width, height, init_resize);
       InvalidateRect(hWnd, NULL, true);
    }
    break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
