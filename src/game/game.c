/*
 * Amurensis solar system demo. Replace the old demo translation unit with this file.
 * OnPaint receives a running millisecond counter. The scene uses parent-local
 * translations. Distances and body radii are compressed for a readable overview.
 */
#include <amurensis.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SCREEN_W 800
#define SCREEN_H 600
#define TAU_RAD 6.28318530717958647692

 /* Visual playback. Set both rates to 1.0 for one common simulated day per second. */
#define PLANET_DAYS_PER_SEC 20.0
#define MOON_DAYS_PER_SEC    1.0
#define DRAW_ORBIT_GUIDES    1

/* All layout lengths below are in units of a 600-pixel short side. */
#define REF_HALF      300.0
#define EDGE_MARGIN    20.0
#define SUN_RADIUS     28.0
#define SYSTEM_GAP      2.5
#define MOON_GAP        2.0

typedef struct _GameState {
    IriFrontend Frontend;             /* Must be first for the callback cast. */
    IriScene Scene;
    IriColor LineColor;
    int MouseX, MouseY, MouseMoved;
    uint32_t LastMs;
    int HaveTime;
} GameState;

typedef struct _Planet {
    IriEntity Entity;                 /* Must be first for the callback cast. */
    IriColor Color;
    double Size, R, Extent;           /* Body radius, local orbit, outer edge with moons. */
    double Angle, Speed;              /* Radians and radians per real second. */
    double WorldX, WorldY;            /* Unrounded screen coordinates. */
    int PixelX, PixelY, PixelRadius;
} Planet;

static GameState g_Game;
static Planet g_Sun, g_Mercurius, g_Venus, g_Earth, g_Mars;
static Planet g_Jupiter, g_Saturn, g_Uranus, g_Neptune, g_Pluto;
static Planet g_Moon, g_Io, g_Europa, g_Ganymede, g_Callisto;
static Planet g_Enceladus, g_Rhea, g_Titan, g_Titania, g_Oberon, g_Triton, g_Charon;

typedef struct _Orbit {
    Planet* Body, * Parent;
    double RadiusKm, Distance, PeriodDays, StartDeg;
    unsigned char Red, Green, Blue;
} Orbit;

/* Order by increasing distance from the parent. Phases are chosen for the demo. */
static const Orbit kPlanets[] = {
    /* Body          Parent  km      AU     days  deg     RGB */
    { &g_Mercurius, &g_Sun,  2440,  0.39,    88,  64, 170, 170, 170 },
    { &g_Venus,     &g_Sun,  6052,  0.72,   225, 175, 230, 200, 140 },
    { &g_Earth,     &g_Sun,  6371,  1.00,   365, 345,  70, 130, 220 },
    { &g_Mars,      &g_Sun,  3390,  1.52,   687, 242, 200,  90,  50 },
    { &g_Jupiter,   &g_Sun, 69911,  5.20,  4333, 322, 210, 170, 120 },
    { &g_Saturn,    &g_Sun, 58232,  9.58, 10759, 146, 220, 200, 150 },
    { &g_Uranus,    &g_Sun, 25362, 19.20, 30687, 255, 150, 210, 220 },
    { &g_Neptune,   &g_Sun, 24622, 30.10, 60190, 202,  80, 110, 200 },
    { &g_Pluto,     &g_Sun,  1188, 39.50, 90560,  38, 180, 160, 140 }
};

static const Orbit kMoons[] = {
    /* Body          Parent       km   orbit km   days  deg     RGB */
    { &g_Moon,      &g_Earth,   1737,   384400, 27.30,  75, 200, 200, 200 },
    { &g_Io,        &g_Jupiter, 1821,   421700,  1.77,  18, 230, 220, 150 },
    { &g_Europa,    &g_Jupiter, 1561,   671034,  3.55, 119, 220, 210, 190 },
    { &g_Ganymede,  &g_Jupiter, 2634,  1070412,  7.15, 215, 180, 170, 160 },
    { &g_Callisto,  &g_Jupiter, 2410,  1882709, 16.69, 298, 140, 130, 120 },
    { &g_Enceladus, &g_Saturn,   252,   238020,  1.37,  34, 240, 240, 245 },
    { &g_Rhea,      &g_Saturn,   764,   527108,  4.52, 150, 200, 200, 200 },
    { &g_Titan,     &g_Saturn,  2575,  1221870, 15.95, 260, 230, 180,  90 },
    { &g_Titania,   &g_Uranus,   789,   435910,  8.71,  51, 190, 190, 195 },
    { &g_Oberon,    &g_Uranus,   761,   583520, 13.46, 215, 170, 170, 175 },
    { &g_Triton,    &g_Neptune, 1353,   354759, -5.88, 292, 200, 200, 210 },
    { &g_Charon,    &g_Pluto,    606,    19591,  6.39, 120, 180, 170, 160 }
};

