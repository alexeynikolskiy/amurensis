#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
        int width = 800;
        int height = 600;

        Display* dpy = XOpenDisplay(NULL);
        if (!dpy) {
                fprintf(stderr, "error: cannot open X display\n");
                return 1;
        }
        Window root = XDefaultRootWindow(dpy);
        int screen = DefaultScreen(dpy);
        XSetWindowAttributes attrs;
        attrs.event_mask = ExposureMask | KeyPressMask | KeyReleaseMask | StructureNotifyMask;
        XImage *img;
        GC gc;

        Visual *visual = DefaultVisual(dpy, screen);
        int depth = DefaultDepth(dpy, screen);

        if (depth != 24) {
                fprintf(stderr, "unsupported depth");
                return 1;
        }
        int bytes_per_pixel = 4;

        Window win = XCreateWindow(
                /*display*/    dpy,
                /*parent*/     root,
                /*x*/ 0, /*y*/ 0,
                width,   height,
                /*border width*/ 0,
                depth,
                /*class*/      InputOutput,
                visual,
                /*valuemask*/  CWEventMask,
                /*attributes*/ &attrs
        );
        XStoreName(dpy, win, "Window");
        XMapWindow(dpy, win);

        char *img_buf = (char*)calloc(1, width * height * bytes_per_pixel);
        if (!img_buf) {
                fprintf(stderr, "error: failed to allocate buffer\n");
                exit(1);
        }

        img = XCreateImage(
                /*display*/    dpy,
                visual, depth,
                /*format*/     ZPixmap,
                /*offset*/     0,
                /*data*/       img_buf,
                width, height,
                /*bitmap_pad*/ 32,
                /*bytes per line*/ width * bytes_per_pixel
        );
        if (!img) {
                fprintf(stderr, "error: could not create image\n");
                exit(1);
        }
        gc = XCreateGC(dpy, win, 0, NULL);

        Atom wmDelete = XInternAtom(dpy, "WM_DELETE_WINDOW", False);
        XSetWMProtocols(dpy, win, &wmDelete, 1);

        for (;;) {
            XEvent ev;
            XNextEvent(dpy, &ev);            /* blocks until an event arrives */

            switch (ev.type) {
            case Expose:
                if (ev.xexpose.count == 0)
                    XPutImage(dpy, win, gc, img, 0, 0, 0, 0, width, height);
                break;

            case KeyPress:
                /* handle key */
                break;

            case ClientMessage:
                if ((Atom)ev.xclient.data.l[0] == wmDelete)
                    goto done;               /* window closed by user */
                break;
            }
        }
    done:
        XDestroyImage(img);
        XFreeGC(dpy, gc);
        XDestroyWindow(dpy, win);
}
