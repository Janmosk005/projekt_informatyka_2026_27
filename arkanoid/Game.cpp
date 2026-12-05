#include "Game.h"
#include <iostream>
#include <algorithm>
#include <cmath>

Game::Game()
    : m_window(sf::VideoMode({static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT)}), "Arkanoid"),
      m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 300.f, 4.f, 3.f, 8.f)
{
    m_window.setFramerateLimit(60);

    if (!m_font.openFromFile("arial.ttf"))
        std::cout << "Nie znaleziono czcionki arial.ttf!" << std::endl;

    resetLevel();
}

void Game::resetLevel() {
    std::cout << "R1: start resetLevel" << std::endl;
    m_paletka = Paletka(320.f, 440.f, 100.f, 20.f, 8.f);
    std::cout << "R2: paletka" << std::endl;
    m_pilka = Pilka(320.f, 300.f, 4.f, 3.f, 8.f);
    std::cout << "R3: pilka" << std::endl;
    m_bloki.clear();
    std::cout << "R4: bloki wyczyszczone" << std::endl;

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    m_bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);
    std::cout << "R5: reserve" << std::endl;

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
    m_krok = 0;
    std::cout << "Blokow: " << m_bloki.size() << std::endl;
}

void Game::run() {
    while (m_window.isOpen()) {
        sf::Time dt = m_deltaClock.restart();
        processEvents();

        if (m_state == AppState::Exiting) {
            m_window.close();
            break;
        }

        update(dt);
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (m_state == AppState::Menu)
                handleMenuKey(key->code);
            else if (m_state == AppState::Playing)
                handleGameKey(key->code);
        }
    }
}

void Game::handleMenuKey(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Key::Up) {
        m_menuIndex = (m_menuIndex + MAX_LICZBA_POZIOMOW - 1) % MAX_LICZBA_POZIOMOW;
    }
    else if (key == sf::Keyboard::Key::Down) {
        m_menuIndex = (m_menuIndex + 1) % MAX_LICZBA_POZIOMOW;
    }
    else if (key == sf::Keyboard::Key::Enter) {
        switch (m_menuIndex) {
        case 0:                                   // Nowa gra
            resetLevel();
            m_state = AppState::Playing;
            break;
        case 1:                                   // Wczytaj gre
            if (loadGame())
                m_state = AppState::Playing;
            break;
        case 2:                                   // Wyjscie
            m_state = AppState::Exiting;
            break;
        }
    }
}

void Game::handleGameKey(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Key::Escape)
        m_state = AppState::Menu;
    else if (key == sf::Keyboard::Key::F5)
        saveGame();
}

void Game::update(sf::Time dt) {
    if (m_state != AppState::Playing)
        return;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.przesunLewo();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.przesunPrawo();
    }
    m_paletka.ograniczRuch(WIDTH);

    float staryVx = m_pilka.getVx();
    float staryVy = m_pilka.getVy();

    m_pilka.przesun();
    bool k = m_pilka.kolizjaSciana(WIDTH, HEIGHT);

    if (k) {
        if (m_pilka.getVx() != staryVx) std::cout << "HIT X-WALL\n";
        if (m_pilka.getVy() != staryVy) std::cout << "HIT Y-WALL\n";
    }

    if (m_pilka.kolizjaPaletka(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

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

            std::cout << "HIT BLOCK\n";
            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
                       [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end());

    if (m_pilka.getY() - m_pilka.getR() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_state = AppState::Menu;     // po przegranej wracamy do menu
    }

    m_krok++;
    if (m_krok % 30 == 0) {
        std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy()
                  << " bloki=" << m_bloki.size() << std::endl;
    }
}

void Game::render() {
    m_window.clear(sf::Color(20, 20, 30));

    if (m_state == AppState::Menu) {
        renderMenu();
    }
    else if (m_state == AppState::Playing) {
        m_paletka.draw(m_window);
        m_pilka.draw(m_window);
        for (auto& blok : m_bloki) {
            blok.draw(m_window);
        }
    }

    m_window.display();
}

void Game::renderMenu() {
    const std::string nazwy[MAX_LICZBA_POZIOMOW] = {
        "Nowa gra", "Wczytaj gre", "Wyjscie"
    };

    for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
        sf::Text tekst(m_font, nazwy[i], 30);
        tekst.setPosition(sf::Vector2f(WIDTH / 2.f - 80.f, HEIGHT / 3.f + i * 60.f));
        tekst.setFillColor(i == m_menuIndex ? sf::Color::Yellow : sf::Color::White);
        m_window.draw(tekst);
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
    std::cout << "Gra wczytana!" << std::endl;
    return true;
}