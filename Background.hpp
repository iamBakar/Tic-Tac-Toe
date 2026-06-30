#pragma once
#include <SFML/Graphics.hpp>
#include "Theme.hpp"

// ============================================================
//  Background.hpp
//  Paints the soft pink vertical gradient + faint decorative
//  X / O / heart watermarks used behind every screen, echoing
//  the reference menu design.
// ============================================================
namespace Background {

    inline void drawGradient(sf::RenderWindow& window) {
        sf::Vector2u s = window.getSize();
        sf::VertexArray gradient(sf::Quads, 4);
        gradient[0].position = { 0.f, 0.f };
        gradient[1].position = { static_cast<float>(s.x), 0.f };
        gradient[2].position = { static_cast<float>(s.x), static_cast<float>(s.y) };
        gradient[3].position = { 0.f, static_cast<float>(s.y) };

        gradient[0].color = Theme::BackgroundTop;
        gradient[1].color = Theme::BackgroundTop;
        gradient[2].color = Theme::BackgroundBottom;
        gradient[3].color = Theme::BackgroundBottom;

        window.draw(gradient);
    }

    // Draws a faint translucent "X" mark at the given position/size.
    inline void drawFaintX(sf::RenderWindow& window, sf::Vector2f pos, float size, float alpha = 28.f) {
        sf::Color c(255, 255, 255, static_cast<sf::Uint8>(alpha));
        sf::RectangleShape bar1(sf::Vector2f(size, size * 0.16f));
        bar1.setFillColor(c);
        bar1.setOrigin(size / 2.f, size * 0.08f);
        bar1.setPosition(pos);
        bar1.setRotation(45.f);

        sf::RectangleShape bar2 = bar1;
        bar2.setRotation(-45.f);

        window.draw(bar1);
        window.draw(bar2);
    }

    // Draws a faint translucent "O" mark (ring) at the given position/size.
    inline void drawFaintO(sf::RenderWindow& window, sf::Vector2f pos, float radius, float alpha = 28.f) {
        sf::CircleShape ring(radius);
        ring.setOrigin(radius, radius);
        ring.setPosition(pos);
        ring.setFillColor(sf::Color::Transparent);
        ring.setOutlineThickness(radius * 0.18f);
        ring.setOutlineColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(alpha)));
        window.draw(ring);
    }

    // Draws a small faint heart using two circles + a triangle-ish shape.
    inline void drawFaintHeart(sf::RenderWindow& window, sf::Vector2f pos, float size, float alpha = 60.f) {
        sf::Color c(255, 255, 255, static_cast<sf::Uint8>(alpha));
        float r = size * 0.28f;

        sf::CircleShape left(r);
        left.setFillColor(c);
        left.setOrigin(r, r);
        left.setPosition(pos.x - r * 0.95f, pos.y);

        sf::CircleShape right(r);
        right.setFillColor(c);
        right.setOrigin(r, r);
        right.setPosition(pos.x + r * 0.95f, pos.y);

        sf::ConvexShape tip(3);
        tip.setPoint(0, { pos.x - r * 1.85f, pos.y + r * 0.35f });
        tip.setPoint(1, { pos.x + r * 1.85f, pos.y + r * 0.35f });
        tip.setPoint(2, { pos.x,             pos.y + r * 2.05f });
        tip.setFillColor(c);

        window.draw(left);
        window.draw(right);
        window.draw(tip);
    }

    // Convenience: scatters a consistent, fixed set of decorative
    // motifs across the corners, matching the reference screenshot.
    inline void drawDecorations(sf::RenderWindow& window) {
        sf::Vector2u s = window.getSize();
        float w = static_cast<float>(s.x);
        float h = static_cast<float>(s.y);

        drawFaintHeart(window, { w * 0.06f, h * 0.10f }, 46.f, 70.f);
        drawFaintHeart(window, { w * 0.13f, h * 0.22f }, 30.f, 55.f);
        drawFaintHeart(window, { w * 0.05f, h * 0.86f }, 40.f, 60.f);

        drawFaintX(window, { w * 0.09f, h * 0.60f }, 60.f, 35.f);
        drawFaintX(window, { w * 0.86f, h * 0.08f }, 70.f, 40.f);
        drawFaintX(window, { w * 0.91f, h * 0.58f }, 50.f, 30.f);

        drawFaintO(window, { w * 0.93f, h * 0.28f }, 26.f, 45.f);
        drawFaintO(window, { w * 0.14f, h * 0.34f }, 20.f, 35.f);
        drawFaintO(window, { w * 0.88f, h * 0.80f }, 34.f, 40.f);
    }

} // namespace Background
