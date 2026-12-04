#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

static SDL_Window *mWindow;
static SDL_Renderer *mRenderer;

SDL_AppResult
SDL_AppInit (void **appstate, int argc, char *argv[])
{
  // Initialize subsytems
  if (!SDL_Init (SDL_INIT_VIDEO))
    {

      SDL_Log ("failed to initialize: %s", SDL_GetError ());
      return SDL_APP_FAILURE;
    }

  // Create Window
  mWindow = SDL_CreateWindow ("del-callback", 320, 240, SDL_WINDOW_RESIZABLE);

  return SDL_APP_CONTINUE;
};

SDL_AppResult
SDL_AppEvent (void *appstate, SDL_Event *event)
{
  // Keyboard input events
  const bool *keyState = SDL_GetKeyboardState (nullptr);
  if (event->type == SDL_EVENT_KEY_DOWN)
    {
      if (keyState[SDL_SCANCODE_ESCAPE] == true)
        {
          return SDL_APP_SUCCESS;
        }
    }
  return SDL_APP_CONTINUE;
};

SDL_AppResult
SDL_AppIterate (void *appstate)
{
  // just keep running till app success or failure
  return SDL_APP_CONTINUE;
};

void
SDL_AppQuit (void *appstate, SDL_AppResult result)
{
  // What happens when we see achieve app success or failure
  SDL_Log ("see you again?");
};

// actually, the hell.c program used for the enscripton test uses the callback
// approach
