#include <iriberri.h>
#include <stdlib.h>

void IriScene_DrawPixel(IriScene* p_scene, int x, int y, IriColor color)
{
    IRI_ASSERT(p_scene != NULL);
    if (p_scene->pFrame == NULL || p_scene->pFront == NULL)
    {
        return;
    }
    IriDraw_Pixel(p_scene->pFrame, p_scene->CurrentLocation.x + x, p_scene->CurrentLocation.y + y, color);
}

void IriScene_DrawLine(IriScene* p_scene, int x0, int y0, int x1, int y1, IriColor color)
{
    IRI_ASSERT(p_scene != NULL);
    if (p_scene->pFrame == NULL || p_scene->pFront == NULL)
    {
        return;
    }
    IriDraw_Line(p_scene->pFrame, 
        p_scene->CurrentLocation.x + x0, p_scene->CurrentLocation.y + y0, 
        p_scene->CurrentLocation.x + x1, p_scene->CurrentLocation.y + y1, color);
}

void IriScene_DrawCircle(IriScene* p_scene, int cx, int cy, int r, IriColor color)
{
    IRI_ASSERT(p_scene != NULL);
    if (p_scene->pFrame == NULL || p_scene->pFront == NULL)
    {
        return;
    }
    IriDraw_Circle(p_scene->pFrame, p_scene->CurrentLocation.x + cx, p_scene->CurrentLocation.y + cy, r, color);
}

void IriScene_DrawRect(IriScene* p_scene, int x, int y, int width, int height, IriColor color)
{
    IRI_ASSERT(p_scene != NULL);
    if (p_scene->pFrame == NULL || p_scene->pFront == NULL)
    {
        return;
    }
    IriDraw_Square(p_scene->pFrame, p_scene->CurrentLocation.x + x, p_scene->CurrentLocation.y + y, 
        width, height, color);
}

void IriScene_DrawFillRect(IriScene* p_scene, int x, int y, int width, int height, unsigned int color)
{
    IRI_ASSERT(p_scene != NULL);
    if (p_scene->pFrame == NULL || p_scene->pFront == NULL)
    {
        return;
    }
    IriDraw_FillSquare(p_scene->pFrame, p_scene->CurrentLocation.x + x, p_scene->CurrentLocation.y + y, 
        width, height, color);
}
