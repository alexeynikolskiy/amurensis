#include <amurensis.h>

typedef struct _GameState
{
    IriFrontend Frontend;

    IriColor LineColor;
    int MouseX;
    int MouseY;
}GameState;


IriResult Game_OnPaint(struct _IriFrontend* p_front, IriImage* p_frame, IriTime ticks)
{
    GameState* p_state = (GameState*)p_front;
    IRI_ASSERT(p_state != NULL);

    IriDraw_Line(p_frame, p_frame->Width / 2, p_frame->Height / 2, p_state->MouseX, p_state->MouseY, p_state->LineColor);

}

IriResult Game_OnMouseMove(struct _IriFrontend* p_front, i32 x, i32 y)
{
    GameState* p_state = (GameState*)p_front;
    IRI_ASSERT(p_state != NULL);
    p_state->MouseX = x;
    p_state->MouseY = y;
}

GameState g_Game;

int main(int argc, char *argv[], char *env[])
{
    int i = 0;
    
    IRI_PRINTLN("Amurensis v0.1");
    memset(&g_Game, 0, sizeof(g_Game));
    
    g_Game.Frontend.Settings.ScreenWidth = 800;
    g_Game.Frontend.Settings.ScreenHeight = 600;
    g_Game.Frontend.Events.OnPaint = Game_OnPaint;
    g_Game.Frontend.Events.OnMouseMove = Game_OnMouseMove;
    g_Game.LineColor = 0xFF00FFFF;
    IriFrontend_Setup(&g_Game.Frontend);

    IriFrontend_Run(&g_Game.Frontend);

    return 0;
}
