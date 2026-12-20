#include <iriberri.h>

#ifndef _WIN32
#include <X11/Xlib.h>
#include <X11/XKBlib.h>
#include <X11/Xutil.h>
#include <time.h>
#include <unistd.h>
#include <stdint.h>

typedef struct _IriLinuxState
{
    IriFrontend* pFrontend;
    
    Display* pDisplay;
    Window Window;
    XImage *pScreenBuf;
    GC GContext;

    u16 ScreenWidth;
    u16 ScreenHeight;
    
    IriImage BackBuffer;
    
    int MouseX;
    int MouseY;
    int MouseWheel;
} IriLinuxState;

uint64_t GetTickCount64_Linux(void) 
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000ULL + ts.tv_nsec / 1000000ULL;
}

int IriLinux_Repaint(IriLinuxState *p_state)
{
    IriTime ticks = 0;

    IRI_ASSERT(p_state);
    IRI_ASSERT(p_state->pFrontend);

    IriImage_Clear(&p_state->BackBuffer);
    
    if (p_state->pFrontend->Events.OnPaint)
    {
        ticks = GetTickCount64_Linux();
        p_state->pFrontend->Events.OnPaint(p_state->pFrontend, &p_state->BackBuffer, ticks);
    }

    XPutImage(p_state->pDisplay, p_state->Window, p_state->GContext,  p_state->pScreenBuf, 0, 0, 0, 0, p_state->ScreenWidth, p_state->ScreenHeight);
    XFlush(p_state->pDisplay);   /* push to server now, don't batch */

    return 0;
}

IriResult IriFrontend_Setup(IriFrontend* p_frontend)
{
    IRI_ASSERT(p_frontend != NULL);
    if (p_frontend->pSystemHandle != NULL)
    {
        return IRI_RESULT_BADSTATE;
    }

    IriLinuxState* p_state = IRI_ALLOCATE(sizeof(IriLinuxState));
    IRI_ASSERT(p_state);
    memset(p_state, 0, sizeof(*p_state));

    p_state->ScreenWidth = p_frontend->Settings.ScreenWidth;
    p_state->ScreenHeight = p_frontend->Settings.ScreenHeight;
    IriImage_Create(&p_state->BackBuffer, p_state->ScreenWidth, p_state->ScreenHeight);

    p_state->pDisplay = XOpenDisplay(NULL);
    if (!p_state->pDisplay)
    {
        IRI_ERR("Failed to create X Display!");
        return IRI_RESULT_FAIL;
    }

    Window root = XDefaultRootWindow(p_state->pDisplay);
    int screen = DefaultScreen(p_state->pDisplay);
    XSetWindowAttributes attrs;
    attrs.event_mask = ExposureMask | StructureNotifyMask | KeyPressMask | KeyReleaseMask |
                       PointerMotionMask | ButtonPressMask | ButtonReleaseMask;
    /* Avoid synthetic KeyRelease events during auto-repeat where supported. */
    XkbSetDetectableAutoRepeat(p_state->pDisplay, True, NULL);
    
    int depth = DefaultDepth(p_state->pDisplay, screen);
    if (depth != 24) 
    {
        IRI_ERR("Unsupported pixel depth!");
        return IRI_RESULT_UNSUPPORTED;
    }

    Visual *visual = DefaultVisual(p_state->pDisplay, screen);
    p_state->Window = XCreateWindow(
        p_state->pDisplay,
        /*parent*/     root,
        /*x*/ 0, /*y*/ 0,
        p_state->ScreenWidth,   p_state->ScreenHeight,
        /*border width*/ 0,
        depth,
        /*class*/      InputOutput,
        visual,
        /*valuemask*/  CWEventMask,
        &attrs
    );
    XStoreName(p_state->pDisplay, p_state->Window, "Window");
    XMapWindow(p_state->pDisplay, p_state->Window);

    p_state->pScreenBuf = XCreateImage(
            p_state->pDisplay,
            visual, depth,
            /*format*/     ZPixmap,
            /*offset*/     0,
            /*data*/       (char *)p_state->BackBuffer.pPixelsBuf,
            p_state->BackBuffer.Width, p_state->BackBuffer.Height,
            /*bitmap_pad*/ sizeof(IriColor) * 8,
            /*bytes per line*/ p_state->BackBuffer.Width * sizeof(IriColor)
    );
    if (!p_state->pScreenBuf) 
    {
        IRI_ERR("Failed to create back buffer!");
        return IRI_RESULT_FAIL;
    }
    p_state->GContext = XCreateGC(p_state->pDisplay, p_state->Window , 0, NULL);
    
    p_state->pFrontend = p_frontend;
    p_frontend->pSystemHandle = p_state;

    return IRI_RESULT_OK;
}

