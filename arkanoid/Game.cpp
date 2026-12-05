#include "Game.h"
#include <iostream>
#include <algorithm>
#include <cmath>

Game::Game()
    : m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 300.f, 4.f, 3.f, 8.f)
{
    resetLevel();
}

void Game::resetLevel() {
    m_paletka = Paletka(320.f, 440.f, 100.f, 20.f, 8.f);
    m_pilka = Pilka(320.f, 300.f, 4.f, 3.f, 8.f);
    m_bloki.clear();
    m_gameOver = false;

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    m_bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(sf::Vector2f(posX, posY),
                                 sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                                 L);
        }
    }
}

void Game::update(sf::Time dt) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.przesunLewo();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.przesunPrawo();
    }
    m_paletka.ograniczRuch(WIDTH);

    m_pilka.przesun();
    m_pilka.kolizjaSciana(WIDTH, HEIGHT);
    m_pilka.kolizjaPaletka(m_paletka);

    for (auto& blok : m_bloki) {
        if (blok.isDestroyed())
            continue;

        sf::FloatRect b = blok.getGlobalBounds();

        float najblizszyX = std::max(b.position.x, std::min(m_pilka.getX(), b.position.x + b.size.x));
        float najblizszyY = std::max(b.position.y, std::min(m_pilka.getY(), b.position.y + b.size.y));

        float dx = m_pilka.getX() - najblizszyX;
        float dy = m_pilka.getY() - najblizszyY;

        if (dx * dx + dy * dy <= m_pilka.getR() * m_pilka.getR()) {
            blok.trafienie();

            if (m_pilka.getX() >= b.position.x && m_pilka.getX() <= b.position.x + b.size.x)
                m_pilka.odbijY();
            else
                m_pilka.odbijX();

            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
                       [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end());

    if (m_pilka.getY() - m_pilka.getR() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY" << std::endl;
        m_gameOver = true;
    }
}

void Game::render(sf::RenderTarget& target) {
    m_paletka.draw(target);
    m_pilka.draw(target);
    for (auto& blok : m_bloki) {
        blok.draw(target);
    }
}

void Game::saveGame() {
    GameState state;
    state.capture(m_paletka, m_pilka, m_bloki);
    if (state.saveToFile("zapis.txt"))
        std::cout << "Gra zapisana!" << std::endl;
    else
        std::cout << "Blad zapisu!" << std::endl;
}

bool Game::loadGame() {
    GameState state;
    if (!state.loadFromFile("zapis.txt")) {
        std::cout << "Nie udalo sie wczytac zapisu!" << std::endl;
        return false;
    }
    state.apply(m_paletka, m_pilka, m_bloki);
    m_gameOver = false;
    std::cout << "Gra wczytana!" << std::endl;
    return true;
}