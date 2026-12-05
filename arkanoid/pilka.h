#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include "paletka.h"

class Pilka {
private:
    float x;
    float y;
    float vx;
    float vy;
    float r;
    sf::CircleShape shape;

public:
    Pilka(float sx, float sy, float svx, float svy, float sr);
    void przesun();
    void odbijX();
    void odbijY();
    bool kolizjaSciana(float width, float height);
    bool kolizjaPaletka(const Paletka& p);
    void draw(sf::RenderTarget& target);
    void reset(sf::Vector2f pos, sf::Vector2f vel);
    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getR() const { return r; }
};

inline Pilka::Pilka(float sx, float sy, float svx, float svy, float sr) {
    x = sx;
    y = sy;
    vx = svx;
    vy = svy;
    r = sr;

    shape.setRadius(r);
    shape.setOrigin(sf::Vector2f(r, r));
    shape.setPosition(sf::Vector2f(x, y));
    shape.setFillColor(sf::Color::White);
}

inline void Pilka::przesun() {
    x = x + vx;
    y = y + vy;
    shape.setPosition(sf::Vector2f(x, y));
}

inline void Pilka::odbijX() {
    vx = -vx;
}

inline void Pilka::odbijY() {
    vy = -vy;
}

inline bool Pilka::kolizjaSciana(float width, float height) {
    bool k = false;

    if (x - r <= 0) {
        odbijX();
        x = r;
        k = true;
    }
    if (x + r >= width) {
        odbijX();
        x = width - r;
        k = true;
    }
    if (y - r <= 0) {
        odbijY();
        y = r;
        k = true;
    }
    shape.setPosition(sf::Vector2f(x, y));
    return k;
}

inline bool Pilka::kolizjaPaletka(const Paletka& p) {
    float gora = p.getY() - p.getWysokosc() / 2;

    bool poziomo = (x >= p.getX() - p.getSzerokosc() / 2) &&
                   (x <= p.getX() + p.getSzerokosc() / 2);
    bool pionowo = (y + r >= gora) && (y - r < gora);

    if (poziomo && pionowo) {
        vy = -std::abs(vy);
        y = gora - r;
        shape.setPosition(sf::Vector2f(x, y));
        return true;
    }
    return false;
}

inline void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

inline void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel) {
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition(sf::Vector2f(x, y));
}
