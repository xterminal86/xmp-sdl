#include <memory>
#include <vector>
#include <format>

#include <SDL2/SDL.h>

#include "printer.h"
#include "constants.h"
#include "button.h"
#include "button-toggle.h"
#include "slider.h"
#include "list-box.h"
#include "utils.h"

SDL_Window* Window = nullptr;
SDL_Renderer* Renderer = nullptr;

TG::Printer Printer;

uint64_t DeltaTime = 0;

std::vector<std::unique_ptr<GUIControl>> Buttons;

std::unique_ptr<ListBox<std::string>> List;

using SliderPtr = std::unique_ptr<Slider>;

std::vector<SliderPtr> Sliders;

int64_t Counter = 0;

bool IsRunning = true;

void InitControls()
{
  List = std::make_unique<ListBox<std::string>>(10, 1, 30, 10, Printer, 4);

  Buttons.emplace_back(
    std::make_unique<Button>(0, 1, " + ", Printer)
  );

  Buttons.back()->OnClick = []()
  {
    Counter++;
    List->Add(std::format("Item {}", Counter));
  };

  Buttons.emplace_back(
    std::make_unique<Button>(0, 5, " - ", Printer)
  );

  Buttons.back()->OnClick = []()
  {
    Counter--;
  };

  Buttons.emplace_back(
    std::make_unique<Button>(
      50, 300, TG::NameCP437::UARROW_1, GUIControl::GlyphRotation::A_90, Printer
    )
  );

  Buttons.emplace_back(
    std::make_unique<Button>(8, 14, "Disabled", Printer)
  );

  Buttons.back()->OnClick = []()
  {
    SDL_Log("Disabled button callback");
  };

  Buttons.back()->SetEnabled(false);

  Button* btnDisabled = (Button*)Buttons.back().get();

  Buttons.emplace_back(
    std::make_unique<ToggleButton>(17, 14, "Toggler", Printer)
  );

  Buttons.back()->OnClick = [btnDisabled]()
  {
    btnDisabled->SetEnabled( not btnDisabled->IsEnabled() );
  };

  Buttons.emplace_back(
    std::make_unique<Button>(
      Constants::WindowWidth - 32,
      0,
      TG::NameCP437::X,
      GUIControl::GlyphRotation::A_0,
      Printer
    )
  );

  Buttons.back()->OnClick = []()
  {
    IsRunning = false;
  };

  Buttons.emplace_back(
    std::make_unique<ToggleButton>(
      500, 500, TG::NameCP437::HEART, GUIControl::GlyphRotation::A_0, Printer
    )
  );

  Buttons.emplace_back(
    std::make_unique<ToggleButton>(
      550, 500, TG::NameCP437::DIAMOND, GUIControl::GlyphRotation::A_0, Printer
    )
  );

  Buttons.emplace_back(
    std::make_unique<ToggleButton>(
      600, 500, TG::NameCP437::CLUB, GUIControl::GlyphRotation::A_0, Printer
    )
  );

  Buttons.emplace_back(
    std::make_unique<ToggleButton>(
      650, 500, TG::NameCP437::SPADE, GUIControl::GlyphRotation::A_0, Printer
    )
  );

  Sliders.emplace_back(
    std::make_unique<Slider>(700, 50, 200, 10, false, Printer)
  );
  Sliders.emplace_back(
    std::make_unique<Slider>(700, 150, 200, 0, false, Printer)
  );
  Sliders.emplace_back(
    std::make_unique<Slider>(700, 250, 200, 1, false, Printer)
  );
  Sliders.emplace_back(
    std::make_unique<Slider>(700, 350, 200, 2, false, Printer)
  );
  Sliders.emplace_back(
    std::make_unique<Slider>(700, 450, 200, 3, false, Printer)
  );
  Sliders.emplace_back(
    std::make_unique<Slider>(700, 550, 200, 4, false, Printer)
  );
  Sliders.emplace_back(
    std::make_unique<Slider>(100, 200, 200, 300, true, Printer)
  );
  Sliders.emplace_back(
    std::make_unique<Slider>(50, 600, 400, 600, false, Printer, false)
  );
  Sliders.emplace_back(
    std::make_unique<Slider>(550, 600, 100, 33, false, Printer)
  );
}

// =============================================================================

