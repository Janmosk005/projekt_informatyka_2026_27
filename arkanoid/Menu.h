#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>

class Menu
{
public:
    static const int MAX_LICZBA_POZIOMOW = 4;

private:
    sf::Font m_font;
    std::vector<sf::Text> m_items;
    int m_selected = 0;
    float m_width;
    float m_height;

public:
    Menu(float width, float height) : m_width(width), m_height(height)
    {
        if (!m_font.openFromFile("arial.ttf"))
            std::cout << "Nie znaleziono czcionki!" << std::endl;

        const std::string nazwy[MAX_LICZBA_POZIOMOW] = {
            "Nowa gra", "Wczytaj gre", "Wyniki", "Wyjscie"
        };

        m_items.reserve(MAX_LICZBA_POZIOMOW);
        for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
            m_items.emplace_back(m_font, nazwy[i], 30);
            m_items[i].setPosition({m_width / 2.f - 80.f,
                                    m_height / 3.f + i * 60.f});
        }
    }

    void moveUp()
    {
        m_selected = (m_selected + MAX_LICZBA_POZIOMOW - 1) % MAX_LICZBA_POZIOMOW;
    }

    void moveDown()
    {
        m_selected = (m_selected + 1) % MAX_LICZBA_POZIOMOW;
    }

    int getSelectedItem() const { return m_selected; }

    void draw(sf::RenderTarget& target)
    {
        for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
            m_items[i].setFillColor(i == m_selected ? sf::Color::Yellow : sf::Color::White);
            target.draw(m_items[i]);
        }
    }

    // prosty ekran "Wyniki"
    void drawScores(sf::RenderTarget& target)
    {
        sf::Text t(m_font, "Wyniki: brak (ESC - powrot)", 28);
        t.setPosition({m_width / 2.f - 200.f, m_height / 2.f});
        t.setFillColor(sf::Color::White);
        target.draw(t);
    }
};