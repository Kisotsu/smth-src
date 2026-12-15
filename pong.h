#pragma once
#include "main.h"
class pong
{

	public: 

		void managePong(player &pls, RenderWindow &window);
		void drawPong(player &pls, RenderWindow& window, Text &interactText);
		void startPong(player& pls, RenderWindow& window, Text& interactText);
		Clock cok;
	private:
		float speedX = 5.f;
		float speedY = 5.f;
		int i = 3;
		RectangleShape playerShape;
		RectangleShape enemyShape;
		CircleShape ball;
};

