
#include "Connection.h"
#include <algorithm>
#include <cmath>
#include <limits>

Connection::Connection(
    GraphicElement* start,
    GraphicElement* end,
    ConnectionType type
)
    : startElement(start), endElement(end), type(type) {
}

sf::Vector2f Connection::GetCenter(GraphicElement* element) const {
    return element->GetPosition() + element->GetSize() / 2.f;
}

void Connection::Draw(sf::RenderWindow& window) {
    sf::Vector2f startCenter = GetCenter(startElement) + offset;
    sf::Vector2f endCenter = GetCenter(endElement) + offset;

    sf::Vector2f direction = endCenter - startCenter;

    float length = std::sqrt(
        direction.x * direction.x +
        direction.y * direction.y
    );

    if (length < 0.001f)
        return;

    direction /= length;

    sf::Vector2f perpendicular(
        -direction.y,
        direction.x
    );

    // Находим пересечение луча с границей прямоугольника
    auto GetBorderPoint = [](sf::Vector2f center,
        sf::Vector2f size,
        sf::Vector2f dir) {

            float tx = std::numeric_limits<float>::max();
            float ty = std::numeric_limits<float>::max();

            if (std::abs(dir.x) > 0.0001f)
                tx = (size.x / 2.f) / std::abs(dir.x);

            if (std::abs(dir.y) > 0.0001f)
                ty = (size.y / 2.f) / std::abs(dir.y);

            return center + dir * std::min(tx, ty);
        };

    sf::Vector2f start = GetBorderPoint(
        startCenter, startElement->GetSize(), direction
    );

    sf::Vector2f end = GetBorderPoint(
        endCenter, endElement->GetSize(), -direction
    );

    sf::Color color = sf::Color::Black;

    // Рисование обычной линии
    auto DrawLine = [&](sf::Vector2f a, sf::Vector2f b) {
        sf::VertexArray line(sf::PrimitiveType::Lines, 2);

        line[0].position = a;
        line[0].color = color;

        line[1].position = b;
        line[1].color = color;

        window.draw(line);
        };

    // Ассоциация и наследование — сплошная линия
    if (type != ConnectionType::Realization) {
        DrawLine(start, end);
    }
    else {
        // Реализация — пунктирная линия
        sf::Vector2f lineDirection = end - start;
        float lineLength = std::sqrt(
            lineDirection.x * lineDirection.x +
            lineDirection.y * lineDirection.y
        );

        if (lineLength > 0.f) {
            lineDirection /= lineLength;

            for (float i = 0.f; i < lineLength; i += 16.f) {
                float segmentEnd = std::min(i + 9.f, lineLength);

                DrawLine(
                    start + lineDirection * i,
                    start + lineDirection * segmentEnd
                );
            }
        }
    }

    // Обычная ассоциация не имеет стрелки
    if (type == ConnectionType::Association)
        return;

    // Направленная ассоциация — открытая стрелка
    if (type == ConnectionType::DirectedAssociation) {
        DrawLine(end, end - direction * 16.f + perpendicular * 8.f);
        DrawLine(end, end - direction * 16.f - perpendicular * 8.f);
        return;
    }

    sf::ConvexShape marker;

    // Наследование и реализация — пустой треугольник
    if (type == ConnectionType::Inheritance ||
        type == ConnectionType::Realization) {

        marker.setPointCount(3);

        marker.setPoint(0, end);
        marker.setPoint(1, end - direction * 24.f + perpendicular * 12.f);
        marker.setPoint(2, end - direction * 24.f - perpendicular * 12.f);

        marker.setFillColor(sf::Color::White);
        marker.setOutlineColor(color);
        marker.setOutlineThickness(2.f);
    }
    else {
        // Агрегация и композиция — ромб
        marker.setPointCount(4);

        marker.setPoint(0, end);
        marker.setPoint(1, end - direction * 12.f + perpendicular * 9.f);
        marker.setPoint(2, end - direction * 24.f);
        marker.setPoint(3, end - direction * 12.f - perpendicular * 9.f);

        marker.setOutlineColor(color);
        marker.setOutlineThickness(2.f);

        if (type == ConnectionType::Aggregation)
            marker.setFillColor(sf::Color::White);
        else
            marker.setFillColor(color);
    }

    window.draw(marker);
}

bool Connection::Contains(sf::Vector2f point) const {
    sf::Vector2f start = GetCenter(startElement) + offset;
    sf::Vector2f end = GetCenter(endElement) + offset;

    sf::Vector2f direction = end - start;

    float lengthSquared =
        direction.x * direction.x +
        direction.y * direction.y;

    if (lengthSquared == 0.f)
        return false;

    float t = ((point.x - start.x) * direction.x +
        (point.y - start.y) * direction.y) / lengthSquared;

    t = std::clamp(t, 0.f, 1.f);

    sf::Vector2f closest = start + direction * t;
    sf::Vector2f difference = point - closest;

    return std::sqrt(
        difference.x * difference.x +
        difference.y * difference.y
    ) < 6.f;
}

void Connection::SetPosition(sf::Vector2f position) {
    offset += position - GetPosition();
}

sf::Vector2f Connection::GetPosition() const {
    return (GetCenter(startElement) + GetCenter(endElement)) / 2.f + offset;
}

sf::Vector2f Connection::GetSize() const {
    return { 0.f, 0.f };
}

void Connection::SetSelected(bool selected) {
    lineColor = selected ? sf::Color::Blue : sf::Color::Black;
}

bool Connection::ConnectsTo(GraphicElement* element) const {
    return startElement == element || endElement == element;
}

GraphicElement* Connection::GetStartElement() const {
    return startElement;
}

GraphicElement* Connection::GetEndElement() const {
    return endElement;
}

ConnectionType Connection::GetConnectionType() const {
    return type;
}
