#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "AppState.hpp"
#include "Theme.hpp"
#include "Scoreboard.hpp"
#include "BackgroundImage.hpp"
#include "MainMenuScreen.hpp"
#include "DifficultyScreen.hpp"
#include "GameScreen.hpp"
#include "ScoreboardScreen.hpp"

class Application {
public:
    Application()
        : m_window(sf::VideoMode(Theme::WINDOW_WIDTH, Theme::WINDOW_HEIGHT),
            "Tic-Tac-Toe",
            sf::Style::Titlebar | sf::Style::Close),
        m_background(m_window)
    {
        m_window.setFramerateLimit(60);
        goToMainMenu();
    }

    void run() {
        while (m_window.isOpen()) {
            processEvents();
            update();
            render();
        }
    }

private:
    sf::RenderWindow m_window;
    BackgroundImage m_background;
    AppState m_state = AppState::MainMenu;

    std::unique_ptr<MainMenuScreen>    m_mainMenu;
    std::unique_ptr<DifficultyScreen>  m_difficultyScreen;
    std::unique_ptr<GameScreen>        m_gameScreen;
    std::unique_ptr<ScoreboardScreen>  m_scoreboardScreen;

    Scoreboard m_scoreboard;
    int m_selectedMode = 1;       // 1 = PvP, 2 = PvAI
    int m_selectedDifficulty = 3; // 1 = Easy, 2 = Medium, 3 = Hard
    std::string m_lastResultMessage;

    void goToMainMenu() {
        m_state = AppState::MainMenu;
        m_mainMenu = std::make_unique<MainMenuScreen>(m_window);
        m_difficultyScreen.reset();
        m_gameScreen.reset();
        m_scoreboardScreen.reset();
    }

    void goToDifficulty() {
        m_state = AppState::Difficulty;
        m_difficultyScreen = std::make_unique<DifficultyScreen>(m_window);
    }

    void goToGame() {
        m_state = AppState::Game;
        m_gameScreen = std::make_unique<GameScreen>(m_window, m_selectedMode, m_selectedDifficulty, m_scoreboard);
    }

    void goToScoreboard() {
        m_state = AppState::Scoreboard;
        m_scoreboardScreen = std::make_unique<ScoreboardScreen>(m_window, m_scoreboard, m_lastResultMessage);
    }

    void processEvents() {
        sf::Event event;
        while (m_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                m_window.close();
                continue;
            }

            switch (m_state) {
                case AppState::MainMenu: {
                    int choice = m_mainMenu->handleEvent(event);
                    if (choice == 1) {
                        m_selectedMode = 1;
                        goToGame();
                    } else if (choice == 2) {
                        m_selectedMode = 2;
                        goToDifficulty();
                    }
                    break;
                }
                case AppState::Difficulty: {
                    int diff = m_difficultyScreen->handleEvent(event);
                    if (diff >= 1 && diff <= 3) {
                        m_selectedDifficulty = diff;
                        goToGame();
                    }
                    break;
                }
                case AppState::Game: {
                    AppState next = AppState::Game;
                    m_gameScreen->handleEvent(event, next);
                    if (next == AppState::Scoreboard) {
                        m_lastResultMessage = m_gameScreen->getResultMessage();
                        goToScoreboard();
                    }
                    break;
                }
                case AppState::Scoreboard: {
                    auto choice = m_scoreboardScreen->handleEvent(event);
                    if (choice == ScoreboardScreen::Choice::PlayAgain) {
                        goToGame();
                    } else if (choice == ScoreboardScreen::Choice::MainMenu) {
                        goToMainMenu();
                    } else if (choice == ScoreboardScreen::Choice::Quit) {
                        m_window.close();
                    }
                    break;
                }
            }
        }
    }

    void update() {
        switch (m_state) {
            case AppState::MainMenu:   m_mainMenu->update(); break;
            case AppState::Difficulty: m_difficultyScreen->update(); break;
            case AppState::Game: {
                m_gameScreen->update();
                if (m_gameScreen->isRoundOver() && m_state == AppState::Game) {
                    // The AI may have just completed the round on its
                    // own turn; capture the result and move on.
                    m_lastResultMessage = m_gameScreen->getResultMessage();
                    goToScoreboard();
                }
                break;
            }
            case AppState::Scoreboard: m_scoreboardScreen->update(); break;
        }
    }

    void render() {
        m_window.clear(Theme::BackgroundTop);
        m_background.draw(m_window);
        switch (m_state) {
            case AppState::MainMenu:   m_mainMenu->draw(); break;
            case AppState::Difficulty: m_difficultyScreen->draw(); break;
            case AppState::Game:       m_gameScreen->draw(); break;
            case AppState::Scoreboard: m_scoreboardScreen->draw(); break;
        }
        m_window.display();
    }

};
