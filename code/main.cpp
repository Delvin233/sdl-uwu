#include <SDL3/SDL.h>

void
PrintSDLLibraryInfo ()
{
  // Example from docs
  const int compiled = SDL_VERSION;     /* hardcoded number from SDL headers */
  const int linked = SDL_GetVersion (); /* reported by linked SDL library */

  SDL_Log ("We compiled against SDL version %d.%d.%d ...\n",
           SDL_VERSIONNUM_MAJOR (compiled), SDL_VERSIONNUM_MINOR (compiled),
           SDL_VERSIONNUM_MICRO (compiled));

  SDL_Log ("But we are linking against SDL version %d.%d.%d.\n",
           SDL_VERSIONNUM_MAJOR (linked), SDL_VERSIONNUM_MINOR (linked),
           SDL_VERSIONNUM_MICRO (linked));
}
int
main ()
{
  if (!SDL_Init (SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
      SDL_Log ("Failed to initialize video: %s", SDL_GetError ());
      return -1;
    }
  PrintSDLLibraryInfo ();

  SDL_Window *mWindow;
  mWindow = SDL_CreateWindow ("sdl-uww", 640, 480, SDL_WINDOW_RESIZABLE);

  SDL_Renderer *mRenderer;
  mRenderer = SDL_CreateRenderer (mWindow, nullptr);

  SDL_Surface *mSurface = SDL_LoadPNG ("../assets/catFight.png");
  if (mSurface == nullptr)
    {
      SDL_Log ("Failed to load image: %s", SDL_GetError ());
    }

  SDL_Texture *mTexture = SDL_CreateTextureFromSurface (mRenderer, mSurface);

  bool mRunning = true;

  const SDL_FRect mDestRect{
    .x = 20,
    .y = 20,
    .w = 80,
    .h = 80,
  };

  while (mRunning)
    {
      SDL_Event Event;

      // Input
      const bool *keyState = SDL_GetKeyboardState (nullptr);

      while (SDL_PollEvent (&Event))
        {
          switch (Event.type)
            {
            case SDL_EVENT_QUIT:
              {
                mRunning = false;
                break;
              }
            case SDL_EVENT_KEY_DOWN:
              {
                if (keyState[SDL_SCANCODE_ESCAPE] == true)
                  {
                    SDL_Quit ();
                  }
                break;
              }
            }
        }

      // Update

      // Render
      SDL_SetRenderDrawColor (mRenderer, 0x4D, 0x4D, 0x4D, SDL_ALPHA_OPAQUE);
      SDL_RenderClear (mRenderer);
      SDL_RenderTexture (mRenderer, mTexture, nullptr, &mDestRect);
      SDL_RenderPresent (mRenderer);
    }

  // Destroying after quiting
  SDL_DestroySurface (mSurface);
  SDL_DestroyTexture (mTexture);
  SDL_DestroyRenderer (mRenderer);
  SDL_DestroyWindow (mWindow);
  SDL_Quit ();
  return 0;
}
