#include <SDL3/SDL.h>
#include <cassert>
#include <string>

struct SDLApplication
{
  SDL_Window *mWindow;
  SDL_Renderer *mRenderer;
  SDL_Texture *mTexture;

  // for the appliation to keep running
  bool mRunning = true;

  // For fullscreen
  bool mFullscreen = true;

  // A test surface
  SDL_Surface *surface;

  // Constructor
  SDLApplication ()
  {
    SDL_Init (SDL_INIT_VIDEO);
    mWindow = SDL_CreateWindow ("del-SDL", 320, 240, SDL_WINDOW_RESIZABLE);
    mRenderer = SDL_CreateRenderer (mWindow, nullptr);
    SDL_SetRenderLogicalPresentation (mRenderer, 320, 240,
                                      SDL_LOGICAL_PRESENTATION_LETTERBOX);
    if (mRenderer == nullptr)
      {
        SDL_Log ("err_msg: %s", SDL_GetError ());
      }
    else
      {
        SDL_Log ("To me, my %s", SDL_GetRendererName (mRenderer));
        // SDL_Log ("Available renderer drivers:");
        // for (int i = 0; i < SDL_GetNumRenderDrivers (); i++)
        //   {
        //     SDL_Log ("%d. %s", i + 1, SDL_GetRenderDriver (i));
        //   }
      }

    int w, h;
    SDL_GetWindowSize (mWindow, &w, &h);
    SDL_WarpMouseInWindow (mWindow, w / 2.00f, h / 2.0f);

    surface = SDL_LoadBMP ("../assets/Drifter.bmp");
    if (surface == nullptr)
      {
        SDL_Log ("Failied to load img: %s", SDL_GetError ());
      }
    mTexture = SDL_CreateTextureFromSurface (mRenderer, surface);
    SDL_DestroySurface (surface);
  }

  // Destructor
  ~SDLApplication ()
  {
    SDL_DestroyTexture (mTexture);
    SDL_RenderClear (mRenderer);
    SDL_DestroyWindow (mWindow);
    SDL_Quit ();
  }
  // Handle inputs fro I/O or networking devices
  void
  Input ()
  {
    const bool *keyState = SDL_GetKeyboardState (nullptr);

    SDL_Event Event;
    while (SDL_PollEvent (&Event))
      {
        switch (Event.type)
          {
          case SDL_EVENT_QUIT:
            mRunning = false;
            SDL_Log ("SDL_Quit \n");
            break;

          case SDL_EVENT_KEY_DOWN:
            if (keyState[SDL_SCANCODE_ESCAPE] == true)
              {
                mRunning = false;
              }
            if (keyState[SDL_SCANCODE_F] == true)
              {
                // interesting toggle
                mFullscreen = !mFullscreen;

                SDL_SetWindowFullscreen (mWindow, mFullscreen);
              }
            break;

            // case SDL_EVENT_MOUSE_MOTION:
            //   SDL_Log ("Mouse position: %f, %f \n", Event.motion.xrel,
            //            Event.motion.yrel);
            //   break;

            // case SDL_EVENT_MOUSE_BUTTON_DOWN:
            //   SDL_Log ("clicked: 1 for single, 2 for double, and on and on:
            //   %d",
            //            Event.button.clicks);
            //   if (Event.button.button == SDL_BUTTON_LEFT)
            //     {
            //       SDL_Log ("left_button_clicked: %d", Event.button.button);
            //     }
            //   else if (Event.button.button == SDL_BUTTON_RIGHT)
            //     {
            //       SDL_Log ("right_button_clicked: %d", Event.button.button);
            //     }
            //   else if (Event.button.button == SDL_BUTTON_MIDDLE)
            //     {
            //       SDL_Log ("middle_button_clicked: %d",
            //       Event.button.button);
            //     }
            //   break;
          }
      }
    // if (keyState[SDL_SCANCODE_A] == true)
    //   {
    //     r = 0xFf;
    //   }
    // if (keyState[SDL_SCANCODE_S] == true)
    //   {
    //     g = 0xFf;
    //   }
    // if (keyState[SDL_SCANCODE_D] == true)
    //   {
    //     b = 0xFf;
    //   }
    // if (keyState[SDL_SCANCODE_F] == true)
    //   {
    //     r = 0xDC;
    //     g = 0x75;
    //     b = 0x2F;
    //   }
    // mouse position
    // float x, y;
    // SDL_MouseButtonFlags mouse = SDL_GetMouseState (&x, &y);
    // SDL_Log ("x, y: %f %f", x, y);
  }

  void
  Update ()
  {
  }

  Uint8 r, g, b;
  void
  Render ()
  {
    r = 0x00;
    g = 0x00;
    b = 0x00;

    SDL_SetRenderDrawColor (mRenderer, r, g, b, 0xFF);
    SDL_RenderClear (mRenderer);

    // r = 0xFF;
    // g = 0xFF;
    // b = 0xFF;
    // SDL_SetRenderDrawColor (mRenderer, r, g, b, 0xFF);
    // SDL_RenderLine (mRenderer, 0, 0, 150, 150);

    // float x, y, w, h;
    // SDL_FRect myRect{ x = 150, y = 150, w = 100, h = 50 };
    // SDL_RenderRect (mRenderer, &myRect);

    // Our texture
    const float FRAME_WIDTH = 72.0;
    const float FRAME_HEIGHT = 72.0;
    const int columns = 9;

    int col = 0;
    int row = 0;

    SDL_FRect src_rect{
      .x = col * FRAME_WIDTH,
      .y = row * FRAME_HEIGHT,
      .w = 72,
      .h = 72,
    };
    static SDL_FRect dest_rect{
      .x = 50,
      .y = 50,
      .w = 72,
      .h = 72,
    };
    // let him move a bit
    dest_rect.x += 0.5f;

    SDL_RenderTexture (mRenderer, mTexture, &src_rect, &dest_rect);
    // Scaling type esp for pixel art
    SDL_SetDefaultTextureScaleMode (mRenderer, SDL_SCALEMODE_PIXELART);

    // More drawing operations
    SDL_RenderPresent (mRenderer);
    // SDL_Surface *windowSurface = SDL_GetWindowSurface (mWindow);
    // if (nullptr != windowSurface)
    //   {
    //     SDL_BlitSurface (mSurface, nullptr, windowSurface, nullptr);
    //     SDL_UpdateWindowSurface (mWindow);
    //   }
    // else
    //   {
    //     SDL_Log ("err_msg: %s", SDL_GetError ());
    //   }
  }

  // Advances our loop by one iteration
  // more like frame by frame
  // makes it easy to add a breakpoint
  void
  Tick ()
  {
    Input ();
    Update ();
    Render ();
  }

  // Main application loop
  void
  MainLoop ()
  {
    Uint64 fps = 0;
    Uint64 lastTime = 0;
    while (mRunning)
      {
        Uint64 currentTick = SDL_GetTicks ();
        Tick ();
        // kinda like vsync
        SDL_Delay (16);
        fps++;
        // Per frame calculation of elapsed time
        Uint64 deltaTime = SDL_GetTicks () - currentTick;

        // Fps calculation
        if (currentTick > lastTime + 1000)
          {
            lastTime = currentTick;
            std::string title;
            title += "del-SDL FPS: " + std::to_string (fps);
            SDL_SetWindowTitle (mWindow, title.c_str ());
            fps = 0;
          }
      }
  }
};

// Entry point
int
main (int argc, char *argv[])
{
  SDLApplication game;
  game.MainLoop ();
  return 0;
}
