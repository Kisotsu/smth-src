#include "pong.h"


void pong::managePong(player& pls, RenderWindow& window)
{

	int winXsize = window.getSize().x;
	int winYsize = window.getSize().y;

	playerShape.setSize({ 20.f,float(winYsize - 100) });
	playerShape.setOrigin({ playerShape.getSize().x / 2, playerShape.getSize().y / 2 });
	playerShape.setPosition(Vector2f{ 40, float(winYsize) / 2 });

	enemyShape.setSize({ 20.f,float(winYsize - 100) });
	enemyShape.setOrigin({ enemyShape.getSize().x / 2, enemyShape.getSize().y / 2 });
	enemyShape.setPosition(Vector2f{ float(winXsize) - 40, float(winYsize) / 2 });

	ball.setRadius(10.f);
	ball.setOrigin({ ball.getRadius(), ball.getRadius() });
	ball.setPosition(Vector2f{ float(winXsize) / 2,float(winYsize) / 2 });

}



void pong::drawPong(player& pls, RenderWindow& window, Text& interactText)
{
	window.draw(playerShape);
	window.draw(enemyShape);
	window.draw(ball);
	window.draw(interactText);

}

void pong::startPong(player& pls, RenderWindow& window, Text &interactText)
{
	cok.start();
	int winXsize = window.getSize().x;
	int winYsize = window.getSize().y;
	if (i != (-1)) {
		interactText.setString("Game Starts in " + to_string(i));
		interactText.setCharacterSize(24);
		interactText.setPosition(Vector2f{ float(winXsize) / 2,float(winYsize) / 2 });
		interactText.setFillColor(sf::Color::Red);
		if (cok.getElapsedTime().asSeconds() >= 1) {
			i -= 1;
			cok.restart();
		}
		
	}
	else {
		if (window.hasFocus()) {
			interactText.setString("");
			if (Keyboard::isKeyPressed(Keyboard::Key::Up)) {

				playerShape.move({ 0.f, -5.f });
				if (playerShape.getPosition().y - playerShape.getOrigin().y < 0) {
					playerShape.move({ 0.f, 5.f });
				}
			}
			if (Keyboard::isKeyPressed(Keyboard::Key::Down)) {
				playerShape.move({ 0.f, 5.f });
				if (playerShape.getPosition().y > window.getSize().y) {
					playerShape.move({ 0.f, -5.f });

				}
			}
			enemyShape.setPosition(Vector2f{ float(winXsize) - 40 , ball.getPosition().y - 50});
	
			ball.move(Vector2f{ float(speedX), float(speedY)});
			if (ball.getPosition().x > window.getSize().x - 20) {
				speedX = -speedX;
			}
			if (ball.getPosition().y > window.getSize().y - 20) {
				speedY = -(speedY * 1.1f);
			}
			if (ball.getPosition().x < 20) {
				speedX = -speedX;
			}
			if (ball.getPosition().y < 0) {
				speedY = -(speedY * 1.1f);
			}
			if (ball.getGlobalBounds().findIntersection(playerShape.getGlobalBounds()) ) {
				speedY = -(speedY);
				speedX = -speedX;

			}
			if (ball.getGlobalBounds().findIntersection(enemyShape.getGlobalBounds())) {
				speedY = -(speedY);
				speedX = -speedX;

			}
		}

	}



}



