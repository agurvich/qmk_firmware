# agurvich NK65 keymap

ANSI 65% layout on RGB Matrix, with two custom lighting effects ported from
my old wt_rgb_backlight fork (see `rgb_matrix_user.inc`):

- **ABG_FIREPATH** (boot default): keys glow red for ~2 s after a press, otherwise dark.
- **ABG_SOLID_SHIFT**: solid pastel-yellow base hue; pressed keys shift hue and fade back.

`Fn`+`End` (ABGDEBUG) toggles between them. Caps Lock turns the whole board red;
holding `Fn` turns it purple.

Build: `qmk compile -kb novelkeys/nk65/v1 -km agurvich`
