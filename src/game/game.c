#include <amurensis.h>

// 1. Iriberri Tree of entity
// 2. Add libpng, lib freetype
// 3. Render pipline

typedef struct _GameState
{
    IriFrontend Frontend;
    IriScene Scene;

    IriColor LineColor;
    int MouseX;
    int MouseY;
}GameState;


IriResult Game_OnPaint(struct _IriFrontend* p_front, IriImage* p_frame, IriTime ticks)
{
    GameState* p_state = (GameState*)p_front;
    IRI_ASSERT(p_state != NULL);

    
    p_state->Scene.pFrame = p_frame;
    p_state->Scene.pFront = p_front;
    p_state->Scene.CurrentLocation.x = 0;
    p_state->Scene.CurrentLocation.y = 0;
    IriEntity_Draw(&p_state->Scene.Root, &p_state->Scene, ticks);

    IriDraw_Line(p_frame, p_frame->Width / 2, p_frame->Height / 2, p_state->MouseX, p_state->MouseY, p_state->LineColor);
    return IRI_RESULT_OK;
}

IriResult Game_OnMouseMove(struct _IriFrontend* p_front, i32 x, i32 y)
{
    GameState* p_state = (GameState*)p_front;
    IRI_ASSERT(p_state != NULL);
    p_state->MouseX = x;
    p_state->MouseY = y;
    return IRI_RESULT_OK;
}

GameState g_Game;

typedef struct _Planet
{
    IriEntity Entity;
    float Size;
    float R;
    IriColor color;
    float Speed;
}Planet;

int Planet_OnDrawEntity(struct _IriEntity* p_entity, struct _IriScene* p_scene, IriTime ticks)
{
    Planet* p_this = (Planet*)p_entity;

    float new_x = p_this->Entity.Location.x;
    float new_y = p_this->Entity.Location.y;
    if (p_this->Speed != 0)
    {
        float angle = (float)ticks / 1000.0f * p_this->Speed;
        new_x = (float)(cos(angle) * p_this->R);
        new_y = (float)(sin(angle) * p_this->R);
    }
    if (p_this->Size == 0)
    {
        p_this->Size = 1;
    }

    IriEntity_SetLocation(p_entity, new_x, new_y);

    IriScene_DrawFillCircle(p_scene, 0, 0, IRI_FLOAT2INT(p_this->Size), p_this->color);
    return 0;
}

IriResult Planet_Create(Planet *p_this, float size, float r, IriColor color, float speed, IriEntity* p_parent)
{
    IRI_ASSERT(p_this != NULL);

    memset(p_this, 0, sizeof(*p_this));

    p_this->R = r;
    p_this->color = color;
    p_this->Size = size;
    p_this->Speed = speed;

    p_this->Entity.OnDrawEntity = Planet_OnDrawEntity;

    IriEntity_AddChild(&p_this->Entity, &g_Game.Scene, p_parent);
    return IRI_RESULT_OK;
}

// --- Globals ---
Planet g_Sun;
Planet g_Mercurius, g_Venus, g_Earth, g_Mars;
Planet g_Jupiter, g_Saturn, g_Uranus, g_Neptune, g_Pluto;

// Moons
Planet g_Moon;                       // Earth
Planet g_Io, g_Europa, g_Ganymede, g_Callisto;          // Jupiter
Planet g_Titan, g_Rhea, g_Enceladus;                    // Saturn
Planet g_Titania, g_Oberon;                             // Uranus
Planet g_Triton;                                        // Neptune
Planet g_Charon;                                        // Pluto

#define SCREEN_W 800
#define SCREEN_H 600          // change to 6900 if it's really a tall strip

#define ORBIT_MARGIN 20
#define ORBIT_BASE  (((SCREEN_W < SCREEN_H ? SCREEN_W : SCREEN_H) / 2.0f - ORBIT_MARGIN) / sqrtf(30.1f))

#define SUN_PX      28
#define PLANET_BASE 4

// Moon orbit base (pixels per sqrt of (moon_orbit_km / planet_radius_km))
// Moons sit close to their planet, so we compress much more aggressively.
#define MOON_ORBIT_BASE 18.0f
#define MOON_PX_BASE    1.0f

