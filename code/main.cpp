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

void
PrintSDL3RendererInfo ()
{
  SDL_Log ("Available renderer drivers:");
  for (int i = 0; i < SDL_GetNumRenderDrivers (); i++)
    {
      SDL_Log ("%d. %s", i + 1, SDL_GetRenderDriver (i));
    }
}

struct Constants
{
  float color_scale;
};

// We want to return a gpu shader
SDL_GPUShader *
LoadShader (SDL_Renderer *renderer, const char *filename)
{
  // What the actual gpu device we're using
  SDL_GPUDevice *gpuDevice = SDL_GetGPURendererDevice (renderer);

  // Some info about the shader we'd be using
  size_t shader_size = 0;
  void *shader_code = SDL_LoadFile (filename, &shader_size);

  SDL_GPUShaderCreateInfo shader_info;
  // Memset all the bytes to zero incase there's some garbage
  SDL_zero (shader_info);
  shader_info = { .code_size = shader_size,
                  .code = (const Uint8 *)shader_code,
                  .entrypoint = "main",
                  .format = SDL_GPU_SHADERFORMAT_SPIRV,
                  .num_samplers = 1,
                  .num_uniform_buffers = 1 };

  SDL_GPUShader *result = SDL_CreateGPUShader (gpuDevice, &shader_info);
  // Free the shader code once were done with it
  SDL_free (shader_code);

  return result;
}

// Main way to create a new pipeline, with a new fragment shader
SDL_GPURenderState *
CreateRenderState (SDL_Renderer *renderer, const char *filenamae)
{
  // step 1: we need a shader
  SDL_GPUShader *gpuShader = LoadShader (renderer, filenamae);

  // step 2: we need some shader info
  SDL_GPURenderStateCreateInfo state_info;
  // Memset all the bytes to zero incase there's some garbage
  SDL_zero (state_info);
  state_info.fragment_shader = gpuShader;

  return SDL_CreateGPURenderState (renderer, &state_info);
}

int
main ()
{
  if (!SDL_Init (SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
      SDL_Log ("Failed to initialize video: %s", SDL_GetError ());
      return -1;
    }
  // SDL Library Info
  PrintSDLLibraryInfo ();
  // Renderer Info
  PrintSDL3RendererInfo ();

  SDL_Window *mWindow;
  mWindow = SDL_CreateWindow ("sdl-uww", 640, 480, SDL_WINDOW_RESIZABLE);

  SDL_Renderer *mRenderer;
  // mRenderer = SDL_CreateRenderer (mWindow, "vulkan");
  //
  // Using a GPU Renderer
  mRenderer = SDL_CreateGPURenderer (nullptr, mWindow);

  // Create some renderer states
  // We'd use glslc bin which is package with shaderc on pacman to convert
  // glslc -c fragment.frag -o fragment.frag.spv
  SDL_GPURenderState *customRenderState
      = CreateRenderState (mRenderer, "./fragment.frag.spv");

  SDL_Log ("Current renderer driver: %s", SDL_GetRendererName (mRenderer));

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

  const SDL_FRect mDestRect2{
    .x = 120,
    .y = 20,
    .w = 80,
    .h = 80,
  };
  // Mian loop
  while (mRunning)
    {
      // Delay frames like some vsync
      SDL_Delay (16);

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
      //
      // We do the pushing from CPU to GPU and this changes every time(frame)
      // as we move from CPU to GPU
      // // Some kinda fade in and out shader
      static float increamenter = 0.0f;
      // increamenter += 0.1f;
      static bool grow = true;
      if (grow)
        {
          increamenter += 0.1f;
        }
      if (increamenter > 5.0f)
        {
          grow = false;
        }
      if (!grow)
        {
          increamenter -= 0.1f;
        }
      if (increamenter < 0.03f)
        {
          grow = true;
        }

      // Render
      Constants myConstants;
      myConstants.color_scale = increamenter;

      // We do the pushing from CPU to GPU
      SDL_SetGPURenderState (mRenderer, customRenderState);

      if (!SDL_SetGPURenderStateFragmentUniforms (
              customRenderState, 0, &myConstants, sizeof (Constants)))
        {
          SDL_Log (
              "Failed to push uniform fragment shader from CPU to GPU: %s",
              SDL_GetError ());
        }

      // Background color
      SDL_SetRenderDrawColor (mRenderer, 0x4D, 0x4D, 0x4D, SDL_ALPHA_OPAQUE);
      SDL_RenderClear (mRenderer);

      // Use the customRenderState/ shader
      SDL_RenderTexture (mRenderer, mTexture, nullptr, &mDestRect);

      // Using no custom render state/ shader
      SDL_SetGPURenderState (mRenderer, nullptr);
      SDL_RenderTexture (mRenderer, mTexture, nullptr, &mDestRect2);

      SDL_RenderPresent (mRenderer);
    }

  // Destroying after the quit event
  SDL_DestroySurface (mSurface);
  SDL_DestroyTexture (mTexture);
  SDL_DestroyRenderer (mRenderer);

  // DEBUG: not really sure here... i guess it doesnt crash lol
  SDL_DestroyGPURenderState (customRenderState);
  SDL_DestroyWindow (mWindow);
  SDL_Quit ();
  return 0;
}
