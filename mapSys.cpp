#include "mapSys.h"
RenderTexture overlayMap({ 960 , 480 });

void mapSys::buttonSelection(bool answer, bool& stateMap, bool& stateGame, RenderWindow& window, int mapId, raycaster& rc)
{
	rc.map.clear();
	rc.map = iPVec[mapId].map;
	srand(time(NULL));
	std::random_device dev;
	std::mt19937 rng(dev());
	std::uniform_int_distribution<std::mt19937::result_type> randomPosId(0, allZeroPos.size());
	int npcPos, npcPosY;
	
	for (size_t y = 0; y < rc.map.size(); y++)
	{
		for (size_t x = 0; x < rc.map[y].size(); x++)
		{
			if (rc.map[y][x] == 0) {
				allZeroPos.push_back(Vector2f({float(x + 0.5),float(y + 0.5)}));
			}
			if (rc.map[y][x] == 0)
			{
				rc.posX = x + 0.5;
				rc.posY = y + 0.5;
				rc.map[y - .5][x - .5] = 5;

				for (int i = 0; i < rc.npcs.size(); i++) {
					npcPos = randomPosId(rng);
					rc.npcs[i].x = allZeroPos[npcPos].x;
					rc.npcs[i].y = allZeroPos[npcPos].y;
				}

				break; 
			}
		}
	}
	if (answer) {
		stateMap = false;
		stateGame = true;
		window.close();
	}
	else if (!answer) {
		stateMap = true;
		stateGame = false;
		window.close();
	}
}
void mapSys::mapPopUp(RenderWindow& window, bool& stateMap, bool& stateGame, Text& text, tgui::Gui& gui, RenderWindow& mapPopUpWindow, int mapId, raycaster& rc)
{
	sf::RenderWindow dropWindow1(
		sf::VideoMode({ 460, 156 }),
		"Confirmation",
		sf::Style::Titlebar | sf::Style::Close
	);
	tgui::Gui mapPopUpGui{ dropWindow1 };
	float winSizeX = mapPopUpWindow.getSize().x;
	float winSizeY = mapPopUpWindow.getSize().y;

	Font testFont;
	testFont.openFromFile("Game/Fonts/1.otf");
	Text interactText(testFont);
	interactText.setString("Do you want to enter the dungeon?");
	interactText.setCharacterSize(24);
	auto center = interactText.getGlobalBounds().size / 2.f;
	auto localBounds = center + interactText.getLocalBounds().position;
	auto rounded = round(localBounds);
	interactText.setOrigin(rounded);
	interactText.setPosition({ winSizeX / 2, winSizeY - 120 });
	interactText.setFillColor(sf::Color::White);

	auto button1 = tgui::Button::create("Cancel");
	button1->setSize({ "25%", "15%" });
	button1->setPosition({ "20%", "70%" });
	mapPopUpGui.add(button1);
	button1->onPress([this, &stateMap, &stateGame, &dropWindow1, mapId, &rc] {
		buttonSelection(false, stateMap, stateGame, dropWindow1, mapId, rc);
		});

	auto button2 = tgui::Button::create("Enter");
	button2->setSize({ "25%", "15%" });
	button2->setPosition({ "55%", "70%" });
	mapPopUpGui.add(button2);
	button2->onPress([this, &stateMap, &stateGame, &dropWindow1, mapId, &rc] {
		buttonSelection(true, stateMap, stateGame, dropWindow1, mapId, rc);
		});
	//Texture tex(itemTexture);
	RectangleShape recttest({ 10, 10 });
	Clock spinClock{};

	while (dropWindow1.isOpen())
	{
		while (const std::optional event = dropWindow1.pollEvent())
		{
			mapPopUpGui.handleEvent(*event);

			if (event->is<sf::Event::Closed>())
				dropWindow1.close();
		}

		dropWindow1.clear();
		dropWindow1.draw(interactText);

		mapPopUpGui.draw();
		dropWindow1.display();
	}
}

