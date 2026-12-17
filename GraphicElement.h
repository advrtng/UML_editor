#pragma once

#include <SFML/Graphics.hpp>

class GraphicElement {
public:
    virtual void Draw(sf::RenderWindow& window) = 0;
    virtual ~GraphicElement() = default;
    virtual bool Contains(sf::Vector2f point) const = 0;
    virtual void SetPosition(sf::Vector2f position) = 0;
    virtual sf::Vector2f GetPosition() const = 0;

    virtual void SetSelected(bool selected) = 0;
    virtual sf::Vector2f GetSize() const = 0;
};