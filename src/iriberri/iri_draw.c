#include <iriberri.h>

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

    p_image->pPixelsBuf[offset + 0] = (color) & 0xff; /* B */
    p_image->pPixelsBuf[offset + 1] = (color >> 8) & 0xff; /* G */
    p_image->pPixelsBuf[offset + 2] = (color >> 16) & 0xff; /* R */
    p_image->pPixelsBuf[offset + 3] = (color >> 24) & 0xff; /* A */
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

// Square outline
void IriDraw_Square(IriImage* p_image, int x, int y, int size, IriColor color)
{
    IriDraw_Line(p_image, x, y, x + size, y, color);
    IriDraw_Line(p_image, x + size, y, x + size, y + size, color);
    IriDraw_Line(p_image, x + size, y + size, x, y + size, color);
    IriDraw_Line(p_image, x, y + size, x, y, color);
}

// Filled square
void IriDraw_FillSquare(IriImage* p_image, int x, int y, int size, unsigned int color)
{
    int j = 0;
    for (j = 0; j < size; j++)
    {
        IriDraw_Line(p_image, x, y + j, x + size - 1, y + j, color);
    }
}
