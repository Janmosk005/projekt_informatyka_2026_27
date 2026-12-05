#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"
#include "GameState.h"

class Game {
public:
    static constexpr float WIDTH = 640.f;
    static constexpr float HEIGHT = 480.f;

    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    void resetLevel();
    void saveGame();
    bool loadGame();
    bool isGameOver() const { return m_gameOver; }

private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_gameOver = false;
};