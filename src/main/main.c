#include <X11/X.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <unistd.h>

void 
OpenDispl(Display ** Displ, Window * ROOT);
int 
xeehandler(Display * Displ, XErrorEvent * err);
int 
getWa(Display * Displ, Window * ROOT, XWindowAttributes * WindowAttr );
void 
MainLoop(Display * Displ);
void 
AddWindowMap(Display * Displ, XEvent * Event);

Display * Displ;
Window Root;

int 
main(void)
{
    OpenDispl(&Displ, &Root);
    XSetErrorHandler(xeehandler);
    XWindowAttributes Wa; 
    if (!getWa(Displ, &Root, &Wa)) { return 1; };
    XSelectInput(Displ, Root,  SubstructureRedirectMask | SubstructureNotifyMask);
    MainLoop(Displ);
    return 0;
}

void 
OpenDispl(Display ** Displ, Window * ROOT)
{
    *Displ = XOpenDisplay(NULL);
    if (*Displ == NULL)
    {
        fprintf(stderr, "evwm: cannot open display\n");
        _exit(1);
    }

    *ROOT = DefaultRootWindow(*Displ);
}

int 
xeehandler(Display * Displ, XErrorEvent * err)
{
    char errorbuf[64];
    XGetErrorText(
          Displ,
          err->error_code,
          errorbuf,
          sizeof(errorbuf)
    );

    fprintf(stderr, "evwm: %s\n", errorbuf);
    return 0;
}


int 
getWa(Display * Displ, Window * ROOT, XWindowAttributes * WindowAttr )
{
     return XGetWindowAttributes(Displ, *ROOT, WindowAttr);
}

void 
MainLoop(Display * Displ)
{
    XEvent Event;
    for (;;)
    {
        XNextEvent(Displ, &Event);

        switch (Event.type)
        {
            case MapRequest:
                AddWindowMap(Displ, &Event);
        }
    }
}

void 
AddWindowMap(Display * Displ, XEvent * Event)
{
    XMapRequestEvent *ID = &Event->xmaprequest;
    XMapWindow(Displ, ID->window);
}
