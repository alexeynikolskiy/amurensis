#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

int Win_Repaint(HWND hWnd);

LRESULT CALLBACK Win_WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
        switch (message)
        {
        case WM_PAINT:
                Win_Repaint(hWnd);
                break;

        case WM_DESTROY:
                PostQuitMessage(0);
                exit(0);
                break;

        case WM_MOUSEMOVE:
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

int width = 800;
int height = 600;
int bytes_per_pixel = 4;
char *img_buf;
int i = 0;

HBITMAP bitmap;
BITMAPINFO bitmap_info;

int main(int argc, char *argv[]) {
        char *wndClass = "exampleClass";

        WNDCLASSEX wcex;
        HRESULT hres = 0;
        HWND hWnd;

        memset(&wcex, 0, sizeof(wcex));
        wcex.cbSize =        sizeof(WNDCLASSEX);
        wcex.style =         CS_HREDRAW | CS_VREDRAW;
        wcex.lpfnWndProc =   Win_WndProc;
        wcex.cbClsExtra =    0;
        wcex.cbWndExtra =    0;
        wcex.hInstance =     GetModuleHandle(NULL);
        wcex.hCursor =       LoadCursor(NULL, IDC_CROSS);
        wcex.hbrBackground = (HBRUSH)COLOR_WINDOW;
        wcex.lpszClassName = wndClass;

        hres = RegisterClassEx(&wcex);

        hWnd = CreateWindow(
                wndClass,
                "Window",
                WS_OVERLAPPEDWINDOW,
                0,
                0,
                width,
                height,
                NULL,
                NULL,
                GetModuleHandle(NULL),
                NULL
        );

        memset(&bitmap_info, 0, sizeof(bitmap_info));
        bitmap_info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bitmap_info.bmiHeader.biWidth = width;
        bitmap_info.bmiHeader.biHeight = -((int)height);
        bitmap_info.bmiHeader.biPlanes = 1;
        bitmap_info.bmiHeader.biBitCount = 32;
        bitmap_info.bmiHeader.biCompression = BI_RGB;
        bitmap_info.bmiHeader.biSizeImage =
                width * height * (bitmap_info.bmiHeader.biBitCount / 8);

        bitmap = CreateDIBSection(NULL, &bitmap_info, DIB_RGB_COLORS,
                (void **)&img_buf, 0, 0);

        memset(img_buf, 0, bitmap_info.bmiHeader.biSizeImage);

        ShowWindow(hWnd, SW_SHOW);
        UpdateWindow(hWnd);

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
                        InvalidateRect(hWnd, NULL, FALSE);
                }
        }
        return 0;
}

int Win_Repaint(HWND hWnd)
{
        PAINTSTRUCT ps;
        HDC hdc;
        HDC rdc;

        if (i < width * height * bytes_per_pixel) {
                img_buf[i] = 0xff;
                i++;
        }

        hdc = BeginPaint(hWnd, &ps);
        rdc = CreateCompatibleDC(hdc);

        SelectObject(rdc, bitmap);
        BitBlt(hdc, 0, 0, width, height, rdc, 0, 0, SRCCOPY);
        DeleteDC(rdc);
        EndPaint(hWnd, &ps);
        return 0;
}
