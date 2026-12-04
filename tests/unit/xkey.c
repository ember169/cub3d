/*
** Outil de test (non commite) : envoie un appui + relachement de ESC
** a la fenetre X dont l'id est passe en argument (fourni par wmctrl -l).
** Build : cc tests/unit/xkey.c -lX11 -o tests/unit/xkey
*/
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <stdlib.h>

static void	send_key(Display *d, Window w, int type)
{
	XKeyEvent	e = {0};

	e.type = type;
	e.display = d;
	e.window = w;
	e.root = DefaultRootWindow(d);
	e.same_screen = True;
	e.keycode = XKeysymToKeycode(d, XK_Escape);
	XSendEvent(d, w, True, type == KeyPress ? KeyPressMask : KeyReleaseMask,
		(XEvent *)&e);
}

int	main(int ac, char **av)
{
	Display	*d;
	Window	w;

	if (ac != 2)
		return (2);
	d = XOpenDisplay(NULL);
	if (!d)
		return (1);
	w = strtoul(av[1], NULL, 0);
	send_key(d, w, KeyPress);
	send_key(d, w, KeyRelease);
	XFlush(d);
	XCloseDisplay(d);
	return (0);
}
