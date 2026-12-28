#ifndef WINDOW_DRAG_H
#define WINDOW_DRAG_H
/*
 * The size of the window while the player drags an edge of it. The window always has the shape of the picture. With
 * whole multiples (settings.h), its size also goes from one multiple of the picture to the next.
 *
 * The rule is that of the owner's BoF3 PC port (its DIV-0042), and here the window also stays smaller than the screen.
 * A host that is not Windows gives no message for a drag. SDL then keeps the shape, and there are no steps.
 */
#include <SDL3/SDL.h>

/* The edge that the player drags. A corner is two edges. */
enum { DRAG_LEFT = 1, DRAG_RIGHT = 2, DRAG_TOP = 4, DRAG_BOTTOM = 8 };

typedef struct {
    int width, height; /* of the picture at 1x */
    int is_whole;      /* only whole multiples */
} DragPicture;

/* Change PLACE, the place of the inner part of the window that the drag asks for. The edges that the player does not
   drag stay. MOST_WIDTH and MOST_HEIGHT are the largest inner part that goes on the screen. */
void Drag_Rule(const DragPicture *picture, int edges, int mostWidth, int mostHeight, SDL_Rect *place);

/* Use the rule for WINDOW. Call it again after SDL makes the window again. */
void Drag_Use(SDL_Window *window, const DragPicture *picture);

#endif
