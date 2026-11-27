#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

int Win_Repaint(HWND hWnd);
int g_MouseX = 0;
int g_MouseY = 0;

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
                g_MouseX = (int)(short)LOWORD(lParam);
                g_MouseY = (int)(short)HIWORD(lParam);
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

HBITMAP bitmap;
BITMAPINFO bitmap_info;

int main(int argc, char *argv[]) 
{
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

void putpixel(int x, int y, unsigned int color)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
    {
        return;
    }
    int offset = (y * width + x) * bytes_per_pixel;
    img_buf[offset + 0] = (color) & 0xff; /* B */
    img_buf[offset + 1] = (color >> 8) & 0xff; /* G */
    img_buf[offset + 2] = (color >> 16) & 0xff; /* R */
    img_buf[offset + 3] = (color >> 24) & 0xff; /* A */
}

/* Bresenham line */
void drawline(int x0, int y0, int x1, int y1, unsigned int color)
{
    int dx = abs(x1 - x0);
    int dy = -abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;

    for (;;) 
    {
        putpixel(x0, y0, color);
        if (x0 == x1 && y0 == y1)
            break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

/* Midpoint circle (outline) */
void drawcircle(int cx, int cy, int r, unsigned int color)
{
    int x = 0;
    int y = r;
    int d = 1 - r;

    while (x <= y) 
    {
        putpixel(cx + x, cy + y, color);
        putpixel(cx - x, cy + y, color);
        putpixel(cx + x, cy - y, color);
        putpixel(cx - x, cy - y, color);
        putpixel(cx + y, cy + x, color);
        putpixel(cx - y, cy + x, color);
        putpixel(cx + y, cy - x, color);
        putpixel(cx - y, cy - x, color);

        if (d < 0) {
            d += 2 * x + 3;
        }
        else {
            d += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

/* Square outline */
void drawsquare(int x, int y, int size, unsigned int color)
{
    drawline(x, y, x + size, y, color);
    drawline(x + size, y, x + size, y + size, color);
    drawline(x + size, y + size, x, y + size, color);
    drawline(x, y + size, x, y, color);
}

/* Filled square */
void fillsquare(int x, int y, int size, unsigned int color)
{
    int j;
    for (j = 0; j < size; j++)
        drawline(x, y + j, x + size - 1, y + j, color);
}

int RenderFrame();

int Win_Repaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc;
    HDC rdc;

    RenderFrame();

    hdc = BeginPaint(hWnd, &ps);
    rdc = CreateCompatibleDC(hdc);

    SelectObject(rdc, bitmap);
    BitBlt(hdc, 0, 0, width, height, rdc, 0, 0, SRCCOPY);
    DeleteDC(rdc);
    EndPaint(hWnd, &ps);
    return 0;
}

int RenderFrame()
{
    memset(img_buf, 0, bytes_per_pixel * height * width);
    drawline(width / 2, height/2, g_MouseX, g_MouseY, 0xFFFF0000);
}
