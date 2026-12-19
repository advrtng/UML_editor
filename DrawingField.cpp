#include "DrawingField.h"
#include "Connection.h"
#include <algorithm>

void DrawingField::AddElement(std::unique_ptr<GraphicElement> element){
	graphicsElements.push_back(std::move(element));
}

void DrawingField::DrawAll(sf::RenderWindow& window) {
    // Сначала рисуем связи
    for (const auto& el : graphicsElements) {
        if (dynamic_cast<Connection*>(el.get())) {
            el->Draw(window);
        }
    }

    // Затем классбоксы
    for (const auto& el : graphicsElements) {
        if (!dynamic_cast<Connection*>(el.get())) {
            el->Draw(window);
        }
    }
}

GraphicElement* DrawingField::GetElementAt(sf::Vector2f point) {
    for (auto it = graphicsElements.rbegin();
        it != graphicsElements.rend(); ++it) {

        // Пропускаем связи
        if (dynamic_cast<Connection*>(it->get())) {
            continue;
        }

        if ((*it)->Contains(point)) {
            return it->get();
        }
    }

    return nullptr;
}

void DrawingField::SelectElement(GraphicElement* element) {
    for (auto& el : graphicsElements) {
        el->SetSelected(el.get() == element);
    }
}

void DrawingField::RemoveElement(GraphicElement* element) {

    // Удаляем все связи, связанные с этим элементом
    graphicsElements.erase(
        std::remove_if(
            graphicsElements.begin(),
            graphicsElements.end(),
            [element](const std::unique_ptr<GraphicElement>& el) {

                auto* connection = dynamic_cast<Connection*>(el.get());

                if (connection != nullptr) {
                    return connection->ConnectsTo(element);
                }

                return false;
            }
        ),
        graphicsElements.end()
    );

    // Удаляем сам элемент
    graphicsElements.erase(
        std::remove_if(
            graphicsElements.begin(),
            graphicsElements.end(),
            [element](const std::unique_ptr<GraphicElement>& el) {
                return el.get() == element;
            }
        ),
        graphicsElements.end()
    );

}

const std::vector<std::unique_ptr<GraphicElement>>& DrawingField::GetElements() const {
        return graphicsElements;
}

void DrawingField::Clear() {
    graphicsElements.clear();
}