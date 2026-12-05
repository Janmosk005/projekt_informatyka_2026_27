#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <fstream>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState
{
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    void capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones)
    {
        paddlePosition = sf::Vector2f(p.getX(), p.getY());
        ballPosition = sf::Vector2f(b.getX(), b.getY());
        ballVelocity = sf::Vector2f(b.getVx(), b.getVy());

        blocks.clear();
        for (const auto& s : stones) {
            blocks.push_back({s.getPosition().x, s.getPosition().y, s.getHP()});
        }
    }

    bool saveToFile(const std::string& filename) const
    {
        std::ofstream file(filename);
        if (!file.is_open())
            return false;

        file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
        file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
             << ballVelocity.x << " " << ballVelocity.y << "\n";
        file << "BLOCKS_COUNT " << blocks.size() << "\n";

        for (const auto& block : blocks) {
            file << block.x << " " << block.y << " " << block.hp << "\n";
        }

        file.close();
        return true;
    }

    bool loadFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        if (!file.is_open())
            return false;

        std::string label;
        sf::Vector2f pPos, bPos, bVel;

        if (!(file >> label >> pPos.x >> pPos.y) || label != "PADDLE")
            return false;
        if (!(file >> label >> bPos.x >> bPos.y >> bVel.x >> bVel.y) || label != "BALL")
            return false;

        int blocksCount = 0;
        if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT")
            return false;

        std::vector<BlockData> loaded;
        for (int i = 0; i < blocksCount; ++i) {
            float x, y;
            int hp;
            if (!(file >> x >> y >> hp))
                return false;
            loaded.push_back({x, y, hp});
        }
        file.close();

        // nadpisujemy stan dopiero, gdy caly plik jest poprawny
        paddlePosition = pPos;
        ballPosition = bPos;
        ballVelocity = bVel;
        blocks = loaded;
        return true;
    }

    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones) const
    {
        p.setPosition(paddlePosition.x, paddlePosition.y);
        b.reset(ballPosition, ballVelocity);

        // rozmiar bloku: z istniejacego bloku, a gdy brak, wartosc domyslna
        sf::Vector2f size(105.f, 25.f);
        if (!stones.empty())
            size = stones[0].getSize();

        stones.clear();
        for (const auto& data : blocks) {
            stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
        }
    }
};