static float   orbit_px(float au) { return (float)(ORBIT_BASE * sqrtf(au)); }
static float   planet_px(float km) { float s = (float)(PLANET_BASE * powf(km / 6371.0f, 0.4f)); return s < 1 ? 1 : s; }
static float orbit_speed(float d) { return 600.0f / d; }

// Moon helpers: orbit radius relative to parent, in pixels.
// Real moon distances span 384,400 km (Moon) to 1,221,870 km (Callisto),
// and parent radii span 1,737 km (Pluto) to 69,911 km (Jupiter).
// We normalize by parent radius, then compress with sqrt, then scale.
static float moon_orbit_px(float moon_dist_km, float parent_radius_km)
{
    float ratio = moon_dist_km / parent_radius_km;   // e.g. Moon: 60.3, Io: 5.9
    float px = (float)(MOON_ORBIT_BASE * sqrtf(ratio));
    return px < 2 ? 2 : px;
}
static float moon_px(float km)
{
    float s = (float)(MOON_PX_BASE * powf(km / 1737.0f, 0.4f));  // relative to our Moon
    return s < 1 ? 1 : s;
}
static float moon_speed(float period_days) { return 6.0f / period_days; }

void SolarSystem_Create(float cx, float cy)
{
    // ================= SUN =================
    Planet_Create(&g_Sun, SUN_PX, 0, IriColor_Make(255, 220, 80, 255), 0.0f, NULL);
    IriEntity_SetLocation(&g_Sun.Entity, cx, cy);

    // ================= PLANETS (parent = Sun) =================
    // Note: orbit radius is the "size" of the orbit here; x/y relative to Sun.
    // Planet_Create signature: (planet, r, size, color, speed, parent)
    //   r    = body pixel radius
    //   size = orbit radius in pixels (relative to parent)
    Planet_Create(&g_Mercurius, planet_px(2440), orbit_px(0.39f), IriColor_Make(170, 170, 170, 255), orbit_speed(88.0f), &g_Sun.Entity);
    Planet_Create(&g_Venus, planet_px(6052), orbit_px(0.72f), IriColor_Make(230, 200, 140, 255), orbit_speed(225.0f), &g_Sun.Entity);
    Planet_Create(&g_Earth, planet_px(6371), orbit_px(1.00f), IriColor_Make(70, 130, 220, 255), orbit_speed(365.0f), &g_Sun.Entity);
    Planet_Create(&g_Mars, planet_px(3390), orbit_px(1.52f), IriColor_Make(200, 90, 50, 255), orbit_speed(687.0f), &g_Sun.Entity);
    Planet_Create(&g_Jupiter, planet_px(69911), orbit_px(5.20f), IriColor_Make(210, 170, 120, 255), orbit_speed(4333.0f), &g_Sun.Entity);
    Planet_Create(&g_Saturn, planet_px(58232), orbit_px(9.58f), IriColor_Make(220, 200, 150, 255), orbit_speed(10759.0f), &g_Sun.Entity);
    Planet_Create(&g_Uranus, planet_px(25362), orbit_px(19.2f), IriColor_Make(150, 210, 220, 255), orbit_speed(30687.0f), &g_Sun.Entity);
    Planet_Create(&g_Neptune, planet_px(24622), orbit_px(30.1f), IriColor_Make(80, 110, 200, 255), orbit_speed(60190.0f), &g_Sun.Entity);
    // Pluto 39.5 AU — orbit_px uses sqrt(39.5) so it stays on screen if ORBIT_BASE allows.
    Planet_Create(&g_Pluto, planet_px(1188), orbit_px(39.5f), IriColor_Make(180, 160, 140, 255), orbit_speed(90560.0f), &g_Sun.Entity);
#if 1

    // ================= MOONS =================
    // Each moon's orbit radius is computed from (moon distance / parent radius)
    // compressed with sqrt. x/y are relative to the parent planet.

    // --- Earth's Moon ---
    // dist 384,400 km, Earth radius 6,371 km -> ratio 60.3 -> sqrt ~7.8
    Planet_Create(&g_Moon, moon_px(1737),
        moon_orbit_px(384400.0f, 6371.0f),
        IriColor_Make(200, 200, 200, 255), moon_speed(27.3f), &g_Earth.Entity);

    // --- Jupiter's Galilean moons ---
    // Io:       421,700 km / 69,911 -> ratio 6.0
    // Europa:   671,034 km / 69,911 -> ratio 9.6
    // Ganymede: 1,070,412 km / 69,911 -> ratio 15.3
    // Callisto: 1,882,709 km / 69,911 -> ratio 26.9
    Planet_Create(&g_Io, moon_px(1821), moon_orbit_px(421700.0f, 69911.0f), IriColor_Make(230, 220, 150, 255), moon_speed(1.77f), &g_Jupiter.Entity);
    Planet_Create(&g_Europa, moon_px(1561), moon_orbit_px(671034.0f, 69911.0f), IriColor_Make(220, 210, 190, 255), moon_speed(3.55f), &g_Jupiter.Entity);
    Planet_Create(&g_Ganymede, moon_px(2634), moon_orbit_px(1070412.0f, 69911.0f), IriColor_Make(180, 170, 160, 255), moon_speed(7.15f), &g_Jupiter.Entity);
    Planet_Create(&g_Callisto, moon_px(2410), moon_orbit_px(1882709.0f, 69911.0f), IriColor_Make(140, 130, 120, 255), moon_speed(16.69f), &g_Jupiter.Entity);

    // --- Saturn's main moons ---
    // Enceladus: 238,020 km / 58,232 -> ratio 4.1
    // Rhea:      527,108 km / 58,232 -> ratio 9.1
    // Titan:     1,221,870 km / 58,232 -> ratio 21.0
    Planet_Create(&g_Enceladus, moon_px(252), moon_orbit_px(238020.0f, 58232.0f), IriColor_Make(240, 240, 245, 255), moon_speed(1.37f), &g_Saturn.Entity);
    Planet_Create(&g_Rhea, moon_px(764), moon_orbit_px(527108.0f, 58232.0f), IriColor_Make(200, 200, 200, 255), moon_speed(4.52f), &g_Saturn.Entity);
    Planet_Create(&g_Titan, moon_px(2575), moon_orbit_px(1221870.0f, 58232.0f), IriColor_Make(230, 180, 90, 255), moon_speed(15.95f), &g_Saturn.Entity);

    // --- Uranus's main moons ---
    // Titania: 435,910 km / 25,362 -> ratio 17.2
    // Oberon:  583,520 km / 25,362 -> ratio 23.0
    Planet_Create(&g_Titania, moon_px(789), moon_orbit_px(435910.0f, 25362.0f), IriColor_Make(190, 190, 195, 255), moon_speed(8.71f), &g_Uranus.Entity);
    Planet_Create(&g_Oberon, moon_px(761), moon_orbit_px(583520.0f, 25362.0f), IriColor_Make(170, 170, 175, 255), moon_speed(13.46f), &g_Uranus.Entity);

    // --- Neptune's Triton ---
    // Triton: 354,759 km / 24,622 -> ratio 14.4 (retrograde in reality; speed sign left positive here)
    Planet_Create(&g_Triton, moon_px(1353), moon_orbit_px(354759.0f, 24622.0f), IriColor_Make(200, 200, 210, 255), moon_speed(5.88f), &g_Neptune.Entity);

    // --- Pluto's Charon ---
    // Charon: 19,591 km / 1,188 -> ratio 16.5
    Planet_Create(&g_Charon, moon_px(606), moon_orbit_px(19591.0f, 1188.0f), IriColor_Make(180, 170, 160, 255), moon_speed(6.39f), &g_Pluto.Entity);
#endif
}

int main(int argc, char *argv[], char *env[])
{
    int i = 0;

    IRI_PRINTLN("Amurensis v0.1");
    memset(&g_Game, 0, sizeof(g_Game));
    
    g_Game.Frontend.Settings.ScreenWidth = SCREEN_W;
    g_Game.Frontend.Settings.ScreenHeight = SCREEN_H;
    g_Game.Frontend.Events.OnPaint = Game_OnPaint;
    g_Game.Frontend.Events.OnMouseMove = Game_OnMouseMove;
    g_Game.LineColor = 0xFF00FFFF;
    
    SolarSystem_Create(SCREEN_W / 2, SCREEN_H / 2);
    
    g_Game.Scene.Root;

    IriFrontend_Setup(&g_Game.Frontend);

    IriFrontend_Run(&g_Game.Frontend);

    return 0;
}
