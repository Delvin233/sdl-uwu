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

  const bool *keyState = SDL_GetKeyboardState (nullptr);

  int w, h;
  SDL_GetWindowSize (Window, &w, &h);
  SDL_WarpMouseInWindow (Window, width / 2, height / 2);

  while (!shouldQuit)
    {
      SDL_Event Event;
      while (SDL_PollEvent (&Event))
        {
          switch (Event.type)
            {
            case SDL_EVENT_QUIT:
              shouldQuit = true;
              SDL_Log ("SDL_Quit \n");
              break;

            case SDL_EVENT_KEY_DOWN:
              SDL_Log ("key was down %d \n", Event.key.key);
              break;

              // case SDL_EVENT_MOUSE_MOTION:
              //   SDL_Log ("Mouse position: %f, %f \n", Event.motion.xrel,
              //            Event.motion.yrel);
              //   break;

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
              SDL_Log (
                  "clicked: 1 for single, 2 for double, and on and on: %d",
                  Event.button.clicks);
              if (Event.button.button == SDL_BUTTON_LEFT)
                {
                  SDL_Log ("left_button_clicked: %d", Event.button.button);
                }
              else if (Event.button.button == SDL_BUTTON_RIGHT)
                {
                  SDL_Log ("right_button_clicked: %d", Event.button.button);
                }
              else if (Event.button.button == SDL_BUTTON_MIDDLE)
                {
                  SDL_Log ("middle_button_clicked: %d", Event.button.button);
                }
              break;
            }
        }
      if (keyState[SDL_SCANCODE_V] == true)
        {
          SDL_Log ("V was pressed");
        }

      // mouse position
      // we could just use the mouse events as well
      float x, y;
      // get the "local" mouse position, relative to the window
      SDL_MouseButtonFlags mouse = SDL_GetMouseState (&x, &y);
      // get the global mouse position, relative to the screen
      // SDL_MouseButtonFlags mouse = SDL_GetGlobalMouseState (&x, &y);
      SDL_Log ("x, y: %f %f", x, y);

      // Game/App logic

      SDL_RenderClear (Renderer);
      SDL_RenderPresent (Renderer);
    }

  SDL_DestroyRenderer (Renderer);
  SDL_DestroyWindow (Window);

  SDL_Quit ();
  return 0;
}
