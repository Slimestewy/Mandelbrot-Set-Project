#include <iostream>
#include "ComplexPlane.h"
using namespace std;

int main()
{
	unsigned int width = VideoMode::getDesktopMode().width / 2;
	unsigned int height = VideoMode::getDesktopMode().height / 2;
	ComplexPlane plane(width, height);
	RenderWindow window(VideoMode(width, height), "Mandelbrot Set Project");
	Font font;
	font.loadFromFile("ChakraPetch-Regular.ttf");
	Text text;
	text.setFont(font);
	text.setCharacterSize(20);
	text.setFillColor(Color::White);
	text.setPosition(10, 10);

	while (window.isOpen())
	{
		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
			{
				window.close();
			}
			else if (event.type == Event::MouseButtonPressed)
			{
				Vector2i click(event.mouseButton.x, event.mouseButton.y);

				if (event.mouseButton.button == Mouse::Left)
				{
					plane.zoomIn();
					plane.setCenter(click);
				}

				else if (event.mouseButton.button == Mouse::Right)
				{
					plane.zoomOut();
					plane.setCenter(click);
				}
			}
			else if (event.type == Event::MouseMoved)
			{
				plane.setMouseLocation(Vector2i(event.mouseMove.x, event.mouseMove.y));
			}
			else if (Keyboard::isKeyPressed(Keyboard::Escape))
			{
				window.close();
			}
		}
		plane.updateRender();
		plane.loadText(text);
		window.clear();
		window.draw(plane);
		window.draw(text);
		window.display();
	}
}