void mapSys::interactablePlaceDraw(RenderWindow& window, bool &stateMap, bool &stateGame, Text &text, tgui::Gui &gui, RenderWindow& mapPopUpWindow, raycaster &rc)
{
	overlayMap.clear();
	for (int a = 0; a < iPVec.size(); a++) {
		if (iPVec[a].rectiP.getGlobalBounds().findIntersection(playerShape.getGlobalBounds())) {
			if (Keyboard::isKeyPressed(Keyboard::Key::E)) {
				mapPopUp(window, stateMap, stateGame, text, gui, mapPopUpWindow, a, rc);
			}
		}
		window.draw(iPVec[a].rectiP);
	}
}



void mapSys::interactablePlace()
{
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<int> posX(0, 900);
	uniform_int_distribution<int> posY(0, 1000);
	uniform_int_distribution<int> dungW(20, 100);
	uniform_int_distribution<int> dungH(20, 100);
	int w = dungW(gen) / 2;
	int h = dungW(gen) / 4;
	//uniform_int_distribution<int> dungF(w, h);
	rectiP.setSize({ 45.f,45.f });
	rectiP.setOrigin({ rectiP.getSize().x / 2, rectiP.getSize().y / 2 });
	rectiP.setFillColor(Color::Cyan);
	for (int i = 0; i < 4; i++) {
		iP w;
		generateDungeon dung(dungW(gen), dungH(gen));
		dung.generate(15);
		dung.print();
		
		int posXX = posX(gen);
		int posYY = posY(gen);
		w.pos = Vector2f{ float(posXX), float(posYY)};
		w.type = 1;
		w.rectiP = rectiP;
		w.mapVecId = i;
		w.map = dung.mapS.back().map;
		iPVec.push_back(w);
		
	}
	for (int a = 0; a < iPVec.size(); a++) {
		cout << iPVec[a].pos.x << endl << iPVec[a].pos.y << endl << iPVec[a].type;
		iPVec[a].rectiP.setPosition({ iPVec[a].pos });
	}
}

void mapSys::mapStore()
{
}

void mapSys::mapSysInit(RenderWindow& window)
{
	if (!playerMapTexture.loadFromFile("Game/Textures/NPCs/2.png")) {
		cerr << "1.png Failed to load";
	}
	if (!asciShader.loadFromFile("Game/Shaders/asci.frag", sf::Shader::Type::Fragment)) {
		cerr << "Failed to load ASCII shader";
	}
	interactablePlace();
	float winXH = window.getSize().x / 2;
	float winYH = window.getSize().y / 2;
	float winX = window.getSize().x ;
	float winY = window.getSize().y;
	view1.setSize({ winX , winY });
	playerShape.setRadius(15.f);
	playerShape.setOrigin({ playerShape.getRadius() / 2, playerShape.getRadius() / 2 });
	playerShape.setPosition({ winXH, winYH });


	playerShape.setTexture(&playerMapTexture);
	
	asciShader.setUniform("u_resolution",
		sf::Vector2f(window.getSize()));
}

void mapSys::movePlayerToClosestInt()
{
		float playerPosX = playerShape.getPosition().x;
		float playerPosY = playerShape.getPosition().y;
		float closestDir = INFINITY;
		float closestIndex = 0;
		for (int i = 0; i < iPVec.size(); i++) {
			float length = sqrt(pow((playerPosX - iPVec[i].pos.x), 2) + pow((playerPosY - iPVec[i].pos.y), 2));
			if (length < closestDir) {
				closestDir = length;
				closestIndex = i;
			}
		}
		if (closestIndex != -1 && closestDir > 0) {
			
			playerShape.setPosition({ iPVec[closestIndex].pos.x, iPVec[closestIndex].pos.y });
		}
		isMovePlayerPressed = false;
		cout << "called";
}



void mapSys::movement(RenderWindow& window)
{

	float playerPosX = playerShape.getPosition().x;
	float playerPosY = playerShape.getPosition().y;

	view1.setCenter({ playerPosX , playerPosY });

	if (Keyboard::isKeyPressed(Keyboard::Key::W)) {
		playerShape.move({ 0, -1.f });
	}
	if (Keyboard::isKeyPressed(Keyboard::Key::S)) {
		playerShape.move({ 0, 1.f });
	}
	if (Keyboard::isKeyPressed(Keyboard::Key::D)) {
		playerShape.move({ 1.f, 0.f });
	}
	if (Keyboard::isKeyPressed(Keyboard::Key::A)) {
		playerShape.move({ -1.f, 0.f });
	}
	window.draw(playerShape);
}
