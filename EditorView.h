#pragma once
#include <SFML/Graphics.hpp>

class EditorView {
private:
	sf::View view;

	float minZoom = 0.3f;
	float maxZoom = 3.0f;
public:
	EditorView(unsigned int width, unsigned int height);

	void HandleResize(unsigned int width, unsigned int height);

	void Aplly(sf::RenderWindow& window);

	sf::Vector2f MapPixeltoCoords(
		sf::RenderWindow& window,
		sf::Vector2i pixel
	) const;

	void HandleZoom(
		sf::RenderWindow& window,
		sf::Vector2i mousePos,
		float delta
	);


};