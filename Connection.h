
#pragma once
#include "GraphicElement.h"

enum class ConnectionType {
    Association,
    DirectedAssociation,
    Inheritance,
    Realization,
    Aggregation,
    Composition
};

class Connection : public GraphicElement {
private:
    GraphicElement* startElement;
    GraphicElement* endElement;

    ConnectionType type;

    sf::Color lineColor = sf::Color::Black;
    sf::Vector2f offset{ 0.f, 0.f };

    sf::Vector2f GetCenter(GraphicElement* element) const;

public:
    GraphicElement* GetStartElement() const;
    GraphicElement* GetEndElement() const;
    ConnectionType GetConnectionType() const;

    Connection(
        GraphicElement* start,
        GraphicElement* end,
        ConnectionType type
    );

    void Draw(sf::RenderWindow& window) override;
    bool Contains(sf::Vector2f point) const override;

    void SetPosition(sf::Vector2f position) override;
    sf::Vector2f GetPosition() const override;
    sf::Vector2f GetSize() const override;

    void SetSelected(bool selected) override;
    bool ConnectsTo(GraphicElement* element) const;
};

