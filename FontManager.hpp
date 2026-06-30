#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Theme.hpp"

// ============================================================
//  FontManager.hpp
//  Loads the rounded display font used across all screens.
//  If the custom font files aren't found in assets/fonts/,
//  falls back to SFML's default so the app still runs.
//
//  RECOMMENDED FONT: "Baloo 2" (Google Fonts, free, OFL license)
//  -> https://fonts.google.com/specimen/Baloo+2
//  Download "Baloo2-Bold.ttf" and "Baloo2-Regular.ttf" and place
//  them in assets/fonts/ to get the exact rounded look from the
//  reference menu design. Any other rounded/bold font works too.
// ============================================================
class FontManager {
public:
    static FontManager& instance() {
        static FontManager fm;
        return fm;
    }

    const sf::Font& bold() const { return m_bold; }
    const sf::Font& regular() const { return m_regular; }

private:
    sf::Font m_bold;
    sf::Font m_regular;

    FontManager() {
        bool boldOk    = m_bold.loadFromFile(Theme::FONT_BOLD_PATH);
        bool regularOk = m_regular.loadFromFile(Theme::FONT_REGULAR_PATH);

        if (!boldOk) {
            std::cerr << "[FontManager] Could not load " << Theme::FONT_BOLD_PATH
                      << " - falling back to a system font search.\n";
            if (!tryFallback(m_bold)) {
                std::cerr << "[FontManager] No fallback font found either. "
                             "Text may not render. Place a .ttf in assets/fonts/.\n";
            }
        }
        if (!regularOk) {
            std::cerr << "[FontManager] Could not load " << Theme::FONT_REGULAR_PATH
                      << " - falling back to a system font search.\n";
            if (!tryFallback(m_regular)) {
                std::cerr << "[FontManager] No fallback font found either. "
                             "Text may not render. Place a .ttf in assets/fonts/.\n";
            }
        }
    }

    // Tries a few common system font locations so the app degrades
    // gracefully on machines without the bundled font files yet.
    bool tryFallback(sf::Font& font) {
        const char* candidates[] = {
            "C:/Windows/Fonts/segoeuib.ttf",
            "C:/Windows/Fonts/arialbd.ttf",
            "C:/Windows/Fonts/arial.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
            "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
            "/System/Library/Fonts/Supplemental/Arial.ttf"
        };
        for (const char* path : candidates) {
            if (font.loadFromFile(path)) return true;
        }
        return false;
    }
};
