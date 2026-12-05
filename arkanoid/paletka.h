#pragma once
#include <SFML/Graphics.hpp>

class Paletka {
private:
    float x;          
    float y;          
    float szerokosc;
    float wysokosc;
    float vx;         
    sf::RectangleShape shape;

public:
    Paletka(float sx, float sy, float sszer, float swys, float svx);
    void przesunLewo();
    void przesunPrawo();
    void ograniczRuch(float width);
    void draw(sf::RenderTarget& target);
    void setPosition(float nx, float ny);
    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};

inline Paletka::Paletka(float sx, float sy, float sszer, float swys, float svx) {
    x = sx;
    y = sy;
    szerokosc = sszer;
    wysokosc = swys;
    vx = svx;

    shape.setSize(sf::Vector2f(szerokosc, wysokosc));
    shape.setOrigin(sf::Vector2f(szerokosc / 2, wysokosc / 2));
    shape.setPosition(sf::Vector2f(x, y));
    shape.setFillColor(sf::Color::Cyan);
}

inline void Paletka::przesunLewo() {
    x = x - vx;
    shape.setPosition(sf::Vector2f(x, y));
}

inline void Paletka::przesunPrawo() {
    x = x + vx;
    shape.setPosition(sf::Vector2f(x, y));
}

inline void Paletka::ograniczRuch(float width) {
    float pol = szerokosc / 2;
    if (x - pol < 0) {
        x = pol;
    }
    if (x + pol > width) {
        x = width - pol;
    }
    shape.setPosition(sf::Vector2f(x, y));
}

inline void Paletka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

inline void Paletka::setPosition(float nx, float ny) {
    x = nx;
    y = ny;
    shape.setPosition(sf::Vector2f(x, y));
}