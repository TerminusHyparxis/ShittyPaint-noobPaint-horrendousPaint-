#include "eraser.h"

void makeEraser(SDL_Surface *surface, Eraser *e){
  int thickness = 3; // The width of your blue border

  // The background rect starts 'thickness' pixels to the left and top
  // Its size is increased by 2 * thickness (one for each side)
  SDL_Rect border_rect = {
    e->eraser_rect.x - thickness,
    e->eraser_rect.y - thickness,
    e->eraser_rect.w + (thickness * 2),
    e->eraser_rect.h + (thickness * 2)
  };

  Uint32 borderColor = SDL_MapRGB(surface->format, 0, 0, 255);
  SDL_FillRect(surface, &border_rect, borderColor);

  Uint32 eraserColor = SDL_MapRGB(surface->format, 255, 0, 0);
  SDL_FillRect(surface, &e->eraser_rect, eraserColor);
}

