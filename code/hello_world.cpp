#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <cstdio>

int
main ()
{
  if (!SDL_Init (SDL_INIT_VIDEO))
    {
      SDL_Log ("Failed");
      return -1;
    };

  int width = 900;
  int height = 600;
  bool shouldQuit = false;

  SDL_Window *Window;
  Window = SDL_CreateWindow ("hoorraa", width, height, SDL_WINDOW_RESIZABLE);

  SDL_Renderer *Renderer;
  Renderer = SDL_CreateRenderer (Window, NULL);

  while (!shouldQuit)
    {
      SDL_Event Event;
      while (SDL_PollEvent (&Event))
        {
          switch (Event.type)
            {
            case SDL_EVENT_QUIT:
              shouldQuit = true;
              printf ("SDL_Quit \n");
              break;
            }
        }
      SDL_RenderClear (Renderer);
      SDL_RenderPresent (Renderer);
    }

  SDL_DestroyRenderer (Renderer);
  SDL_DestroyWindow (Window);

  SDL_Quit ();
  return 0;
}