static void IriLinux_HandleButton(IriLinuxState* p_state, const XButtonEvent* event)
{
    IriFrontend* p_frontend = p_state->pFrontend;
    u32 button;

    switch (event->button)
    {
    case Button1: button = IRI_MOUSE_BTN_L; break;
    case Button2: button = IRI_MOUSE_BTN_M; break;
    case Button3: button = IRI_MOUSE_BTN_R; break;
    case Button4:
    case Button5:
        /* X11 sends a press and a release for each wheel step. */
        if (event->type == ButtonPress)
        {
            p_state->MouseWheel = event->button == Button4 ? 1 : -1;
            if (p_frontend->Events.OnMouseWheel)
            {
                p_frontend->Events.OnMouseWheel(p_frontend, p_state->MouseWheel);
            }
        }
        return;
    case 8:
    case 9:
        button = IRI_MOUSE_BTN_X;
        break;
    default:
        return;
    }

    if (event->type == ButtonPress && p_frontend->Events.OnMouseButtonDown)
    {
        p_frontend->Events.OnMouseButtonDown(p_frontend, button);
    }
    else if (event->type == ButtonRelease && p_frontend->Events.OnMouseButtonUp)
    {
        p_frontend->Events.OnMouseButtonUp(p_frontend, button);
    }
}

IriResult IriFrontend_Run(IriFrontend* p_frontend)
{
    IRI_ASSERT(p_frontend != NULL);
    IRI_ASSERT(p_frontend->pSystemHandle != NULL);

    IriLinuxState* p_state = (IriLinuxState*)p_frontend->pSystemHandle;

    p_frontend->Running = 1;

    Atom wmDelete = XInternAtom(p_state->pDisplay, "WM_DELETE_WINDOW", False);
    XSetWMProtocols(p_state->pDisplay, p_state->Window, &wmDelete, 1);

    while (p_frontend->Running) 
    {
        XEvent ev;
        while (XPending(p_state->pDisplay)) 
        {
            XNextEvent(p_state->pDisplay, &ev);   /* blocks until an event arrives */

            switch (ev.type) 
            {
            case KeyPress:
                if (p_frontend->Events.OnKeyDown)
                {
                    p_frontend->Events.OnKeyDown(p_frontend, (u32)XLookupKeysym(&ev.xkey, 0));
                }
                break;

            case KeyRelease:
                if (p_frontend->Events.OnKeyUp)
                {
                    p_frontend->Events.OnKeyUp(p_frontend, (u32)XLookupKeysym(&ev.xkey, 0));
                }
                break;

            case ButtonPress:
            case ButtonRelease:
                IriLinux_HandleButton(p_state, &ev.xbutton);
                break;

            case ClientMessage:
                if ((Atom)ev.xclient.data.l[0] == wmDelete)
                    goto done;               /* window closed by user */
                break;

            case MotionNotify:
                p_state->MouseX = ev.xmotion.x;
                p_state->MouseY = ev.xmotion.y;
                if (p_state->pFrontend->Events.OnMouseMove)
                {
                    p_state->pFrontend->Events.OnMouseMove(p_state->pFrontend, p_state->MouseX, p_state->MouseY);
                }
                break;
            }
        }
        IriLinux_Repaint(p_state);
    }
done:
    return 0;
}

IriResult IriFrontend_Stop(IriFrontend* p_frontend)
{
    IRI_ASSERT(p_frontend != NULL);
    IRI_ASSERT(p_frontend->pSystemHandle != NULL);

    IriLinuxState* p_state = (IriLinuxState*)p_frontend->pSystemHandle;
    p_frontend->Running = 0;
    return IRI_RESULT_OK;
}

IriResult IriFrontend_Destroy(IriFrontend* p_frontend)
{
    IRI_ASSERT(p_frontend != NULL);
    IRI_ASSERT(p_frontend->pSystemHandle != NULL);

    IriFrontend_Stop(p_frontend);

    IriLinuxState* p_state = (IriLinuxState*)p_frontend->pSystemHandle;

    IRI_ASSERT(p_state != NULL);
    IRI_ASSERT(p_state->pScreenBuf != NULL);
    p_state->pScreenBuf->data = NULL;

    XDestroyImage(p_state->pScreenBuf);
    XFreeGC(p_state->pDisplay, p_state->GContext);
    XDestroyWindow(p_state->pDisplay, p_state->Window);

    return IRI_RESULT_OK;
}

#endif
