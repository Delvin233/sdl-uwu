#include <SDL3/SDL.h>
#include <cassert>
#include <string>
#include <vector>

struct Particles
{
  struct Particle
  {
    SDL_FPoint mPoint;
    float speed;
    float velocity; // along a sine wave

    void
    Randomize ()
    {
      // speed = 3.0f + static_cast<float> (SDL_rand (50));
      speed = SDL_randf () * 10;
      velocity = 1.0f + static_cast<float> (SDL_rand (180));
    }
  };

  std::vector<SDL_FPoint> mPoints;
  std::vector<Particle> mParticles;
  Particles (size_t numberOfPoints)
  {
    for (int i = 0; i < numberOfPoints; i++)
      {
        Particle particle;
        particle.Randomize ();
        // particle.speed = 3.0f + static_cast<float> (SDL_rand (50));
        particle.speed = SDL_randf () * 10;
        particle.velocity = 1.0f + static_cast<float> (SDL_rand (180));

        SDL_FPoint point
            = SDL_FPoint{ .x = static_cast<float> (SDL_rand (320)),
                          .y = static_cast<float> (SDL_rand (10)) };
        mParticles.push_back (particle);
        mPoints.push_back (point);
      }
  }
};

struct SDLApplication
{
  SDL_Window *mWindow;
  SDL_Renderer *mRenderer;
  Particles mParticlesSystem{ 1000 };

  // for the appliation to keep running
  bool mRunning = true;

  // For fullscreen
  bool mFullscreen = true;

  // A test surface
  SDL_Surface *mSurface;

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

    // mSurface = SDL_LoadBMP ("../assets/catFight.bmp");
    // if (mSurface == nullptr)
    //   {
    //     SDL_Log ("Failied to load img: %s", SDL_GetError ());
    //   }
  }

  // Destructor
  ~SDLApplication ()
  {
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
    for (int i = 0; i < mParticlesSystem.mPoints.size (); i++)
      {
        mParticlesSystem.mPoints[i].x
            += SDL_sinf (mParticlesSystem.mParticles[i].velocity) * 0.5f;
        mParticlesSystem.mPoints[i].y
            += (mParticlesSystem.mParticles[i].speed * 0.5f);

        mParticlesSystem.mParticles[i].velocity += 0.1f;

        if (mParticlesSystem.mPoints[i].y > 240)
          {
            mParticlesSystem.mPoints[i].y = 0;
            mParticlesSystem.mParticles[i].Randomize ();
          }
      }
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

    r = 0xFF;
    g = 0xFF;
    b = 0xFF;
    SDL_SetRenderDrawColor (mRenderer, r, g, b, 0xFF);
    // SDL_RenderLine (mRenderer, 0, 0, 150, 150);

    // float x, y, w, h;
    // SDL_FRect myRect{ x = 150, y = 150, w = 100, h = 50 };
    // SDL_RenderRect (mRenderer, &myRect);

    SDL_RenderPoints (mRenderer, mParticlesSystem.mPoints.data (),
                      mParticlesSystem.mPoints.size ());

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
