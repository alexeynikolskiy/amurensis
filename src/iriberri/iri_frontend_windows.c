#include <iriberri.h>
#include <windows.h>

typedef struct _IriWindowsState
{
    IriFrontend* pFrontend;
    
    HWND hWnd;

    u16 ScreenWidth;
    u16 ScreenHeight;
    HBITMAP ScreenBitmap;
    BITMAPINFO ScreenBitmapInfo;
    IriImage BackBuffer;
    char* pScreenBuf;

    int MouseX;
    int MouseY;
    int MouseWheel;
} IriWindowsState;

int IriWindows_Repaint(IriWindowsState *p_state)
{
    PAINTSTRUCT ps;
    HDC hdc;
    HDC rdc;
    IriTime ticks = 0;

    IRI_ASSERT(p_state);
    IRI_ASSERT(p_state->pFrontend);

    IriImage_Clear(&p_state->BackBuffer);
    
    if (p_state->pFrontend->Events.OnPaint)
    {
        ticks = GetTickCount64();
        p_state->pFrontend->Events.OnPaint(p_state->pFrontend, &p_state->BackBuffer, ticks);
    }

    hdc = BeginPaint(p_state->hWnd, &ps);
    rdc = CreateCompatibleDC(hdc);

    //TODO: Need resize?
    memcpy(p_state->pScreenBuf, p_state->BackBuffer.pPixelsBuf, p_state->BackBuffer.PixelsBufSize);

    SelectObject(rdc, p_state->ScreenBitmap);
    BitBlt(hdc, 0, 0, p_state->ScreenWidth, p_state->ScreenHeight, rdc, 0, 0, SRCCOPY);
    DeleteDC(rdc);
    EndPaint(p_state->hWnd, &ps);
    return 0;
}

static void IriWindows_MouseBtnDownHlp(IriWindowsState* p_state, u32 code)
{
    IRI_ASSERT(p_state != NULL);
    IRI_ASSERT(p_state->pFrontend != NULL);
    if (p_state->pFrontend->Events.OnMouseButtonDown)
    {
        p_state->pFrontend->Events.OnMouseButtonDown(p_state->pFrontend, code);

    }
}

static void IriWindows_MouseBtnUpHlp(IriWindowsState* p_state, u32 code)
{
    IRI_ASSERT(p_state != NULL);
    IRI_ASSERT(p_state->pFrontend != NULL);
    if (p_state->pFrontend->Events.OnMouseButtonUp)
    {
        p_state->pFrontend->Events.OnMouseButtonUp(p_state->pFrontend, code);

    }
}

