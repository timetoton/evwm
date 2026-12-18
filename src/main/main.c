#include <X11/X.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <unistd.h>

void 
OpenDispl(Display * Displ, Window * ROOT);
int 
xeehandler(Display * Displ, XErrorEvent * err);
int 
getWa(Display * Displ, Window * ROOT, XWindowAttributes * WindowAttr );

Display * Displ;
Window Root;

int 
main(void)
{
    OpenDispl(Displ, &Root);
    XSetErrorHandler(xeehandler);
    XWindowAttributes Wa; 
    if (!getWa(Displ, &Root, &Wa)) { return 1; };
    XSelectInput(Displ, Root,  SubstructureRedirectMask | SubstructureNotifyMask);
}

void 
OpenDispl(Display * Displ, Window * ROOT)
{
    Displ = XOpenDisplay(NULL);
    if (Displ == NULL)
    {
        fprintf(stderr, "evwm: cannot open display\n");
        _exit(1);
    }

    *ROOT = DefaultRootWindow(Displ);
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
