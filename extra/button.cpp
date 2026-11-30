#include "button.h"

#include "constants.h"

Button::Button(size_t charPosX,
               size_t charPosY,
               const std::string& text,
               TG::Printer& printerRef)
  : GUIControl(printerRef), _text(text)
{
  _transform.x = charPosX;
  _transform.y = charPosY;
  _transform.w = text.length() + 2;
  _transform.h = 2;

  _pixelPerfect.x = charPosX * Constants::CharWidth + Constants::CharWidth / 2 + 2;
  _pixelPerfect.y = charPosY * Constants::CharHeight + Constants::CharHeight / 2;
  _pixelPerfect.w = _transform.w * Constants::CharWidth - Constants::CharWidth - 4;
  _pixelPerfect.h = _transform.h * Constants::CharHeight - 2;
}

// =============================================================================

Button::Button(int px,
               int py,
               TG::NameCP437 glyph,
               GlyphRotation angle,
               TG::Printer& printerRef)
  : GUIControl(printerRef), _glyph(glyph), _angle(angle)
{
  _transform.x = px;
  _transform.y = py;

  _transform.w = Constants::CharWidth * 2;

  // To compensate for glyph's background.
  _transform.h = Constants::CharHeight + 4;

  _pixelPerfect.x = _transform.x;
  _pixelPerfect.y = _transform.y;
  _pixelPerfect.w = _transform.w;
  _pixelPerfect.h = _transform.h;
}

// =============================================================================

void Button::DrawDisabled()
{
  // Block fill.
  _printerRef.DrawFilledRect(
    _pixelPerfect.x,
    _pixelPerfect.y,
    _pixelPerfect.w,
    _pixelPerfect.h,
    Constants::GUIDisabledColor
  );

  _printerRef.DrawFilledRect(
    _pixelPerfect.x + kButtonBorderSize,
    _pixelPerfect.y + kButtonBorderSize,
    _pixelPerfect.w - kBorderSizeDoubled,
    _pixelPerfect.h - kBorderSizeDoubled,
    TG::Colors::Black
  );

  if (_glyph != TG::NameCP437::FIRST)
  {
    if (_angle != GlyphRotation::A_0)
    {
      size_t offset = 0;

      if      (_angle == GlyphRotation::A_90)  offset = 6;
      else if (_angle == GlyphRotation::A_270) offset = 10;

      _printerRef.DrawGlyph(
        _transform.x + offset,
        _transform.y + 2,
        _glyph,
        Constants::GUIDisabledColor,
        TG::Colors::None,
        (uint16_t)_angle
      );
    }
    else
    {
      _printerRef.PrintPP(
        _transform.x + Constants::CharWidthHalf,
        _transform.y + 2,
        _glyph,
        Constants::GUIDisabledColor,
        TG::Colors::None
      );
    }
  }
  else
  {
    _printerRef.PrintFB(
      _transform.x + 1,
      _transform.y + 1,
      _text,
      TG::Printer::TextAlignment::LEFT,
      Constants::GUIDisabledColor,
      TG::Colors::None
    );
  }
}

// =============================================================================

void Button::DrawEnabled()
{
  // Block fill.
  _printerRef.DrawFilledRect(
    _pixelPerfect.x,
    _pixelPerfect.y,
    _pixelPerfect.w,
    _pixelPerfect.h,
    TG::Colors::White
  );

  // Cut from block.
  if (_mdownFlag)
  {
    _printerRef.DrawFilledRect(
      _pixelPerfect.x + kButtonBorderSize,
      _pixelPerfect.y + kButtonBorderSize,
      _pixelPerfect.w - kBorderSizeDoubled,
      _pixelPerfect.h - kBorderSizeDoubled,
      _bgColor
    );
  }
  else
  {
    _printerRef.DrawFilledRect(
      _pixelPerfect.x + kButtonBorderSize,
      _pixelPerfect.y + kButtonBorderSize,
      _pixelPerfect.w - kBorderSizeDoubled,
      _pixelPerfect.h - kBorderSizeDoubled,
      (_hoverFlag ? kHoverColor : _bgColor)
    );
  }

  if (_glyph != TG::NameCP437::FIRST)
  {
    if (_angle != GlyphRotation::A_0)
    {
      size_t offset = 0;

      if      (_angle == GlyphRotation::A_90)  offset = 6;
      else if (_angle == GlyphRotation::A_270) offset = 10;

      _printerRef.DrawGlyph(
        _transform.x + offset,
        _transform.y + 2,
        _glyph,
        _fgColor,
        TG::Colors::None,
        (uint16_t)_angle
      );
    }
    else
    {
      _printerRef.PrintPP(
        _transform.x + Constants::CharWidthHalf,
        _transform.y + 2,
        _glyph,
        _fgColor,
        ( (_hoverFlag and not _mdownFlag) ? kHoverColor : _bgColor )
      );
    }
  }
  else
  {
    _printerRef.PrintFB(
      _transform.x + 1,
      _transform.y + 1,
      _text,
      TG::Printer::TextAlignment::LEFT,
      _fgColor,
      ( (_hoverFlag and not _mdownFlag) ? kHoverColor : _bgColor )
    );
  }
}

// =============================================================================

void Button::Draw()
{
  if (not _enabled)
  {
    DrawDisabled();
  }
  else
  {
    DrawEnabled();
  }
}