void Draw()
{
  Printer.Clear();

  Printer.DrawFilledRect(0, 0, Constants::WindowWidth, 30, TG::Colors::Blue);

  Printer.PrintFB(Constants::WindowCharWidthVisible / 2,
                  0,
                  " DRAG ME ",
                  TG::Printer::TextAlignment::CENTER,
                  TG::Colors::White,
                  0x00AAAA);

  for (auto& b : Buttons)
  {
    b->Draw();
  }

  Printer.PrintFB(2,
                  4,
                  std::format("{}", Counter),
                  TG::Printer::TextAlignment::LEFT,
                  TG::Colors::White);

  List->Draw();

  Printer.DrawGlyph(100,  40, TG::NameCP437::UARROW_1, TG::Colors::White, TG::Colors::Red, 0);
  Printer.DrawGlyph(100,  72, TG::NameCP437::UARROW_1, TG::Colors::White, TG::Colors::Red, 45);
  Printer.DrawGlyph(100, 104, TG::NameCP437::UARROW_1, TG::Colors::White, TG::Colors::Red, 90);

  Printer.DrawLine(800, 200, 850, 300, TG::Colors::Yellow);

  // delta time
  Printer.PrintFB(Constants::WindowCharWidthVisible,
                  Constants::WindowCharHeightVisible,
                  std::to_string(DeltaTime),
                  TG::Printer::TextAlignment::RIGHT,
                  TG::Colors::Yellow);

  for (SliderPtr& s : Sliders)
  {
    s->Draw();
  }

  Printer.Render();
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

int main(int argc, char* argv[])
{
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
  {
    fprintf(stderr, "SDL_Init Error: %s\n", SDL_GetError());
    return EXIT_FAILURE;
  }

  uint32_t flags = SDL_WINDOW_SHOWN | SDL_WINDOW_BORDERLESS;

  Window = SDL_CreateWindow("GUI controls test",
                            SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED,
                            Constants::WindowWidth,
                            Constants::WindowHeight,
                            flags);
  if (Window == nullptr)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "Failed to create SDL window: '%s'",
                 SDL_GetError());
    return EXIT_FAILURE;
  }

  int rc = SDL_SetWindowHitTest(Window, HitTestCallback, nullptr);
  if (rc == -1)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "SDL_SetWindowHitTest(): '%s'", SDL_GetError());
    return EXIT_FAILURE;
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
      Renderer = SDL_CreateRenderer(Window, i, info.flags);
      if (Renderer != nullptr)
      {
        break;
      }
    }
  }

  if (Renderer == nullptr)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                 "Couldn't create renderer: "
                 "maybe render to texture isn't supported.\n");
    return EXIT_FAILURE;
  }

  SDL_SetRenderDrawColor(Renderer, 0, 0, 0, 255);

  SDL_DisplayMode sdm;
  if (SDL_GetCurrentDisplayMode(0, &sdm) != 0)
  {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "%s", SDL_GetError());
    return EXIT_FAILURE;
  }

  SDL_Log("Window size: %dx%d", sdm.w, sdm.h);
  SDL_Log("Window size (chars): %lux%lu",
          Constants::WindowCharWidth,
          Constants::WindowCharHeight);

  if (not Printer.Init(Renderer,
                       Constants::WindowWidth,
                       Constants::WindowHeight,
                       Constants::GlobalScale))
  {
    return EXIT_FAILURE;
  }

  InitControls();

  uint64_t dt = SDL_GetTicks64();

  SDL_Event evt;

  MouseInfo mi;

  uint64_t updateAfter = 0;

  while (IsRunning)
  {
    while (SDL_PollEvent(&evt))
    {
      switch (evt.type)
      {
        case SDL_KEYDOWN:
        {
          switch (evt.key.keysym.sym)
          {
            case SDLK_ESCAPE:
            {
              goto l_exit;
            }
            break;

            // -----------------------------------------------------------------

            case SDLK_DOWN:
            {
              List->SelectNextItem();

              int curItem = List->GetCurrentItemIndex();
              if (curItem != -1 and curItem >= List->GetBottomItemIndex())
              {
                List->ScrollDown();
              }

              SDL_Log("List box index = %d", curItem);
            }
            break;

            // -----------------------------------------------------------------

            case SDLK_UP:
            {
              List->SelectPreviousItem();

              int curItem = List->GetCurrentItemIndex();
              if (curItem != -1 and curItem <= List->GetTopItemIndex())
              {
                List->ScrollUp();
              }

              SDL_Log("List box index = %d", curItem);
            }
            break;
          }
        }
        break;

        // ---------------------------------------------------------------------

        case SDL_MOUSEBUTTONDOWN:
        {
          if (evt.button.button == 1)
          {
            Utils::GetMouseInfo(evt.button, mi);

            for (auto& b : Buttons)
            {
              b->MouseDown(mi);
            }

            List->MouseToItemIndex(mi);

            for (SliderPtr& s : Sliders)
            {
              s->MouseDown(mi);
            }
          }
        }
        break;

        // ---------------------------------------------------------------------

        case SDL_MOUSEBUTTONUP:
        {
          if (evt.button.button == 1)
          {
            Utils::GetMouseInfo(evt.button, mi);

            for (auto& b : Buttons)
            {
              b->MouseUp(mi);
            }

            for (SliderPtr& s : Sliders)
            {
              s->MouseUp(mi);
            }
          }
        }
        break;

        // ---------------------------------------------------------------------

        case SDL_MOUSEMOTION:
        {
          Utils::GetMouseInfo(evt.button, mi);

          for (auto& b : Buttons)
          {
            b->MouseOver(mi);
          }

          List->SetMouseHoverFlag(mi);

          for (SliderPtr& s : Sliders)
          {
            s->MouseOver(mi);
          }
        }
        break;

        // ---------------------------------------------------------------------

        case SDL_MOUSEWHEEL:
        {
          if (List->IsMouseInside(evt.wheel.mouseX, evt.wheel.mouseY))
          {
            if (evt.wheel.y < 0)
            {
              List->ScrollDown();
            }
            else
            {
              List->ScrollUp();
            }
          }
        }
        break;

        // ---------------------------------------------------------------------

        case SDL_QUIT:
        {
          goto l_exit;
        }
        break;

        default:
          break;
      }

      //_appStates[_currentState]->HandleEvent(evt);
    }

    dt = SDL_GetTicks64();

    Draw();

    if (SDL_GetTicks64() - updateAfter > 500)
    {
      updateAfter = SDL_GetTicks64();
      DeltaTime = SDL_GetTicks64() - dt;
    }
  }

l_exit:

  SDL_Quit();

  return EXIT_SUCCESS;
}
