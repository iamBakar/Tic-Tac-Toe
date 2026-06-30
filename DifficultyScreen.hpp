#pragma once
#include <SFML/Graphics.hpp>
#include "Theme.hpp"
#include "FontManager.hpp"
#include "Button.hpp"

class DifficultyScreen {
public:
    explicit DifficultyScreen(sf::RenderWindow& window) : m_window(window) {
        layout();
    }
    int handleEvent(const sf::Event& event) {
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos(event.mouseButton.x, event.mouseButton.y);
            if (m_easyBtn.isClicked(mousePos))   return 1;
            if (m_mediumBtn.isClicked(mousePos)) return 2;
            if (m_hardBtn.isClicked(mousePos))   return 3;
        }
        return 0;
    }

    void update() {
        sf::Vector2i mousePos = sf::Mouse::getPosition(m_window);
        m_easyBtn.update(mousePos);
        m_mediumBtn.update(mousePos);
        m_hardBtn.update(mousePos);
    }

    void draw() {
        m_window.draw(m_titleText);
        m_easyBtn.draw(m_window);
        m_mediumBtn.draw(m_window);
        m_hardBtn.draw(m_window);
    }

private:
    sf::RenderWindow& m_window;
    sf::Text m_titleText;

    Button m_easyBtn{   FontManager::instance().bold(), "1. Easy",   {0,0}, {500.f, 80.f}, 28 };
    Button m_mediumBtn{ FontManager::instance().bold(), "2. Medium", {0,0}, {500.f, 80.f}, 28 };
    Button m_hardBtn{   FontManager::instance().bold(), "3. Hard",   {0,0}, {500.f, 80.f}, 28 };

    void layout() {
        sf::Vector2u s = m_window.getSize();
        float winW = static_cast<float>(s.x);

        m_titleText.setFont(FontManager::instance().bold());
        m_titleText.setString("SELECT DIFFICULTY");
        m_titleText.setCharacterSize(80);
        m_titleText.setStyle(sf::Text::Bold);
        m_titleText.setFillColor(Theme::White);
        m_titleText.setOutlineColor(Theme::PrimaryPink);
        m_titleText.setOutlineThickness(3.f);
        sf::FloatRect tb = m_titleText.getLocalBounds();
        m_titleText.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
        m_titleText.setPosition(winW / 2.f, 160.f);

        m_easyBtn.setPosition({ (winW - 500.f) / 2.f, 280.f });
        m_mediumBtn.setPosition({ (winW - 500.f) / 2.f, 380.f });
        m_hardBtn.setPosition({ (winW - 500.f) / 2.f, 480.f });
    }
};
