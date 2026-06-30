#pragma once
#include <SFML/Graphics.hpp>
#include <string>

// ============================================================
//  Theme.hpp
//  Central place for the "Light Pink & White" visual identity
//  shared by every screen (Menu, Difficulty, Game, Scoreboard).
// ============================================================
namespace Theme {

    // ---------- Window ----------
    constexpr unsigned int WINDOW_WIDTH  = 1408;
    constexpr unsigned int WINDOW_HEIGHT = 768;

    // ---------- Core Palette ----------
    inline const sf::Color BackgroundTop    (255, 214, 224); // soft pink gradient top
    inline const sf::Color BackgroundBottom (255, 192, 206); // soft pink gradient bottom
    inline const sf::Color PrimaryPink      (240, 130, 150); // buttons / accents
    inline const sf::Color PrimaryPinkDark  (214, 100, 122); // button borders / pressed
    inline const sf::Color PrimaryPinkLight (255, 235, 240); // light fill / hover
    inline const sf::Color White            (255, 255, 255);
    inline const sf::Color SoftWhite        (255, 244, 247);
    inline const sf::Color TextDark         (110,  55,  70); // headings on light bg
    inline const sf::Color TextOnPink       (255, 255, 255); // text on pink buttons
    inline const sf::Color ShadowColor      (200, 110, 130, 90);

    // Board / marks
    inline const sf::Color BoardLine        (255, 255, 255);
    inline const sf::Color BoardCellIdle    (255, 222, 232);
    inline const sf::Color BoardCellHover   (255, 235, 240);
    inline const sf::Color MarkX            (235,  90, 120); // deep pink X
    inline const sf::Color MarkO            (120, 100, 200); // soft violet O (complementary)
    inline const sf::Color WinHighlight     (255, 255, 255, 90);

    // Status text colors
    inline const sf::Color WinColor         (210,  60,  95);
    inline const sf::Color DrawColor        (130, 100, 160);

    // ---------- Fonts ----------
    // Falls back gracefully if a custom font isn't present on disk;
    // see FontManager for the actual loading + fallback logic.
    const std::string FONT_BOLD_PATH    = "assets/fonts/Baloo2-Bold.ttf";
    const std::string FONT_REGULAR_PATH = "assets/fonts/Baloo2-Regular.ttf";

    // ---------- Background Images ----------
    // Path to the shared pink background artwork used on EVERY
    // screen (Menu, Difficulty, Game, Scoreboard). Loaded once by
    // BackgroundImage and reused everywhere. If this file isn't
    // found, screens fall back to the procedural gradient.
    const std::string SHARED_BACKGROUND_PATH = "assets/images/background.png";

    // ---------- Layout ----------
    constexpr float BUTTON_RADIUS   = 34.f;
    constexpr float PANEL_RADIUS    = 28.f;
    constexpr float BOARD_SIZE      = 540.f;
    constexpr float BOARD_MARGIN    = 18.f;

} // namespace Theme
