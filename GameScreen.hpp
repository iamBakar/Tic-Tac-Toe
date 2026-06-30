#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <cmath>
#include "TicTacToe.hpp"
#include "AI.hpp"
#include "Scoreboard.hpp"
#include "Theme.hpp"
#include "RoundedRectangleShape.hpp"
#include "FontManager.hpp"
#include "AppState.hpp"

class GameScreen {
public:
    GameScreen(sf::RenderWindow& window, int mode, int difficulty, Scoreboard& scoreboard)
        : m_window(window), m_mode(mode), m_difficulty(difficulty), m_scoreboard(scoreboard)
    {
        m_game.reset();
        layoutBoard();
        buildStatusText();
    }

    bool handleEvent(const sf::Event& event, AppState& nextState) {
        if (m_roundOver) return true;

        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {

            if (m_mode == 2 && m_game.currentPlayer == 'O') return true;

            sf::Vector2i mousePos(event.mouseButton.x, event.mouseButton.y);
            int row, col;
            if (cellAtPoint(mousePos, row, col)) {
                if (m_game.makeMove(row, col)) {
                    onMovePlayed(nextState);
                }
            }
        }
        return true;
    }

    void update() {
        // ✅ Hover + cute effect
        sf::Vector2i mouse = sf::Mouse::getPosition(m_window);

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (m_cells[i][j].getGlobalBounds().contains((sf::Vector2f)mouse)) {
                    m_cells[i][j].setFillColor(Theme::PrimaryPinkLight);
                    m_cells[i][j].setScale(1.05f, 1.05f);
                }
                else {
                    m_cells[i][j].setFillColor(Theme::BoardCellIdle);
                    m_cells[i][j].setScale(1.f, 1.f);
                }
            }
        }

        // AI
        if (!m_roundOver && m_mode == 2 && m_game.currentPlayer == 'O') {
            AppState dummy = AppState::Game;
            AI::makeAIMove(m_game, m_difficulty);
            onMovePlayed(dummy);
        }
    }

    void draw() {
        m_window.draw(m_headerPanel);
        m_window.draw(m_titleText);
        m_window.draw(m_turnBadge);
        m_window.draw(m_turnText);

        m_window.draw(m_boardPanelShadow);
        m_window.draw(m_boardPanel);

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                m_window.draw(m_cells[i][j]);

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) {
                char c = m_game.getCell(i, j);
                if (c == 'X') drawX(i, j);
                else if (c == 'O') drawO(i, j);
            }

        if (m_roundOver) {
            drawWinLine();
            m_window.draw(m_statusPanel);
            m_window.draw(m_statusText);
        }
    }

    bool isRoundOver() const { return m_roundOver; }
    const std::string& getResultMessage() const { return m_resultMessage; }

