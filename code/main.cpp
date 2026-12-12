#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <cassert>
#include <string>
#include <vector>

struct AnimFrame
{
  SDL_FRect mSrcRect;
  AnimFrame (float x, float y, float w, float h)
  {
    mSrcRect.x = x;
    mSrcRect.y = y;
    mSrcRect.w = w;
    mSrcRect.h = h;
  }
  // TODO: Add some delays in the frames where and when needed
  // HACK: Multiplying the delay in the game loop by 4 is kinda fine...
};

struct Animation
{
  std::vector<AnimFrame> mAnimFrames;
  std::size_t mCurrentAnimFrame = 0;
  std::size_t mMaxAnimFrame = 0;

  // Constructor
  Animation () {}

  void
  LoadAnimFrames (float startingX, float startingY, float w, float h,
                  int numberOfAnimations)
  {
    for (std::size_t i = 0; i < numberOfAnimations; i++)
      {
        mAnimFrames.push_back (
            AnimFrame (startingX + (w * i), startingY, w, h));
      }

    mMaxAnimFrame = numberOfAnimations;
  }

  // Get current frame at a particular index
  SDL_FRect
  GetFrameAsSDL_FRect (int index)
  {
    return mAnimFrames.at (index).mSrcRect;
  }
  // Get current frame
  SDL_FRect
  GetFrameAsSDL_FRect ()
  {
    return mAnimFrames.at (mCurrentAnimFrame).mSrcRect;
  }

  void
  PlayAndLopAnimFrames ()
  {
    mCurrentAnimFrame++;
    if (mCurrentAnimFrame > mMaxAnimFrame - 1)
      {
        mCurrentAnimFrame = 0;
        // SDL_Log ("End of anim");
      }
  }
};

struct Sprite
{
  SDL_Texture *mTexture;
  SDL_FRect mSrcRect;
  SDL_FRect mDestRect;
  Animation mAnimation;
  SDL_FlipMode mFlipMode = SDL_FLIP_NONE;

  // Constructor
  Sprite (SDL_Renderer *r, std::string filename)
  {
    // A test surface
    SDL_Surface *surface;

    surface = SDL_LoadBMP (filename.c_str ());
    if (surface == nullptr)
      {
        SDL_Log ("Failied to load img: %surface", SDL_GetError ());
      }
    // Get palete details
    SDL_Palette *palette = SDL_GetSurfacePalette (surface);

    // Get format details
    const SDL_PixelFormatDetails *details
        = SDL_GetPixelFormatDetails (surface->format);

    Uint32 colorKey = SDL_MapRGB (details, palette, 0x00, 0x00, 0x00);

    // A color key is a transparent pixel... so like how we wan to remove the
    // background from the art or asset
    // its best to like make the background a constrasting color thats not part
    // of your assets color
    SDL_SetSurfaceColorKey (surface, true, colorKey);

    mTexture = SDL_CreateTextureFromSurface (r, surface);

    SDL_DestroySurface (surface);

    // mSrcRect = SDL_FRect{
    //   .x = 0,
    //   .y = 0,
    //   .w = 72,
    //   .h = 72,
    // };
    mDestRect = SDL_FRect{
      .x = 50,
      .y = 50,
      .w = 72,
      .h = 72,
    };

    // Setting up animations
    mAnimation.LoadAnimFrames (128 * 0, 128 * 0, 128, 128, 10);
  }

  // Deconstructor
  ~Sprite () { SDL_DestroyTexture (mTexture); }

  // Setting up sprite position and dimensions for destination
  void
  SetSpritePositionDestination (float x, float y)
  {
    mDestRect.x = x;
    mDestRect.y = y;
  }
  void
  SetSpriteDimensionDestination (float w, float h)
  {
    mDestRect.w = w;
    mDestRect.h = h;
  }

  void
  Input ()
  {
    const bool *keyState = SDL_GetKeyboardState (nullptr);

    SDL_Event Event;
    switch (Event.type)
      {
      case SDL_EVENT_KEY_DOWN:
        if (keyState[SDL_SCANCODE_D] == true)
          {
            SDL_Log ("moved");
          }
      }
  }

  void
  Update ()
  {
    // moving and flipping
    static int xDirection = 1;
    if (mDestRect.x > 320 - mDestRect.w)
      {
        xDirection = 0;
        mFlipMode = SDL_FLIP_HORIZONTAL;
      }
    if (mDestRect.x < 0)
      {
        xDirection = 1;
        mFlipMode = SDL_FLIP_NONE;
      }

    if (xDirection == 1)
      {
        mDestRect.x += 0.5f;
      }
    else
      {
        mDestRect.x -= 0.5f;
      }

    mAnimation.PlayAndLopAnimFrames ();
    mSrcRect = mAnimation.GetFrameAsSDL_FRect ();
  }

  void
  Render (SDL_Renderer *r)
  {

    // SDL_RenderTexture (r, mTexture, &mSrcRect, &mDestRect);
    SDL_FPoint center{ .x = 0, .y = 0 };
    SDL_RenderTextureRotated (r, mTexture, &mSrcRect, &mDestRect, 0.0, &center,
                              mFlipMode);
    // Scaling type esp for pixel art though NEAREST does the job lol
    // PIXELART is modern SDL3
    SDL_SetTextureScaleMode (mTexture, SDL_SCALEMODE_PIXELART);
  }
};

