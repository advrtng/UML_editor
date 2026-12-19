#include "ClassBox.h"

void ClassBox::Draw(sf::RenderWindow& window) {
	window.draw(shape);
	window.draw(text);
	window.draw(separetor1);
	window.draw(separetor2);

	for (const auto& text : attributesText) {
		window.draw(text);
	}

	for (const auto& text : methodsText) {
		window.draw(text);
	}
}

ClassBox::ClassBox(std::string name, sf::Vector2f size, sf::Vector2f pos, sf::Font& font) : font(font), text(this->font, name , 20){

	classname = name;
	shape.setSize(size);
	shape.setPosition(pos);
	shape.setFillColor(sf::Color::White);
	shape.setOutlineColor(sf::Color::Black);
	shape.setOutlineThickness(2.f);

	text.setCharacterSize(20);
	text.setStyle(sf::Text::Bold);
	text.setFillColor(sf::Color::Black);
	sf::Vector2f offset(10.f, 10.f);
	text.setPosition(shape.getPosition() + offset);

	separetor1.setSize(sf::Vector2f(size.x, 2.f));
	separetor1.setFillColor(sf::Color::Black);

	separetor2.setSize(sf::Vector2f(size.x, 2.f));
	separetor2.setFillColor(sf::Color::Black);
}

void ClassBox::AddAttribute(const std::string& attribute) {
	class_attributes.push_back(attribute);
	
	sf::Text newText(font, attribute, 16);
	newText.setFillColor(sf::Color::Black);

	attributesText.push_back(newText);
	UpdateSizes();
}

void ClassBox::AddMethod(const std::string& method) {
	class_methods.push_back(method);

	sf::Text newText(font, method, 16);
	newText.setFillColor(sf::Color::Black);

	methodsText.push_back(newText);
	UpdateSizes();
}

void ClassBox::UpdateTextPos() {
	sf::Vector2f pos = shape.getPosition();

	float textOffset = 10.f;
	float lineHeight = 22.f;
	float titleHeight = 40.f;
	float sectionPadding = 20.f;

	text.setPosition({
		pos.x + textOffset,
		pos.y + textOffset
		});

	for (size_t i = 0; i < attributesText.size(); ++i) {
		attributesText[i].setPosition({
			pos.x + textOffset,
			pos.y + titleHeight + textOffset + i * lineHeight
			});
	}

	float attributesHeight =
		attributesText.size() * lineHeight + sectionPadding;

	for (size_t i = 0; i < methodsText.size(); ++i) {
		methodsText[i].setPosition({
			pos.x + textOffset,
			pos.y + titleHeight + attributesHeight + textOffset + i * lineHeight
			});
	}
}

void ClassBox::UpdateSizes() {
	float titleHeight = 40.f;
	float lineHeight = 22.f;
	float sectionPadding = 20.f;

	float attributesHeight =
		attributesText.size() * lineHeight + sectionPadding;

	float methodsHeight =
		methodsText.size() * lineHeight + sectionPadding;

	float totalHeight =
		titleHeight + attributesHeight + methodsHeight;

	sf::Vector2f pos = shape.getPosition();
	sf::Vector2f size = shape.getSize();

	// Изменяем высоту блока
	size.y = totalHeight;
	shape.setSize(size);

	// Перемещаем разделители
	separetor1.setPosition({
		pos.x,
		pos.y + titleHeight
		});

	separetor2.setPosition({
		pos.x,
		pos.y + titleHeight + attributesHeight
		});

	separetor1.setSize({ size.x, 2.f });
	separetor2.setSize({ size.x, 2.f });

	UpdateTextPos();
}

bool ClassBox::Contains(sf::Vector2f point) const {
	return shape.getGlobalBounds().contains(point);
}

void ClassBox::SetPosition(sf::Vector2f position) {
	shape.setPosition(position);
	UpdateSizes();
}

sf::Vector2f ClassBox::GetPosition() const {
	return shape.getPosition();
}

void ClassBox::SetSelected(bool selected) {
	isSelected = selected;

	if (isSelected) {
		shape.setOutlineColor(sf::Color::Blue);
	}
	else {
		shape.setOutlineColor(sf::Color::Black);
	}
}

void ClassBox::SetName(const std::string& name) {
	classname = name;
	text.setString(classname);
	UpdateTextPos();
}

void ClassBox::RemoveAttribute(size_t index) {
	if (index >= class_attributes.size())
		return;

	class_attributes.erase(class_attributes.begin() + index);
	attributesText.erase(attributesText.begin() + index);

	UpdateSizes();
}

void ClassBox::RemoveMethod(size_t index) {
	if (index >= class_methods.size())
		return;

	class_methods.erase(class_methods.begin() + index);
	methodsText.erase(methodsText.begin() + index);

	UpdateSizes();
}

sf::Vector2f ClassBox::GetSize() const {
	return shape.getSize();
}

std::string ClassBox::GetName() const {
	return classname;
}

const std::vector<std::string>& ClassBox::GetAttributes() const {
	return class_attributes;
}

const std::vector<std::string>& ClassBox::GetMethods() const {
	return class_methods;
}