#define N_PLANETS (sizeof(kPlanets) / sizeof(kPlanets[0]))
#define N_MOONS   (sizeof(kMoons) / sizeof(kMoons[0]))

static int NearestPixel(double value)
{
    return (int)floor(value + 0.5);
}

/* Keep the disk inside its allocated band on smaller canvases. */
static int ScaledRadius(double radius, double scale)
{
    int r = scale < 1.0 ? (int)(radius * scale) : NearestPixel(radius * scale);
    return r > 0 ? r : 1;
}

static int Planet_OnDrawEntity(struct _IriEntity* entity, struct _IriScene* scene, IriTime ticks)
{
    const Planet* p = (const Planet*)entity;
    (void)ticks;
    IriScene_DrawFillCircle(scene, 0, 0, p->PixelRadius, p->Color);
    return 0;
}

static void Planet_Create(Planet* p, IriEntity* parent, double radius, IriColor color)
{
    memset(p, 0, sizeof(*p));
    p->Size = p->Extent = radius;
    p->Color = color;
    p->Entity.OnDrawEntity = Planet_OnDrawEntity;
    IriEntity_AddChild(&p->Entity, &g_Game.Scene, parent);
}

static void CreateOrbiter(const Orbit* o, double size, double daysPerSecond)
{
    Planet* p = o->Body;
    Planet_Create(p, &o->Parent->Entity, ScaledRadius(size, 1.0),
        IriColor_Make(o->Red, o->Green, o->Blue, 255));
    p->Angle = o->StartDeg * TAU_RAD / 360.0;
    p->Speed = TAU_RAD * daysPerSecond / o->PeriodDays;
}

/* Reserve the complete sweep of each planet and its moons, even at conjunction.
   The remaining space follows sqrt(AU). The last band's edge is at 280 of 300. */
static void SolarSystem_Create(void)
{
    size_t i;
    double packed = SUN_RADIUS, cursor = SUN_RADIUS;
    const double lastAU = kPlanets[N_PLANETS - 1].Distance;
    double extra;

    Planet_Create(&g_Sun, NULL, SUN_RADIUS, IriColor_Make(255, 220, 80, 255));
    for (i = 0; i < N_PLANETS; ++i) {
        const Orbit* o = &kPlanets[i];
        CreateOrbiter(o, 3.6 * pow(o->RadiusKm / 6371.0, 0.43), PLANET_DAYS_PER_SEC);
    }
    for (i = 0; i < N_MOONS; ++i) {
        const Orbit* o = &kMoons[i];
        Planet* p = o->Body;
        CreateOrbiter(o, 1.4 * sqrt(o->RadiusKm / 1737.0), MOON_DAYS_PER_SEC);
        /* Use one distance scale for all moons. Leave space between consecutive rings. */
        p->R = o->Parent->Extent + MOON_GAP + sqrt(o->Distance / 500000.0) + p->Size;
        o->Parent->Extent = p->R + p->Size;
    }
    for (i = 0; i < N_PLANETS; ++i)
        packed += SYSTEM_GAP + 2.0 * kPlanets[i].Body->Extent;

    extra = fmax(0.0, REF_HALF - EDGE_MARGIN - packed);
    g_Sun.Extent = packed + extra;  /* Fit the entire tree if more bodies are added. */
    for (i = 0; i < N_PLANETS; ++i) {
        const Orbit* o = &kPlanets[i];
        Planet* p = o->Body;
        cursor += SYSTEM_GAP + p->Extent;
        p->R = cursor + extra * sqrt(o->Distance / lastAU);
        cursor += p->Extent;
    }
}

/* Integer subtraction preserves millisecond resolution and handles a 32-bit wrap.
   Do not catch up an entire pause in a single frame. */
static double FrameSeconds(GameState* s, IriTime ticks)
{
    const uint32_t now = (uint32_t)(uint64_t)ticks;
    const uint32_t ms = now - s->LastMs;
    s->LastMs = now;
    if (!s->HaveTime || ms > 250u) {
        s->HaveTime = 1;
        return 0.0;
    }
    return (ms > 50u ? 50u : ms) * 0.001;
}

/* Round the complete world position once, then express it in the parent's
   integer coordinates. The next update always uses the unrounded position. */
