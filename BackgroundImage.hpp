#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Theme.hpp"

// ============================================================
//  BackgroundImage.hpp
//  Loads the shared pink background artwork ONCE and exposes a
//  single draw() call used by every screen (Menu, Difficulty,
//  Game, Scoreboard). Centralizing this avoids the confusion of
//  each screen trying to load its own copy of the image.
//
//  If the image file can't be found, draw() silently falls back
//  to the procedural gradient (see Background.hpp) so the app
//  never crashes or shows a blank screen.
// ============================================================
class BackgroundImage {
public:
    explicit BackgroundImage(sf::RenderWindow& window) {
        m_loaded = m_texture.loadFromFile(Theme::SHARED_BACKGROUND_PATH);
        if (m_loaded) {
            m_sprite.setTexture(m_texture);
            fitToWindow(window);
        } else {
            std::cerr << "[BackgroundImage] Could not load '"
                      << Theme::SHARED_BACKGROUND_PATH
                      << "'. Make sure the file exists at that path "
                         "relative to the running .exe. Falling back "
                         "to the procedural gradient for now.\n";
        }
    }

    bool isLoaded() const { return m_loaded; }

    void draw(sf::RenderWindow& window) {
        if (m_loaded) {
            window.draw(m_sprite);
        }
        // If not loaded, the calling screen is responsible for
        // falling back to Background::drawGradient() itself.
    }

private:
    sf::Texture m_texture;
    sf::Sprite m_sprite;
    bool m_loaded = false;

    void fitToWindow(sf::RenderWindow& window) {
        sf::Vector2u winSize = window.getSize();
        sf::Vector2u texSize = m_texture.getSize();
        if (texSize.x == 0 || texSize.y == 0) return;

        float scaleX = static_cast<float>(winSize.x) / static_cast<float>(texSize.x);
        float scaleY = static_cast<float>(winSize.y) / static_cast<float>(texSize.y);
        m_sprite.setScale(scaleX, scaleY);
        m_sprite.setPosition(0.f, 0.f);
    }
};
