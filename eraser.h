// eraser.h
#ifndef ERASER_H
#define ERASER_H

#include <SDL2/SDL.h>

#define WIDTH_ERASER 880

typedef struct {
    SDL_Rect eraser_rect;
} Eraser;

void makeEraser(SDL_Surface *surface, Eraser *e);


#endif






