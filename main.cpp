#include "app.h"

int main()
{
  Application app;

  bool initOk = app.InitSDL() and app.InitSound() and app.InitDrawing();
  if (not initOk)
  {
    return EXIT_FAILURE;
  }

  app.Run();

  return EXIT_SUCCESS;
}

