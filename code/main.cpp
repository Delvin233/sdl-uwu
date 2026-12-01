#include <SDL3/SDL.h>
#include <cassert>
#include <string>

struct SDLApplication
{
  SDL_Window *mWindow;
  // for the appliation to keep running
  bool mRunning = true;

  SDL_Surface *mSurface;

  // Constructor
  SDLApplication ()
  {
    SDL_Init (SDL_INIT_VIDEO);
    mWindow = SDL_CreateWindow ("del-SDL", 320, 240, SDL_WINDOW_RESIZABLE);
    int w, h;
    SDL_GetWindowSize (mWindow, &w, &h);
    SDL_WarpMouseInWindow (mWindow, w / 2, h / 2);

    mSurface = SDL_LoadBMP ("../assets/catFight.bmp");
    if (mSurface == nullptr)
      {
        SDL_Log ("Failied to load img: %s", SDL_GetError ());
      }
  }

  // Destructor
  ~SDLApplication ()
  {
    SDL_DestroyWindow (mWindow);
    SDL_Quit ();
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

            // case SDL_EVENT_KEY_DOWN:
            //   SDL_Log ("key was down %d \n", Event.key.key);
            //   break;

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
    // if (keyState[SDL_SCANCODE_V] == true)
    //   {
    //     SDL_Log ("V was pressed");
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
  void
  Render ()
  {
    SDL_Surface *windowSurface = SDL_GetWindowSurface (mWindow);
    if (nullptr != windowSurface)
      {
        SDL_BlitSurface (mSurface, nullptr, windowSurface, nullptr);
        SDL_UpdateWindowSurface (mWindow);
      }
    else
      {
        SDL_Log ("err_msg: %s", SDL_GetError ());
      }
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
