#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <stdbool.h>
#include "tinyexpr.h"
#define WIDTH 900
#define HEIGHT 600
#define GRAY 0x303030


#define STEP 0.01
#define THICKNESS 2

double x_start = -10;
double x_end = 10;

double y_start = -5;
double y_end = 5;
double step = 0.01;

double get_x_scale(double start, double end) 
{
  return ((double) WIDTH) / (x_end - x_start);
}


double get_y_scale(double start, double end) 
{
  return ((double) HEIGHT) / (y_end - y_start);
}

void draw_at_grid_coordinate(SDL_Surface *psurface, double x, double y, Uint32 color) {
  int x_disp =  (double)WIDTH / 2 + x *  get_x_scale(x_start, x_end) + (x_end +x_start)/2 * get_x_scale(x_end, x_start);
  int y_disp =  (double) HEIGHT / 2 - y *  get_y_scale(y_start, y_end) + (y_end + y_start) / 2 * get_y_scale(y_end, y_start);

  SDL_Rect shifted_rect = (SDL_Rect) {x_disp, y_disp, THICKNESS, THICKNESS};
  SDL_FillRect(psurface, &shifted_rect, color);
}

void draw_grid(SDL_Surface *psurface) {

  for (double x=x_start; x<x_end; x+=STEP) {
    draw_at_grid_coordinate(psurface, x, 0, GRAY);
    
  }


  SDL_Rect y_axis;
  for (double y=y_start; y<y_end; y+=STEP) {
    draw_at_grid_coordinate(psurface, 0, y, GRAY);
  }

}

void draw_expression(SDL_Surface *psurface, char *expr) 
{
  double x=x_start; 
  te_variable vars[] = {{"x", &x}};

  int err;
  te_expr *pexpr = te_compile(expr, vars, 1, &err);

  if (pexpr) 
  {
    for (x=x_start; x<x_end; x+=STEP)
    {
      double y = te_eval(pexpr);
      SDL_Rect rect = (SDL_Rect) {x, y, 2, 2};
      draw_at_grid_coordinate(psurface, x, y , 0xFFFFFF);
    }

  } else {
    fprintf(stderr, "Error evaluating expression : %s\n", expr);
    exit(-1);
  }

}

int main(int argc, char* argv[]){
  printf("Hello plotter \n");

  if (argc != 7) {
    printf("Usage %s <xstart> <xend> <ystart> <yend> <stepsize> <expression>\n", argv[0]);
    return 0;
  }

  x_start = atof(argv[1]);
  x_end = atof(argv[2]);

  y_start = atof(argv[3]);
  y_end = atoi(argv[4]);

  step = atof(argv[5]);

  char *expr = argv[6];

  SDL_Window* pwindow = SDL_CreateWindow("Math expression plotter", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 900, 600, 0);


  SDL_Surface *psurface = SDL_GetWindowSurface(pwindow);

  draw_grid(psurface);

  draw_expression(psurface, expr);


  SDL_Event event; 
  bool app_running = true;
  SDL_UpdateWindowSurface(pwindow);

  while (app_running) {

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        app_running = false;
      }
    
    }
  
  }

  return 0;
}
