#pragma once
#include <SFML/Graphics.hpp>
#include "Theme.hpp"
#include "RoundedRectangleShape.hpp"
#include "FontManager.hpp"
#include "Button.hpp"

class MainMenuScreen {
public:
    explicit MainMenuScreen(sf::RenderWindow& window) : m_window(window) {
        layout();
    }

    int handleEvent(const sf::Event& event) {
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos(event.mouseButton.x, event.mouseButton.y);
            if (m_pvpBtn.isClicked(mousePos)) return 1;
            if (m_pvaBtn.isClicked(mousePos)) return 2;
        }
        return 0;
    }

    void update() {
        sf::Vector2i mousePos = sf::Mouse::getPosition(m_window);
        m_pvpBtn.update(mousePos);
        m_pvaBtn.update(mousePos);
    }

    void draw() {
        m_window.draw(m_titleText);
        m_window.draw(m_subtitleText);
        m_pvpBtn.draw(m_window);
        m_pvaBtn.draw(m_window);
        m_window.draw(m_footerText);
    }

private:
    sf::RenderWindow& m_window;
    sf::Text m_titleText;
    sf::Text m_subtitleText;
    sf::Text m_footerText;

    Button m_pvpBtn{ FontManager::instance().bold(), "1. Play Player vs Player", {0,0}, {700.f, 90.f}, 26 };
    Button m_pvaBtn{ FontManager::instance().bold(), "2. Player vs AI", {0,0}, {700.f, 90.f}, 26 };

    void layout() {
        sf::Vector2u s = m_window.getSize();
        float winW = static_cast<float>(s.x);

        m_titleText.setFont(FontManager::instance().bold());
        m_titleText.setString("TIC-TAC-TOE!");
        m_titleText.setCharacterSize(95);
        m_titleText.setStyle(sf::Text::Bold);
        m_titleText.setFillColor(Theme::White);
        m_titleText.setOutlineColor(Theme::PrimaryPink);
        m_titleText.setOutlineThickness(4.f);
        centerOn(m_titleText, winW / 2.f, 110.f);

        m_subtitleText.setFont(FontManager::instance().bold());
        m_subtitleText.setString("CHOOSE YOUR GAME MODE:");
        m_subtitleText.setCharacterSize(46);
        m_subtitleText.setStyle(sf::Text::Bold);
        m_subtitleText.setFillColor(Theme::White);
        centerOn(m_subtitleText, winW / 2.f, 220.f);

        m_pvpBtn.setPosition({ (winW - 700.f) / 2.f, 290.f });
        m_pvaBtn.setPosition({ (winW - 700.f) / 2.f, 410.f });

        m_footerText.setFont(FontManager::instance().bold());
        m_footerText.setString("Let's Play!");
        m_footerText.setCharacterSize(28);
        m_footerText.setFillColor(Theme::White);
        centerOn(m_footerText, winW / 2.f, 560.f);
    }

    void centerOn(sf::Text& text, float x, float y) {
        sf::FloatRect tb = text.getLocalBounds();
        text.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
        text.setPosition(x, y);
    }
};