// might tank performance if we're constantly changing
// this could be given to a shader or another better approach
struct DynamicText
{
  // Load the text once so it doesnt load on ever frame
  inline static TTF_Font *mFont = nullptr;
  SDL_Texture *mFontTexture = nullptr;
  std::string mCachedText;

  // Constructor
  DynamicText (std::string text, SDL_Renderer *r)
  {
    // Initialize SDL ttf
    if (!TTF_Init ())
      {
        SDL_Log ("Unable to init ttf: %s", SDL_GetError ());
      }
    mFont = TTF_OpenFont (
        "../assets/fonts/Jetbrains/JetBrainsMono-Regular.ttf", 16.0f);

    // Hanging around
    // growing the font size
    // static float x = 1.0f;
    // x += 0.5f;
    TTF_SetFontHinting (mFont, TTF_HINTING_LIGHT);

    if (mFont == nullptr)
      {
        SDL_Log ("Unable to load ttf: %s", SDL_GetError ());
      }

    // checking for text changes for text cache optimization
    if (text != mCachedText)
      {
        SDL_Surface *textSurface = TTF_RenderText_Blended (
            mFont, text.c_str (), 0, SDL_Color{ 255, 255, 255, 255 });

        // SDL_Surface *textSurface = TTF_RenderText_Blended_Wrapped (
        //     mFont, text.c_str (), 0, SDL_Color{ 255, 255, 255, 255 }, 80);

        mFontTexture = SDL_CreateTextureFromSurface (r, textSurface);
        SDL_SetTextureScaleMode (mFontTexture, SDL_SCALEMODE_LINEAR);
        SDL_DestroySurface (textSurface);

        mCachedText = text;
      }
  }
  //  Destructor
  ~DynamicText () { SDL_DestroyTexture (mFontTexture); }

  void
  Render (SDL_Renderer *r, float x, float y, float w, float h)
  {

    SDL_FRect TextRect{
      .x = x,
      .y = y,
      .w = w,
      .h = h,
    };
    SDL_RenderTexture (r, mFontTexture, nullptr, &TextRect);
  }
};

struct SDLApplication
{
  SDL_Window *mWindow;
  SDL_Renderer *mRenderer;
  Sprite *mSprite;

  // for the appliation to keep running
  bool mRunning = true;

  // For fullscreen
  bool mFullscreen = true;

  // Constructor
  SDLApplication ()
  {
    // Initialize video
    SDL_Init (SDL_INIT_VIDEO);

    mWindow = SDL_CreateWindow ("del-SDL", 900, 600, SDL_WINDOW_RESIZABLE);
    mRenderer = SDL_CreateRenderer (mWindow, nullptr);

    SDL_SetRenderLogicalPresentation (mRenderer, 320, 240,
                                      SDL_LOGICAL_PRESENTATION_LETTERBOX);
    if (mRenderer == nullptr)
      {
        SDL_Log ("err_msg: %s", SDL_GetError ());
      }
    else
      {
        SDL_Log ("To me, my RendererName: %s",
                 SDL_GetRendererName (mRenderer));
        // SDL_Log ("Available renderer drivers:");
        // for (int i = 0; i < SDL_GetNumRenderDrivers (); i++)
        //   {
        //     SDL_Log ("%d. %s", i + 1, SDL_GetRenderDriver (i));
        //   }
      }

    int w, h;
    SDL_GetWindowSize (mWindow, &w, &h);
    SDL_WarpMouseInWindow (mWindow, w / 2.00f, h / 2.0f);

    // initialize our game/scene data
    setupSceneData ();
  }

  // Setting up our game/scene data  before initializing
  void
  setupSceneData ()
  {
    mSprite = new Sprite (
        mRenderer, "../assets/individual_sheets/male_hero_template-walk.bmp");
    mSprite->SetSpritePositionDestination (50, 50);
    // hehe seems i have a lot to learn... variables indeed change when they
    // reach a point in code
    // Also the dimension would shrink or increase the size of the texture
    // rendered
    mSprite->SetSpriteDimensionDestination (128, 128);
  }

  // Destructor
  ~SDLApplication ()
  {
    TTF_Quit ();
    delete mSprite;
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
    mSprite->Update ();
  }

  Uint8 r, g, b;
  void
  Render ()
  {
    // Gray background
    SDL_SetRenderDrawColor (mRenderer, 0x4D, 0x4D, 0x4D, 0xFF);
    SDL_RenderClear (mRenderer);

    SDL_SetRenderDrawColor (mRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
    // SDL_RenderDebugText (mRenderer, 0.0f, 0.0f, "uwu");
    static int counter = 0;
    counter++;
    SDL_RenderDebugTextFormat (mRenderer, 0.0f, 0.0f, "Debug Uwu counter: %d",
                               counter);

    // Render  our UI ontop of everything with the ttf text
    std::string uwuCounter = "Hello and welcome to my home";
    // std::string uwuCounter = "2nd uwu counter: " + std::to_string
    // (counter);
    DynamicText Hello (uwuCounter, mRenderer);
    Hello.Render (mRenderer, 20.0f, 20.0f, 100.0f, 10.0f);

    mSprite->Render (mRenderer);

    // More drawing operations
    SDL_RenderPresent (mRenderer);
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
        // SDL_Delay (16 * 4);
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
