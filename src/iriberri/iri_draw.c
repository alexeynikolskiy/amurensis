#include <iriberri.h>
#include <stdlib.h>

IriColor IriColor_Make(u8 r, u8 g, u8 b, u8 a)
{
    return ((u32)a << 24) |
        ((u32)r << 16) |
        ((u32)g << 8) |
        ((u32)b);
}

void IriDraw_Pixel(IriImage* p_image, int x, int y, IriColor color)
{ 
    IRI_ASSERT(p_image != NULL);
    
    if (p_image->pPixelsBuf == NULL)
    {
        return;
    }

    if (x < 0 || x >= p_image->Width || y < 0 || y >= p_image->Height)
    {
        return;
    }

    u32 offset = (u32)(y * p_image->Width + x);
    if (p_image->PixelsBufSize <= (offset * sizeof(IriColor)))
    {
        return;
    }
    p_image->pPixelsBuf[offset] = color;
}

// Bresenham line
void IriDraw_Line(IriImage* p_image, int x0, int y0, int x1, int y1, IriColor color)
{
    int dx = abs(x1 - x0);
    int dy = -abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;

    while (1)
    {
        IriDraw_Pixel(p_image, x0, y0, color);
        if (x0 == x1 && y0 == y1)
        {
            break;
        }
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

// Midpoint circle (outline)
void IriDraw_Circle(IriImage* p_image, int cx, int cy, int r, IriColor color)
{
    int x = 0;
    int y = r;
    int d = 1 - r;

    while (x <= y)
    {
        IriDraw_Pixel(p_image, cx + x, cy + y, color);
        IriDraw_Pixel(p_image, cx - x, cy + y, color);
        IriDraw_Pixel(p_image, cx + x, cy - y, color);
        IriDraw_Pixel(p_image, cx - x, cy - y, color);
        IriDraw_Pixel(p_image, cx + y, cy + x, color);
        IriDraw_Pixel(p_image, cx - y, cy + x, color);
        IriDraw_Pixel(p_image, cx + y, cy - x, color);
        IriDraw_Pixel(p_image, cx - y, cy - x, color);

        if (d < 0)
        {
            d += 2 * x + 3;
        }
        else
        {
            d += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

void IriDraw_HLine(IriImage* p_image, int x0, int x1, int y, IriColor color)
{
    if (x0 > x1) { int t = x0; x0 = x1; x1 = t; }
    for (int x = x0; x <= x1; x++)
    {
        IriDraw_Pixel(p_image, x, y, color);
    }
}
// Midpoint circle (filled)
void IriDraw_FillCircle(IriImage* p_image, int cx, int cy, int r, IriColor color)
{
    int x = 0;
    int y = r;
    int d = 1 - r;

    while (x <= y)
    {
        // Draw horizontal spans for the 4 symmetric regions
        // Top and bottom spans (x offset horizontal)
        IriDraw_HLine(p_image, cx - x, cx + x, cy + y, color);
        IriDraw_HLine(p_image, cx - x, cx + x, cy - y, color);
        // Left and right spans (y offset horizontal)
        IriDraw_HLine(p_image, cx - y, cx + y, cy + x, color);
        IriDraw_HLine(p_image, cx - y, cx + y, cy - x, color);

        if (d < 0)
        {
            d += 2 * x + 3;
        }
        else
        {
            d += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

// Square outline
void IriDraw_Rectangle(IriImage* p_image, int x, int y, int width, int height, IriColor color)
{
    IriDraw_Line(p_image, x, y, x + width, y, color);
    IriDraw_Line(p_image, x + width, y, x + width, y + height, color);
    IriDraw_Line(p_image, x + width, y + height, x, y + height, color);
    IriDraw_Line(p_image, x, y + height, x, y, color);
}

// Filled square
void IriDraw_FillRectangle(IriImage* p_image, int x, int y, int width, int height, unsigned int color)
{
    int j = 0;
    for (j = 0; j < height; j++)
    {
        IriDraw_HLine(p_image, x, x + width - 1, y + j, color);
    }
}