LRESULT CALLBACK IriWindows_WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    IriWindowsState* p_state = (IriWindowsState*)GetWindowLongPtrW(hWnd, GWLP_USERDATA);
    switch (message)
    {
    case WM_PAINT:
        IriWindows_Repaint(p_state);
        break;

    case WM_DESTROY:
        IRI_ASSERT(p_state != NULL);
        IRI_ASSERT(p_state->pFrontend != NULL);
        if (p_state->pFrontend->Events.OnDestroy)
        {
            p_state->pFrontend->Events.OnDestroy(p_state->pFrontend);
        }
        PostQuitMessage(0);
        exit(0);
        break;

    case WM_LBUTTONDOWN:
        IriWindows_MouseBtnDownHlp(p_state, IRI_MOUSE_BTN_L);
        break;
    case WM_RBUTTONDOWN:
        IriWindows_MouseBtnDownHlp(p_state, IRI_MOUSE_BTN_R);
        break;
    case WM_MBUTTONDOWN:
        IriWindows_MouseBtnDownHlp(p_state, IRI_MOUSE_BTN_M);
        break;
    case WM_XBUTTONDOWN:
        IriWindows_MouseBtnDownHlp(p_state, IRI_MOUSE_BTN_X);
        break;
    case WM_LBUTTONUP:
        IriWindows_MouseBtnUpHlp(p_state, IRI_MOUSE_BTN_L);
        break;
    case WM_MBUTTONUP:
        IriWindows_MouseBtnUpHlp(p_state, IRI_MOUSE_BTN_M);
        break;
    case WM_RBUTTONUP:
        IriWindows_MouseBtnUpHlp(p_state, IRI_MOUSE_BTN_R);
        break;
    case WM_XBUTTONUP:
        IriWindows_MouseBtnUpHlp(p_state, IRI_MOUSE_BTN_R);
        break;
    case WM_MOUSEHWHEEL:
        IRI_ASSERT(p_state != NULL);
        IRI_ASSERT(p_state->pFrontend != NULL);
        if (p_state->pFrontend->Events.OnMouseWheel)
        {
            p_state->MouseWheel = (int)(short)LOWORD(wParam);
            p_state->pFrontend->Events.OnMouseWheel(p_state->pFrontend, p_state->MouseWheel);
        }
        break;
    case WM_MOUSEMOVE:
        IRI_ASSERT(p_state != NULL);
        IRI_ASSERT(p_state->pFrontend != NULL);
        if (p_state->pFrontend->Events.OnMouseMove)
        {
            p_state->MouseX = (int)(short)LOWORD(lParam);
            p_state->MouseY = (int)(short)HIWORD(lParam);
            p_state->pFrontend->Events.OnMouseMove(p_state->pFrontend, p_state->MouseX, p_state->MouseY);
        }
        break;

    case WM_KEYDOWN:
        IRI_ASSERT(p_state != NULL);
        IRI_ASSERT(p_state->pFrontend != NULL);
        if (p_state->pFrontend->Events.OnKeyDown)
        {
            p_state->pFrontend->Events.OnKeyDown(p_state->pFrontend, (u32)wParam);
        }
        break;

    case WM_KEYUP:
        IRI_ASSERT(p_state != NULL);
        IRI_ASSERT(p_state->pFrontend != NULL);
        if (p_state->pFrontend->Events.OnKeyUp)
        {
            p_state->pFrontend->Events.OnKeyUp(p_state->pFrontend, (u32)wParam);
        }
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

IriResult IriFrontend_Setup(IriFrontend* p_frontend)
{
    IRI_ASSERT(p_frontend != NULL);
    if (p_frontend->pSystemHandle != NULL)
    {
        return IRI_RESULT_BADSTATE;
    }

    IriWindowsState* p_state = IRI_ALLOCATE(sizeof(IriWindowsState));
    IRI_ASSERT(p_state);
    memset(p_state, 0, sizeof(*p_state));

    WCHAR* wndClass = L"exampleClass";

    WNDCLASSEX wcex;
    HRESULT hres = 0;

    p_state->ScreenWidth = p_frontend->Settings.ScreenWidth;
    p_state->ScreenHeight = p_frontend->Settings.ScreenHeight;
    IriImage_Create(&p_state->BackBuffer, p_state->ScreenWidth, p_state->ScreenHeight);

    memset(&wcex, 0, sizeof(wcex));
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = IriWindows_WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = GetModuleHandle(NULL);
    wcex.hCursor = LoadCursor(NULL, IDC_CROSS);
    wcex.hbrBackground = (HBRUSH)COLOR_WINDOW;
    wcex.lpszClassName = wndClass;

    hres = RegisterClassEx(&wcex);

    p_state->hWnd = CreateWindow(
        wndClass,
        L"Window",
        WS_OVERLAPPEDWINDOW,
        0,
        0,
        p_state->ScreenWidth,
        p_state->ScreenHeight,
        NULL,
        NULL,
        GetModuleHandle(NULL),
        NULL
    );
    DWORD fff = GetLastError();


    memset(&p_state->ScreenBitmapInfo, 0, sizeof(p_state->ScreenBitmapInfo));
    p_state->ScreenBitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    p_state->ScreenBitmapInfo.bmiHeader.biWidth = p_state->ScreenWidth;
    p_state->ScreenBitmapInfo.bmiHeader.biHeight = -((int)p_state->ScreenHeight);
    p_state->ScreenBitmapInfo.bmiHeader.biPlanes = 1;
    p_state->ScreenBitmapInfo.bmiHeader.biBitCount = sizeof(IriColor) * 8;
    p_state->ScreenBitmapInfo.bmiHeader.biCompression = BI_RGB;
    p_state->ScreenBitmapInfo.bmiHeader.biSizeImage =
        p_state->ScreenWidth * p_state->ScreenHeight * (p_state->ScreenBitmapInfo.bmiHeader.biBitCount / 8);

    p_state->ScreenBitmap = CreateDIBSection(NULL, &p_state->ScreenBitmapInfo, DIB_RGB_COLORS,
        (void**)&p_state->pScreenBuf, 0, 0);

    memset(p_state->pScreenBuf, 0, p_state->ScreenBitmapInfo.bmiHeader.biSizeImage);

    p_state->pFrontend = p_frontend;
    p_frontend->pSystemHandle = p_state;
    SetWindowLongPtrW(p_state->hWnd, GWLP_USERDATA, (LONG_PTR)p_state);

    ShowWindow(p_state->hWnd, SW_SHOW);
    UpdateWindow(p_state->hWnd);

    return IRI_RESULT_OK;
}

IriResult IriFrontend_Run(IriFrontend* p_frontend)
{
    IRI_ASSERT(p_frontend != NULL);
    IRI_ASSERT(p_frontend->pSystemHandle != NULL);

    IriWindowsState* p_state = (IriWindowsState*)p_frontend->pSystemHandle;
    p_frontend->Running = 1;

    while (p_frontend->Running)
    {
        MSG msg;
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                return 0;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else {
            InvalidateRect(p_state->hWnd, NULL, FALSE);
        }
    }
    return 0;
}

IriResult IriFrontend_Stop(IriFrontend* p_frontend)
{
    IRI_ASSERT(p_frontend != NULL);
    IRI_ASSERT(p_frontend->pSystemHandle != NULL);

    IriWindowsState* p_state = (IriWindowsState*)p_frontend->pSystemHandle;
    p_frontend->Running = 0;
    return IRI_RESULT_OK;
}

IriResult IriFrontend_Destroy(IriFrontend* p_frontend)
{
    IRI_ASSERT(p_frontend != NULL);
    IRI_ASSERT(p_frontend->pSystemHandle != NULL);

    IriFrontend_Stop(p_frontend);

    IriWindowsState* p_state = (IriWindowsState*)p_frontend->pSystemHandle;

    DestroyWindow(p_state->hWnd);
    return IRI_RESULT_OK;

}
