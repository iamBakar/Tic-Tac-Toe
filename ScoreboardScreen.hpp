#pragma once
#include <SFML/Graphics.hpp>
#include <sstream>
#include "Theme.hpp"
#include "RoundedRectangleShape.hpp"
#include "FontManager.hpp"
#include "Scoreboard.hpp"
#include "Button.hpp"
#include "AppState.hpp"

class ScoreboardScreen {
public:
    enum class Choice { None, PlayAgain, MainMenu, Quit };

    ScoreboardScreen(sf::RenderWindow& window, const Scoreboard& scoreboard, const std::string& lastResultMessage)
        : m_window(window), m_scoreboard(scoreboard)
    {
        layout(lastResultMessage);
    }

    Choice handleEvent(const sf::Event& event) {
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos(event.mouseButton.x, event.mouseButton.y);

            if (m_playAgainBtn.isClicked(mousePos)) return Choice::PlayAgain;
            if (m_mainMenuBtn.isClicked(mousePos))  return Choice::MainMenu;
            if (m_quitBtn.isClicked(mousePos))      return Choice::Quit;
        }
        return Choice::None;
    }

    void update() {
        sf::Vector2i mousePos = sf::Mouse::getPosition(m_window);
        m_playAgainBtn.update(mousePos);
        m_mainMenuBtn.update(mousePos);
        m_quitBtn.update(mousePos);
    }

    void draw() {
        m_window.draw(m_panelShadow);
        m_window.draw(m_panel);
        m_window.draw(m_titleText);
        m_window.draw(m_resultText);

        m_window.draw(m_divider);

        for (auto& row : m_scoreRows) m_window.draw(row);

        m_playAgainBtn.draw(m_window);
        m_mainMenuBtn.draw(m_window);
        m_quitBtn.draw(m_window);
    }

private:
    sf::RenderWindow& m_window;
    const Scoreboard& m_scoreboard;

    RoundedRectangleShape m_panel{ {0,0}, 0 };
    RoundedRectangleShape m_panelShadow{ {0,0}, 0 };
    sf::Text m_titleText;
    sf::Text m_resultText;
    sf::RectangleShape m_divider;
    sf::Text m_scoreRows[3];

    Button m_playAgainBtn{ FontManager::instance().bold(), "Play Again", {0,0}, {320.f, 64.f} };
    Button m_mainMenuBtn{ FontManager::instance().bold(), "Main Menu", {0,0}, {320.f, 64.f} };
    Button m_quitBtn{ FontManager::instance().bold(), "Quit", {0,0}, {320.f, 64.f} };

    void layout(const std::string& lastResultMessage) {
        sf::Vector2u s = m_window.getSize();
        float winW = static_cast<float>(s.x);
        float winH = static_cast<float>(s.y);

        float panelW = 620.f, panelH = 620.f;
        float panelX = (winW - panelW) / 2.f;
        float panelY = (winH - panelH) / 2.f;

        m_panelShadow.setSize({ panelW, panelH });
        m_panelShadow.setRadius(Theme::PANEL_RADIUS);
        m_panelShadow.setFillColor(Theme::ShadowColor);
        m_panelShadow.setPosition(panelX, panelY + 8.f);

        m_panel.setSize({ panelW, panelH });
        m_panel.setRadius(Theme::PANEL_RADIUS);
        m_panel.setFillColor(Theme::White);
        m_panel.setPosition(panelX, panelY);

        m_titleText.setFont(FontManager::instance().bold());
        m_titleText.setString("SCOREBOARD");
        m_titleText.setCharacterSize(50);
        m_titleText.setStyle(sf::Text::Bold);
        m_titleText.setFillColor(Theme::PrimaryPink);
        centerOn(m_titleText, panelX + panelW / 2.f, panelY + 95.f);

        m_resultText.setFont(FontManager::instance().regular());
        m_resultText.setString(lastResultMessage);
        m_resultText.setCharacterSize(22);
        m_resultText.setStyle(sf::Text::Bold);
        m_resultText.setFillColor(Theme::TextDark);
        centerOn(m_resultText, panelX + panelW / 2.f, panelY + 140.f);

        m_divider.setSize({ panelW - 100.f, 3.f });
        m_divider.setFillColor(Theme::PrimaryPinkLight);
        m_divider.setPosition(panelX + 50.f, panelY + 180.f);

        std::ostringstream l1, l2, l3;
        l1 << "Player X Wins:   " << m_scoreboard.xWins;
        l2 << "Player O Wins:   " << m_scoreboard.oWins;
        l3 << "Draws:           " << m_scoreboard.draws;
        std::string lines[3] = { l1.str(), l2.str(), l3.str() };

        for (int i = 0; i < 3; i++) {
            m_scoreRows[i].setFont(FontManager::instance().regular());
            m_scoreRows[i].setString(lines[i]);
            m_scoreRows[i].setCharacterSize(26);
            m_scoreRows[i].setStyle(sf::Text::Bold);
            m_scoreRows[i].setFillColor(Theme::TextDark);
            centerOn(m_scoreRows[i], panelX + panelW / 2.f, panelY + 225.f + i * 45.f);
        }

        float btnW = 320.f;
        float btnX = panelX + (panelW - btnW) / 2.f;
        m_playAgainBtn.setPosition({ btnX, panelY + 360.f });
        m_mainMenuBtn.setPosition({ btnX, panelY + 360.f + 76.f });
        m_quitBtn.setPosition({ btnX, panelY + 360.f + 152.f });
    }

    void centerOn(sf::Text& text, float x, float y) {
        sf::FloatRect tb = text.getLocalBounds();
        text.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
        text.setPosition(x, y);
    }
};
