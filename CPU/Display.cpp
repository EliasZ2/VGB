#include <string.h>
#include <math.h>
#include <stdlib.h>
#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif
#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"
#include "Display.h"

int* gFrameBuffer;
SDL_Window* gSDLWindow;
SDL_Renderer* gSDLRenderer;
SDL_Texture* gSDLTexture;
static int gDone;
const int background_width = 256;
const int background_height = 256;
const int window_width = 256;
const int window_height = 256;
const int viewport_width = 160;
const int viewport_height = 144;

void shutdown(){
  delete[] gFrameBuffer;
  gFrameBuffer = nullptr;
  SDL_DestroyTexture(gSDLTexture);
  SDL_DestroyRenderer(gSDLRenderer);
  SDL_DestroyWindow(gSDLWindow);
  SDL_Quit();
}

bool update()
{
  SDL_Event e;
  while (SDL_PollEvent(&e))
  {
    if (e.type == SDL_EVENT_QUIT || e.type == SDL_EVENT_KEY_UP && e.key.key == SDLK_ESCAPE)
    {
      return false;
    }
  }
  return true;
}

void present_frame(){
    SDL_UpdateTexture(
    gSDLTexture,
    nullptr,
    gFrameBuffer,
    viewport_width * sizeof(uint32_t)
  );

  SDL_RenderClear(gSDLRenderer);
  SDL_RenderTexture(gSDLRenderer, gSDLTexture, nullptr, nullptr);
  SDL_RenderPresent(gSDLRenderer);

}

void putpixel(int x, int y, int color)
{
  if (x < 0 ||
      y < 0 ||
      x >= viewport_width ||
      y >= viewport_height)
  {
      return;
  }
  gFrameBuffer[y * viewport_width + x] = color;
}

int start()
{
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
  {
    return -1;
  }

  gFrameBuffer = new int[viewport_width * viewport_height]{};
  gSDLWindow = SDL_CreateWindow("SDL3 window", viewport_width * 5, viewport_height * 5, 0);
  gSDLRenderer = SDL_CreateRenderer(gSDLWindow, NULL);
  SDL_SetRenderDrawColor(gSDLRenderer, 100, 149, 237, 255);

  gSDLTexture = SDL_CreateTexture(gSDLRenderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, viewport_width, viewport_height);

  if (!gFrameBuffer || !gSDLWindow || !gSDLRenderer || !gSDLTexture)
    return -1;

  gDone = 0;
  return 0;
}