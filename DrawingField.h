#pragma once
#include <vector>
#include <memory>
#include <utility>
#include "GraphicElement.h"


class DrawingField {
private:
	std::vector<std::unique_ptr<GraphicElement>> graphicsElements;
public:
	const std::vector<std::unique_ptr<GraphicElement>>& GetElements() const;

	void AddElement(std::unique_ptr<GraphicElement> element);

	void DrawAll(sf::RenderWindow& window);

	GraphicElement* GetElementAt(sf::Vector2f point);

	void SelectElement(GraphicElement* element);

	void RemoveElement(GraphicElement* element);

	void Clear();
};