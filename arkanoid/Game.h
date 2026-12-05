#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"
#include "GameState.h"

class Game {
private:
    enum class AppState { Menu, Playing, Scores, Exiting };

    static constexpr float WIDTH = 640.f;
    static constexpr float HEIGHT = 480.f;
    static constexpr int MAX_LICZBA_POZIOMOW = 3;

    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    sf::Font m_font;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    AppState m_state = AppState::Menu;
    int m_menuIndex = 0;
    int m_krok = 0;

    void processEvents();
    void handleMenuKey(sf::Keyboard::Key key);
    void handleGameKey(sf::Keyboard::Key key);
    void update(sf::Time dt);
    void render();
    void renderMenu();
    void resetLevel();
    void saveGame();
    bool loadGame();

public:
    Game();
    void run();
};