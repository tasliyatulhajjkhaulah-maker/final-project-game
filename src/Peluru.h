#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

using namespace std;

class Peluru {
public:
    sf::CircleShape shape;
    sf::Vector2f velocity;
    int jumlahPantulan;

    Peluru(sf::Vector2f startPos, sf::Vector2f dir, float speed)
        : jumlahPantulan(0)
    {
        shape.setRadius(5.f);
        shape.setFillColor(sf::Color::Yellow);
        shape.setOrigin({5.f, 5.f});
        shape.setPosition(startPos);
        velocity = dir * speed;
    }

    void update(const std::vector<sf::RectangleShape>& dindingList) {
        shape.move(velocity);

        for (const auto& dinding : dindingList) {
            sf::FloatRect bulletBounds = shape.getGlobalBounds();
            sf::FloatRect wallBounds = dinding.getGlobalBounds();

            auto overlap = bulletBounds.findIntersection(wallBounds);
            if (!overlap.has_value()) continue;

            float overlapX = overlap->size.x;
            float overlapY = overlap->size.y;

            shape.move(-velocity);

            if (overlapX < overlapY) {
                velocity.x *= -1.f;
            } else {
                velocity.y *= -1.f;
            }

            jumlahPantulan++;
            shape.move(velocity); 

            break; 
        }
    }

    bool shouldDespawn(int maxPantulan = 8) const {
        return jumlahPantulan > maxPantulan;
    }
};
