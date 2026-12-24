#include "app.h"

#include "constants.h"

Application::Application()
{
  _appStates[AppState::PLAYLIST] = std::make_unique<PlaylistState>(
    _appSettings,
    _printer,
    _soundPlayer
  );

  for (auto& kvp : _appStates)
  {
    kvp.second->Init();
  }
}

// =============================================================================

Application::~Application()
{
  _appStates.clear();

  SDL_Quit();
}

// =============================================================================

bool Application::InitSDL()
{
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
  {
    fprintf(stderr, "SDL_Init Error: %s\n", SDL_GetError());
    return false;
  }

  return true;
}

// =============================================================================

bool Application::InitSound()
{
  return _soundPlayer.Init();
}

// =============================================================================

SDL_HitTestResult HitTestCallback(SDL_Window* win,
                                  const SDL_Point* area,
                                  void* data)
{
  if (area->x < ((int)Constants::WindowWidth - 32) and area->y < 30)
  {
    return SDL_HitTestResult::SDL_HITTEST_DRAGGABLE;
  }

  return SDL_HitTestResult::SDL_HITTEST_NORMAL;
}

// =============================================================================

bool Application::InitDrawing()
{
  uint32_t flags = SDL_WINDOW_SHOWN | SDL_WINDOW_BORDERLESS;

  _window = SDL_CreateWindow("xmp-sdl music player",
                             SDL_WINDOWPOS_CENTERED,
                             SDL_WINDOWPOS_CENTERED,
                             Constants::WindowWidth,
                             Constants::WindowHeight,
                             flags);
  if (_window == nullptr)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "Failed to create SDL window: '%s'",
                 SDL_GetError());
    return false;
  }

  int rc = SDL_SetWindowHitTest(_window, HitTestCallback, nullptr);
  if (rc == -1)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "SDL_SetWindowHitTest(): '%s'", SDL_GetError());
    return EXIT_FAILURE;
  }

  for (auto& kvp : _appStates)
  {
    kvp.second->SetWindowRef(_window);
  }

  int drivers = SDL_GetNumRenderDrivers();

  for (int i = 0; i < drivers; i++)
  {
    SDL_RendererInfo info;
    SDL_GetRenderDriverInfo(i, &info);

    //
    // This is important since printer uses render to texture
    //
    if (info.flags & SDL_RENDERER_TARGETTEXTURE)
    {
      _renderer = SDL_CreateRenderer(_window, i, info.flags);
      if (_renderer != nullptr)
      {
        break;
      }
    }
  }

  if (_renderer == nullptr)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "Couldn't create renderer: "
                 "maybe render to texture isn't supported.\n");
    return false;
  }

  SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 255);

  SDL_DisplayMode sdm;
  if (SDL_GetCurrentDisplayMode(0, &sdm) != 0)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "%s", SDL_GetError());
    return false;
  }

  SDL_Log("Window size: %dx%d", sdm.w, sdm.h);
  SDL_Log("Window size (chars): %lux%lu",
          Constants::WindowCharWidth,
          Constants::WindowCharHeight);

  if (not _printer.Init(_renderer,
                        Constants::WindowWidth,
                        Constants::WindowHeight,
                        Constants::GlobalScale))
  {
    return false;
  }

  return true;
}

// =============================================================================

void Application::Run()
{
  uint64_t drawTime = 0;

  uint64_t updateAfter = 0;

  while (true)
  {
    while (SDL_PollEvent(&_event))
    {
      switch (_event.type)
      {
        case SDL_KEYDOWN:
        {
          switch (_event.key.keysym.sym)
          {
            // TODO: remove afterwards
            case SDLK_ESCAPE:
            {
              return;
            }

            // -----------------------------------------------------------------

            case SDLK_t:
            {
              if (_appSettings.AlwaysOnTop == SDL_TRUE)
              {
                _appSettings.AlwaysOnTop = SDL_FALSE;
              }
              else if (_appSettings.AlwaysOnTop == SDL_FALSE)
              {
                _appSettings.AlwaysOnTop = SDL_TRUE;
              }

              SDL_SetWindowAlwaysOnTop(_window, _appSettings.AlwaysOnTop);
            }
            break;
          }
        }
        break;

        case SDL_QUIT:
          return;
          break;

        default:
          break;
      }

      _appStates[_currentState]->HandleEvent(_event);
    }

    drawTime = SDL_GetTicks64();

    _appStates[_currentState]->DrawStuff();

    if (SDL_GetTicks64() - updateAfter > 500)
    {
      updateAfter = SDL_GetTicks64();
      _appStates[_currentState]->SetDrawTime(SDL_GetTicks64() - drawTime);
    }
  }
}