private:
    sf::RenderWindow& m_window;
    int m_mode;
    int m_difficulty;
    Scoreboard& m_scoreboard;
    TicTacToe m_game;

    bool m_roundOver = false;

    sf::RectangleShape m_headerPanel;
    sf::Text m_titleText;
    RoundedRectangleShape m_turnBadge{ {0,0}, 0 };
    sf::Text m_turnText;

    RoundedRectangleShape m_boardPanel{ {0,0}, 0 };
    RoundedRectangleShape m_boardPanelShadow{ {0,0}, 0 };
    RoundedRectangleShape m_cells[3][3];

    RoundedRectangleShape m_statusPanel{ {0,0}, 0 };
    sf::Text m_statusText;
    std::string m_resultMessage;

    float m_boardLeft = 0.f, m_boardTop = 0.f, m_cellSize = 0.f;
    float m_gap = 16.f;

    // ---------------- Layout ----------------

    void layoutBoard() {
        sf::Vector2u s = m_window.getSize();
        float winW = (float)s.x;

        m_headerPanel.setSize({ winW, 130.f });
        m_headerPanel.setFillColor(Theme::White);

        m_titleText.setFont(FontManager::instance().bold());
        m_titleText.setString("TIC-TAC-TOE");
        m_titleText.setCharacterSize(50);
        m_titleText.setFillColor(Theme::PrimaryPink);
        m_titleText.setPosition(50.f, 38.f);

        m_turnBadge.setSize({ 260.f, 56.f });
        m_turnBadge.setRadius(28.f);
        m_turnBadge.setFillColor(Theme::PrimaryPinkLight);
        m_turnBadge.setOutlineColor(Theme::PrimaryPink);
        m_turnBadge.setOutlineThickness(3.f);
        m_turnBadge.setPosition(winW - 310.f, 37.f);

        m_turnText.setFont(FontManager::instance().regular());
        m_turnText.setCharacterSize(22);
        m_turnText.setFillColor(Theme::TextDark);
        m_turnText.setStyle(sf::Text::Bold);

        float panelSize = Theme::BOARD_SIZE + 60.f;
        m_boardLeft = (winW - panelSize) / 2.f;
        m_boardTop = 170.f;

        m_boardPanelShadow.setSize({ panelSize, panelSize });
        m_boardPanelShadow.setRadius(Theme::PANEL_RADIUS);
        m_boardPanelShadow.setFillColor(sf::Color(0, 0, 0, 50));
        m_boardPanelShadow.setPosition(m_boardLeft, m_boardTop + 15.f);

        m_boardPanel.setSize({ panelSize, panelSize });
        m_boardPanel.setRadius(Theme::PANEL_RADIUS);
        m_boardPanel.setFillColor(Theme::White);
        m_boardPanel.setPosition(m_boardLeft, m_boardTop);

        m_cellSize = (Theme::BOARD_SIZE - 2 * m_gap) / 3.f;

        float startX = m_boardLeft + 30.f;
        float startY = m_boardTop + 30.f;

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) {
                float x = startX + j * (m_cellSize + m_gap);
                float y = startY + i * (m_cellSize + m_gap);

                m_cells[i][j].setSize({ m_cellSize, m_cellSize });
                m_cells[i][j].setRadius(28.f);
                m_cells[i][j].setFillColor(Theme::BoardCellIdle);
                m_cells[i][j].setOutlineThickness(2.5f);
                m_cells[i][j].setOutlineColor(Theme::PrimaryPinkLight);
                m_cells[i][j].setPosition(x, y);
            }

        m_boardLeft = startX;
        m_boardTop = startY;

        // ✅ status panel (restored)
        m_statusPanel.setSize({ 480.f, 90.f });
        m_statusPanel.setRadius(26.f);
        m_statusPanel.setFillColor(Theme::White);
        m_statusPanel.setOutlineColor(Theme::PrimaryPink);
        m_statusPanel.setOutlineThickness(4.f);
        m_statusPanel.setPosition((winW - 480.f) / 2.f, m_boardTop + Theme::BOARD_SIZE / 2.f - 100.f);

        m_statusText.setFont(FontManager::instance().bold());
        m_statusText.setCharacterSize(28);
        m_statusText.setStyle(sf::Text::Bold);
    }

    void buildStatusText() {
        updateTurnBadge();
    }

    void updateTurnBadge() {
        std::string label = "Player " + std::string(1, m_game.currentPlayer) + "'s Turn";
        m_turnText.setString(label);

        sf::FloatRect tb = m_turnText.getLocalBounds();
        m_turnText.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);

        sf::Vector2f pos = m_turnBadge.getPosition();
        sf::Vector2f size = m_turnBadge.getSize();
        m_turnText.setPosition(pos.x + size.x / 2.f, pos.y + size.y / 2.f);
    }

    bool cellAtPoint(sf::Vector2i m, int& r, int& c) const {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (m_cells[i][j].getGlobalBounds().contains((sf::Vector2f)m)) {
                    r = i; c = j;
                    return true;
                }
        return false;
    }

    void onMovePlayed(AppState& nextState) {
        char p = m_game.currentPlayer;

        if (m_game.checkWin(p)) {
            m_roundOver = true;
            m_scoreboard.recordWin(p);

            std::string msg = (m_mode == 2 && p == 'O')
                ? "AI wins!"
                : ("Player " + std::string(1, p) + " wins!");

            setStatus(msg, Theme::WinColor);
            nextState = AppState::Scoreboard;
            return;
        }

        if (m_game.isDraw()) {
            m_roundOver = true;
            m_scoreboard.recordDraw();
            setStatus("It's a draw!", Theme::DrawColor);
            nextState = AppState::Scoreboard;
            return;
        }

        m_game.switchPlayer();
        updateTurnBadge();
    }

    void setStatus(const std::string& text, sf::Color color) {
        m_resultMessage = text;
        m_statusText.setString(text);
        m_statusText.setFillColor(color);

        sf::FloatRect tb = m_statusText.getLocalBounds();
        m_statusText.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);

        sf::Vector2f p = m_statusPanel.getPosition();
        sf::Vector2f sz = m_statusPanel.getSize();
        m_statusText.setPosition(p.x + sz.x / 2.f, p.y + sz.y / 2.f);
    }

    // ---------------- DRAW X ----------------
    void drawX(int r, int c) {
        sf::Vector2f pos = m_cells[r][c].getPosition();

        float pad = m_cellSize * 0.26f;
        float thickness = m_cellSize * 0.11f;
        float len = m_cellSize - pad * 2;

        sf::RectangleShape b1({ len * 1.4f, thickness });
        b1.setFillColor(Theme::MarkX);
        b1.setOrigin(b1.getSize().x / 2, b1.getSize().y / 2);
        b1.setPosition(pos.x + m_cellSize / 2, pos.y + m_cellSize / 2);
        b1.setRotation(45);

        sf::RectangleShape b2 = b1;
        b2.setRotation(-45);

        m_window.draw(b1);
        m_window.draw(b2);
    }

    // ---------------- DRAW O ----------------
    void drawO(int r, int c) {
        sf::Vector2f pos = m_cells[r][c].getPosition();

        float pad = m_cellSize * 0.26f;
        float thickness = m_cellSize * 0.11f;
        float radius = (m_cellSize - pad * 2) / 2.f;

        sf::CircleShape ring(radius, 80);
        ring.setOrigin(radius, radius);
        ring.setPosition(pos.x + m_cellSize / 2, pos.y + m_cellSize / 2);

        ring.setFillColor(sf::Color::Transparent);
        ring.setOutlineThickness(thickness);
        ring.setOutlineColor(Theme::MarkO);

        m_window.draw(ring);
    }

    void drawWinLine() {
        auto line = m_game.getWinningLine();
        if (line[0] < 0) return;

        sf::Vector2f p1 = m_cells[line[0]][line[1]].getPosition();
        sf::Vector2f p2 = m_cells[line[2]][line[3]].getPosition();

        p1 += { m_cellSize / 2, m_cellSize / 2 };
        p2 += { m_cellSize / 2, m_cellSize / 2 };

        sf::Vector2f dir = p2 - p1;
        float length = std::sqrt(dir.x * dir.x + dir.y * dir.y);

        sf::RectangleShape strike({ length, 10.f });
        strike.setFillColor(Theme::WinHighlight);
        strike.setOrigin(length / 2, 5);
        strike.setPosition((p1 + p2) / 2.f);

        float angle = std::atan2(dir.y, dir.x) * 180.f / 3.14159f;
        strike.setRotation(angle);

        m_window.draw(strike);
    }
};