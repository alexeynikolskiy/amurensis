#include <amurensis.h>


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

IriResult Game_OnPaint(struct _IriFrontend* p_front, IriImage* p_frame, IriTime ticks)
{
    memset(img_buf, 0, bytes_per_pixel * height * width);
    drawline(width / 2, height / 2, g_MouseX, g_MouseY, 0xFFFF0000);
}

IriFrontend g_GameFront;

int main(int argc, char *argv[], char *env[])
{
    int i = 0;
    
    IRI_PRINTLN("Amurensis v0.1");
    memset(&g_GameFront, 0, sizeof(g_GameFront));
    
    g_GameFront.Settings.ScreenWidth = 800;
    g_GameFront.Settings.ScreenWidth = 600;
    g_GameFront.Events.OnPaint = Game_OnPaint;

    IriFrontend_Setup(&g_GameFront);

    for (i = 0; i < 10; i++)
    {
        IRI_PRINTLN("Hello %d!", i);
    }

    IRI_ASSERT_EX(i < 0, "%d", i);
 
    return 0;
}
