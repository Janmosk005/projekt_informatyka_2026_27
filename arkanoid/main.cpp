#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Menu.h"

enum class AppState { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned>(Game::WIDTH),
                                           static_cast<unsigned>(Game::HEIGHT)}),
                            "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
    AppState currentState = AppState::Menu;
    sf::Clock clock;

    while (window.isOpen())
    {
        sf::Time dt = clock.restart();

        // obsluga zdarzen
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == AppState::Menu)
                {
                    if (key->code == sf::Keyboard::Key::Up)
                        menu.moveUp();
                    else if (key->code == sf::Keyboard::Key::Down)
                        menu.moveDown();
                    else if (key->code == sf::Keyboard::Key::Enter)
                    {
                        switch (menu.getSelectedItem())
                        {
                        case 0:                       // Nowa gra
                            game.resetLevel();
                            currentState = AppState::Playing;
                            break;
                        case 1:                       // Wczytaj gre
                            if (game.loadGame())
                                currentState = AppState::Playing;
                            break;
                        case 2:                       // Wyniki
                            currentState = AppState::Scores;
                            break;
                        case 3:                       // Wyjscie
                            currentState = AppState::Exiting;
                            break;
                        }
                    }
                }
                else if (currentState == AppState::Playing)
                {
                    if (key->code == sf::Keyboard::Key::Escape)
                        currentState = AppState::Menu;
                    else if (key->code == sf::Keyboard::Key::F5)
                        game.saveGame();
                }
                else if (currentState == AppState::Scores)
                {
                    if (key->code == sf::Keyboard::Key::Escape)
                        currentState = AppState::Menu;
                }
            }
        }

        if (currentState == AppState::Exiting)
        {
            window.close();
            break;
        }

        // logika
        if (currentState == AppState::Playing)
        {
            game.update(dt);
            if (game.isGameOver())
                currentState = AppState::Menu;
        }

        // rysowanie
        window.clear(sf::Color(20, 20, 30));
        if (currentState == AppState::Menu)
            menu.draw(window);
        else if (currentState == AppState::Playing)
            game.render(window);
        else if (currentState == AppState::Scores)
            menu.drawScores(window);
        window.display();
    }

    return 0;
}