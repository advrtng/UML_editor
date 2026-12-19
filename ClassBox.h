#pragma once
#include "GraphicElement.h"
#include <string>
#include <vector>

class ClassBox : public GraphicElement {
private:
	std::string classname;
	std::vector<std::string> class_attributes;
	std::vector<std::string> class_methods;
	sf::RectangleShape shape;

	sf::Font& font;
	sf::Text text;

	sf::RectangleShape separetor1;
	sf::RectangleShape separetor2;

	std::vector<sf::Text> attributesText;
	std::vector<sf::Text> methodsText;

	bool isSelected = false;
public:
	std::string GetName() const;
	const std::vector<std::string>& GetAttributes() const;
	const std::vector<std::string>& GetMethods() const;

	ClassBox(std::string name, sf::Vector2f size, sf::Vector2f pos, sf::Font& font);

	void Draw(sf::RenderWindow& window) override;

	void AddAttribute(const std::string& attribute);

	void AddMethod(const std::string& method);
	
	bool Contains(sf::Vector2f point) const;

	void SetPosition(sf::Vector2f position) override;

	sf::Vector2f GetPosition() const override;

	void SetSelected(bool selected) override;

	void UpdateSizes();

	void UpdateTextPos();

	void SetName(const std::string& name);

	void RemoveAttribute(size_t index);
	
	void RemoveMethod(size_t index);

	sf::Vector2f GetSize() const override;
};