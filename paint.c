#include "eraser.h"
#include<stdio.h>
#include<SDL2/SDL.h>
#include<stdbool.h>
#include<math.h>


#define WIDTH 900
#define HEIGHT 600
#define TARGET_FPS 60
#define START_RADIUS 10
#define COLOR_RECT_SIZE 30
#define ARR_SIZE 5
#define START_COLOR 0xff0000

Eraser e;

bool isInsideEraser(SDL_Rect rect, int x, int y){
  return (x>=rect.x && x<=rect.x+rect.w &&
	  y>=rect.y && y<=rect.y+rect.h);
}


void draw_palatte(SDL_Surface *surface, Uint32 *colors, int size){
  Uint32 borderColor= SDL_MapRGB(surface->format, 113,112,110);

  //drawing a fullrect in border color
  SDL_Rect color_rect;
  //covering a border color with some padding and margin 
  SDL_Rect mainColor_rect;
  
  for(int i=0; i<size; i++){
    color_rect= (struct SDL_Rect) {i*COLOR_RECT_SIZE,0,COLOR_RECT_SIZE,COLOR_RECT_SIZE};
    SDL_FillRect(surface, &color_rect, borderColor);
    mainColor_rect= (struct SDL_Rect) {i*COLOR_RECT_SIZE+7,7,COLOR_RECT_SIZE-10,COLOR_RECT_SIZE-10};
    SDL_FillRect(surface,&mainColor_rect,colors[i]);
  }

}

void draw_circle(SDL_Surface *surface, int x_center, int y_center, int radius, Uint32 color){
  SDL_Rect pixel = {0,0,1,1};
  for(int x = x_center-radius; x<x_center+radius; x++){
    for(int y = y_center-radius; y<y_center+radius; y++){
      int distance_from_center = sqrt(pow(x-x_center,2)+pow(y-y_center,2));
      if(distance_from_center < radius){
	pixel.x=x;
	pixel.y=y;
	SDL_FillRect(surface, &pixel, color);
      }		       
    }
  }
}


int main(){
  bool done = false;
  bool eraser_held= false;

  SDL_Window *window;
  window = SDL_CreateWindow(
			    "paint",
			    SDL_WINDOWPOS_CENTERED, 
			    SDL_WINDOWPOS_CENTERED,
			    WIDTH,
			    HEIGHT,
			    0
			    );

  if (!window) {
    SDL_Log("Window failed: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  int eraser_w = 16;
  int eraser_h = 16;
  int thickness = 5;




  SDL_Surface *surface = SDL_GetWindowSurface(window);
  e.eraser_rect = (struct SDL_Rect){WIDTH - eraser_w - thickness, thickness, eraser_w, eraser_h};
  
  int delay_millis = (1.0f/TARGET_FPS)*1000;
  Uint32 color_palatte[] = {
    SDL_MapRGB(surface->format, 255, 255, 255),  // white
    SDL_MapRGB(surface->format, 0,   255, 0  ),  // green
    SDL_MapRGB(surface->format, 255, 0,   0  ),  // red
    SDL_MapRGB(surface->format, 0,   0,   255),  // blue
    SDL_MapRGB(surface->format, 0,   0,   0  ),  // black
  };
  bool draw = false;
  int x ,y;
  int offset_x, offset_y;
  int brush_size = START_RADIUS;
  Uint32 color = START_COLOR;
		
  draw_palatte(surface,color_palatte, ARR_SIZE);
  makeEraser(surface,&e);
  SDL_UpdateWindowSurface(window);
  while (!done) {

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      switch(event.type){
	
      case SDL_QUIT:
	done = true;
	break;
	
      case SDL_MOUSEMOTION:
	x = event.motion.x;
	y = event.motion.y;

        if (eraser_held) {
	  e.eraser_rect.x = x - offset_x;
	  e.eraser_rect.y = y - offset_y;
	}
	

        break;
	

	
	if(y<=COLOR_RECT_SIZE && x<=COLOR_RECT_SIZE*ARR_SIZE){
	  draw=false;
	}
	break;
	
      case SDL_MOUSEBUTTONDOWN:
	x = event.button.x;
	y = event.button.y;

	if(event.button.button == SDL_BUTTON_LEFT) {
	  if(isInsideEraser(e.eraser_rect,x,y)){
	  eraser_held = true;
	  offset_x = x - e.eraser_rect.x;
	  offset_y = y - e.eraser_rect.y;

	  draw = false;
	  
	  }
	}

      else{
	if(y<=COLOR_RECT_SIZE){
	  color= color_palatte[x/COLOR_RECT_SIZE];
	  draw=false;
	}
      
	else{
	  draw = true;
	}
      }

	break;

      case SDL_MOUSEBUTTONUP:

	draw = false;
	break;

      case SDL_MOUSEWHEEL:
	brush_size+= event.wheel.preciseY;
	if(brush_size<1)
	  brush_size = 2;
	break;
      }
    }
    
    if(draw){
      draw_circle(surface, x, y, brush_size,color);
      SDL_UpdateWindowSurface(window);
      SDL_Delay(delay_millis);
    }
if (eraser_held) {
    makeEraser(surface, &e);
}
SDL_UpdateWindowSurface(window);
    
  }
  return 0;
}