static void UpdateOrbiter(const Orbit* o, double scale, double dt)
{
    Planet* p = o->Body;
    const Planet* parent = o->Parent;
    const double r = p->R * scale;
    p->Angle = fmod(p->Angle + dt * p->Speed, TAU_RAD);
    p->WorldX = parent->WorldX + r * cos(p->Angle);
    p->WorldY = parent->WorldY + r * sin(p->Angle);
    p->PixelX = NearestPixel(p->WorldX);
    p->PixelY = NearestPixel(p->WorldY);
    p->PixelRadius = ScaledRadius(p->Size, scale);
    IriEntity_SetLocation(&p->Entity, (float)(p->PixelX - parent->PixelX),
        (float)(p->PixelY - parent->PixelY));
}

static void SolarSystem_Update(int w, int h, double scale, double dt)
{
    size_t i;
    g_Sun.PixelX = w / 2;
    g_Sun.PixelY = h / 2;
    g_Sun.WorldX = g_Sun.PixelX;
    g_Sun.WorldY = g_Sun.PixelY;
    g_Sun.PixelRadius = ScaledRadius(g_Sun.Size, scale);
    IriEntity_SetLocation(&g_Sun.Entity, (float)g_Sun.PixelX, (float)g_Sun.PixelY);

    /* Finish every parent before its children, before the scene reads any transforms. */
    for (i = 0; i < N_PLANETS; ++i) UpdateOrbiter(&kPlanets[i], scale, dt);
    for (i = 0; i < N_MOONS; ++i)   UpdateOrbiter(&kMoons[i], scale, dt);
}

#if DRAW_ORBIT_GUIDES
/* Only uses the line primitive from the original demo. */
static void DrawOrbitGuides(IriImage* frame, double scale)
{
    const int cx = g_Sun.PixelX, cy = g_Sun.PixelY;
    const IriColor ink = IriColor_Make(23, 35, 48, 255);
    const int steps = 128;
    const double c = cos(TAU_RAD / steps), s = sin(TAU_RAD / steps);
    size_t i;
    for (i = 0; i < N_PLANETS; ++i) {
        double x = kPlanets[i].Body->R * scale, y = 0.0;
        int x0 = cx + NearestPixel(x), y0 = cy, j;
        for (j = 0; j < steps; ++j) {
            double nx = x * c - y * s;
            double ny = x * s + y * c;
            int x1 = cx + NearestPixel(nx), y1 = cy + NearestPixel(ny);
            if (x1 != x0 || y1 != y0) IriDraw_Line(frame, x0, y0, x1, y1, ink);
            x = nx; y = ny; x0 = x1; y0 = y1;
        }
    }
}
#endif

IriResult Game_OnPaint(struct _IriFrontend* front, IriImage* frame, IriTime ticks)
{
    GameState* s = (GameState*)front;
    const int w = (int)frame->Width, h = (int)frame->Height;
    const int side = w < h ? w : h;
    const double usable = (0.5 * side) * (1.0 - EDGE_MARGIN / REF_HALF);
    const double scale = usable / g_Sun.Extent;
    IRI_ASSERT(s != NULL);
    if (side < 4) return IRI_RESULT_OK;

    s->Scene.pFrame = frame;
    s->Scene.pFront = front;
    s->Scene.CurrentLocation.x = 0;
    s->Scene.CurrentLocation.y = 0;
    SolarSystem_Update(w, h, scale, FrameSeconds(s, ticks));
#if DRAW_ORBIT_GUIDES
    DrawOrbitGuides(frame, scale);
#endif
    IriEntity_Draw(&s->Scene.Root, &s->Scene, ticks);
    if (s->MouseMoved)
        IriDraw_Line(frame, g_Sun.PixelX, g_Sun.PixelY, s->MouseX, s->MouseY, s->LineColor);
    return IRI_RESULT_OK;
}

IriResult Game_OnMouseMove(struct _IriFrontend* front, i32 x, i32 y)
{
    GameState* s = (GameState*)front;
    IRI_ASSERT(s != NULL);
    s->MouseX = x;
    s->MouseY = y;
    s->MouseMoved = 1;
    return IRI_RESULT_OK;
}

int main(void)
{
    IRI_PRINTLN("Amurensis v0.1");
    memset(&g_Game, 0, sizeof(g_Game));
    g_Game.Frontend.Settings.ScreenWidth = SCREEN_W;
    g_Game.Frontend.Settings.ScreenHeight = SCREEN_H;
    g_Game.Frontend.Events.OnPaint = Game_OnPaint;
    g_Game.Frontend.Events.OnMouseMove = Game_OnMouseMove;
    g_Game.LineColor = IriColor_Make(0, 255, 255, 255);
    SolarSystem_Create();
    IriFrontend_Setup(&g_Game.Frontend);
    IriFrontend_Run(&g_Game.Frontend);
    return 0;
}
