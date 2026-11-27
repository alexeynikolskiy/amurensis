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

    memcpy(p_state->pScreenBuf, p_state->BackBuffer.pPixelsBuf, p_state->BackBuffer.PixelsBufSize);

    SelectObject(rdc, p_state->ScreenBitmap);
    BitBlt(hdc, 0, 0, p_state->ScreenWidth, p_state->ScreenHeight, rdc, 0, 0, SRCCOPY);
    DeleteDC(rdc);
    EndPaint(p_state->hWnd, &ps);
    return 0;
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
        PostQuitMessage(0);
        exit(0);
        break;

    case WM_MOUSEMOVE:
        IRI_ASSERT(p_state != NULL)
        p_state->MouseX = (int)(short)LOWORD(lParam);
        p_state->MouseY = (int)(short)HIWORD(lParam);
        break;

    case WM_KEYDOWN:
        break;

    case WM_KEYUP:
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

    char* wndClass = "exampleClass";

    WNDCLASSEX wcex;
    HRESULT hres = 0;

    p_state->ScreenWidth = p_frontend->Settings.ScreenWidth;
    p_state->ScreenHeight = p_frontend->Settings.ScreenHeight;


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
        "Window",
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

    ShowWindow(p_state->hWnd, SW_SHOW);
    UpdateWindow(p_state->hWnd);

    p_state->pFrontend = p_frontend;
    p_frontend->pSystemHandle = p_state;
    SetWindowLongPtrW(p_state->hWnd, GWLP_USERDATA, (LONG_PTR)p_state);

    return IRI_RESULT_OK;
}

IriResult IriFrontend_Run(IriFrontend* p_frontend)
{
    IRI_ASSERT(p_frontend != NULL);
    IRI_ASSERT(p_frontend->pSystemHandle != NULL);

    IriWindowsState* p_state = (IriWindowsState*)p_frontend->pSystemHandle;

    while (1) {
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
