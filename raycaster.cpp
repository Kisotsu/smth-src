#include "raycaster.h"


void raycaster::textRequest(const tgui::String& enteredText, tgui::Gui& gui, player& pls, equipment& eq, RenderWindow& pongWindow, Text& pongText, pong& pg, RenderWindow& dropWindow, int npcId )
{
    attackCurrentNpcId = npcId;
    if (enteredText.toLower().contains("follow")) {
        npcs[npcId].follow = true;
    }
    if (enteredText.toLower() == "stop follow" && npcs[npcId].follow) {
        npcs[npcId].follow = false;
    }
    if (enteredText.toLower() == "pong" && !npcs[npcId].follow) {
        npcs[npcId].pong = true;
    }
    if (!attackInteractLayout)
    {
        
        attackInteractLayout = tgui::VerticalLayout::create();
        attackInteractLayout->setSize("50%", "30%");
        attackInteractLayout->setPosition("50% - width / 2", "50% - height / 2");
        attackInteractLayout->setVisible(false);
        gui.add(attackInteractLayout);
        auto attackButton = tgui::Button::create("Attack");
        attackButton->setSize("20%", 10);
        attackButton->onPress([this, &pls, &eq, &dropWindow, npcId] {
            attackNpc(attackCurrentNpcId, pls, eq, dropWindow);
            });
        attackInteractLayout->add(attackButton);
    }
    if (enteredText.toLower() == "attack") {
        cout << "\n attacked npcID: " << npcId;
        npcs[npcId].attacked = true;
        interactLayout->setVisible(false);
        attackInteractLayout->setVisible(true);
    }
}
void raycaster::attackNpc(int npcId, player& pls, equipment &eq, RenderWindow& dropWindow) {
    srand(time(NULL));
    std::random_device dev;
    std::mt19937 rng(dev());
    std::uniform_int_distribution<std::mt19937::result_type> randomNum(0, 100);
    cout << "Rand Num: " << randomNum(rng) << endl;
    if (randomNum(rng) > pls.hitChance) {
        npcs[npcId].HP -= pls.damage;
    }
    else {
        pls.playerTakeDamage(npcs[npcId].damage);
    }
    cout << "enemy health: " << npcs[npcId].HP << endl << "Player HP: " << pls.HP;
    if (npcs[npcId].HP <= 0) {
        cout << "\n DIED NPCID: " << npcId;
        eq.getRandomItemFromList(dropWindow, pls);
        npcs[npcId].isAlive = false;
        npcs[npcId].attacked = false;
        pls.isInteracting = false;
        attackInteractLayout->setVisible(false);
    }
    else if (pls.HP <= 0) {
        fputs(" \n oh \n",
            stderr);
        abort();
    }
}
void raycaster::teleportInteraction()
{

}
void raycaster::doorsInteraction(int x, int y, RenderWindow&window)
{
    
    interActionText->setString("Press E to Interact");
    interActionText->setCharacterSize(24);
    interActionText->setPosition({ screenWidth / 2, screenHeight / 2 });
    interActionText->setFillColor(sf::Color::Red);
    window.draw(*interActionText);

    if (Keyboard::isKeyPressed(Keyboard::Key::E)) {
        if (doorOpen && doorOpen->getStatus() != sf::Sound::Status::Playing) {
            doorOpen->play();
        }
        map[y][x] = 0;
    }
}



void raycaster::exitInteraction(int x, int y, RenderWindow& window, equipment& eq, RenderWindow& dropWindow, player& pls, bool& stateGame, bool &stateMap) {

    
    interActionText->setString("Press F to Exit");
    interActionText->setCharacterSize(24);
    interActionText->setPosition({ screenWidth / 2, screenHeight / 2 });
    interActionText->setFillColor(sf::Color::Red);
    window.draw(*interActionText);
    if (Keyboard::isKeyPressed(Keyboard::Key::F)) {
        stateMap = true;
        stateGame = false;
    }
}
void raycaster::chestInteraction(int x, int y, RenderWindow& window, equipment &eq, RenderWindow& dropWindow, player &pls)
{
    interActionText->setString("Press E to Interact");
    interActionText->setCharacterSize(24);
    interActionText->setPosition({ screenWidth / 2, screenHeight / 2 });
    interActionText->setFillColor(sf::Color::Red);
    window.draw(*interActionText);
    if (Keyboard::isKeyPressed(Keyboard::Key::E)) {
        if (chestOpen && chestOpen->getStatus() != sf::Sound::Status::Playing) {
            chestOpen->play();
        }
        map[y][x] = 0;
        eq.getRandomItemFromList(dropWindow, pls);
    }
}
void raycaster::getExitCords()
{

 
}
void raycaster::texturesInit() {
    npc1.x = 5;
    npc1.id = 0;
    npc1.y = 5;
    npc1.Name = "Lorina";
    npc1.follow = false;
    npc1.HP = 1;
    npc1.damage = 10;
    npcTexture.setRepeated(0);
    if (!npcTexture.loadFromFile("Game/Textures/NPCs/2.png")) {
        cerr << "1.png Failed to load";
    }
    npc1.texture = &npcTexture;

    npcs.push_back(npc1);
    npc2.x = 4;
    npc2.id = 0;
    npc2.y = 4;
    npc2.Name = "Dziwka";
    npc2.follow = false;
    npc2.HP = 100;
    npc2.damage = 10;
    npc2Texture.setRepeated(0);
    if (!npc2Texture.loadFromFile("Game/Textures/NPCs/2.png")) {
        cerr << "1.png Failed to load";
    }
    npc2.texture = &npc2Texture;
    npcs.push_back(npc2);

    if (!wallTexture.loadFromFile("Game/Textures/Walls/1.png")) {
        cerr << "1.png Failed to load";
    }
    if (!doorsTexture.loadFromFile("Game/Textures/Walls/dor.png")) {
        cerr << "dor.png Failed to load";
    }
    if (!chestTexture.loadFromFile("Game/Textures/Walls/chest.png")) {
        cerr << "chest.png Failed to load";
    }
    if (!teleportTex.loadFromFile("Game/Textures/Walls/Teleport.png")) {
        cerr << "Teleport.png Failed to load";
    }
    if (!doorOpenSfx.loadFromFile("Game/Sfx/Doors/doorOpen.wav")) {
        cerr << "doorOpen.wav Failed to load";
    }
    else {
        doorOpen = std::make_unique<sf::Sound>(doorOpenSfx);
    }
    Font testFont;
    if (!testFont2.openFromFile("Game/Fonts/1.otf")) {
        cerr << "Game/Fonts/1.otf Failed to load";
    }
    else {
        interActionText = make_unique<Text>(testFont2);
    }
    if(!interActionFont)
    if (!chestOpenSfx.loadFromFile("Game/Sfx/Chest/chestOpen.wav")) {
        cerr << "chestOpen.wav Failed to load";
    }
    else {
        chestOpen = std::make_unique<sf::Sound>(chestOpenSfx);
    }


}

void raycaster::buttonChangeInteraction(bool state, player& pls)
{
    pls.isInteracting = state;
}

void raycaster::rayCaster(float deltaTime, RenderWindow &window, Vector2f PlayerPosMap, tgui::Gui &gui, player& pls, equipment& eq, RenderWindow& pongWindow, Text& pongText, pong& pg, RenderWindow &dropWindow, bool &stateGame, bool& stateMap)
{
    double zBuffer[screenWidth];

    Font testFont;
    testFont.openFromFile("Game/Fonts/1.otf");
    Text testText(testFont);
    moveSpeed = 3.0 * deltaTime;
    rotSpeed = 2.0 * deltaTime;
    if (!asciShader.loadFromFile("Game/Shaders/asci.frag", sf::Shader::Type::Fragment)) {
        cerr << "Failed to load ASCII shader";
    }
    asciShader.setUniform("u_resolution",
        sf::Vector2f(window.getSize()));



    for (int x = 0; x < screenWidth; x++)
    {
        bool outOfBounds = false;

        double cameraX = 2.0 * x / double(screenWidth) - 1.0;
        double rayDirX = dirX + planeX * cameraX;
        double rayDirY = dirY + planeY * cameraX;
 
        int mapX = int(posX);
        int mapY = int(posY);
        mapXx = mapX;
        mapYy = mapY;

        double deltaDistX = (rayDirX == 0) ? 1e30 : std::abs(1 / rayDirX);
        double deltaDistY = (rayDirY == 0) ? 1e30 : std::abs(1 / rayDirY);

        double sideDistX;
        double sideDistY;
        int stepX;
        int stepY;
        int side = 0;

        if (rayDirX < 0)
        {
            stepX = -1;
            sideDistX = (posX - mapX) * deltaDistX;
        }
        else
        {
            stepX = 1;
            sideDistX = (mapX + 1.0 - posX) * deltaDistX;
        }

        if (rayDirY < 0)
        {
            stepY = -1;
            sideDistY = (posY - mapY) * deltaDistY;
        }
        else
        {
            stepY = 1;
            sideDistY = (mapY + 1.0 - posY) * deltaDistY;
        }

        bool hit = false;
        while (!hit)
        {

            if (sideDistX < sideDistY)
            {
                sideDistX += deltaDistX;
                mapX += stepX;

                side = 0;
            }
            else
            {
                sideDistY += deltaDistY;
                mapY += stepY;

                side = 1;
            }
            if (mapY < 0 || mapY >= map.size() ||
                mapX < 0 || mapX >= map[0].size())
            {
                outOfBounds = true;
                break;
            }
            if (map[mapY][mapX] > 0)
                hit = true;
        }
        if (outOfBounds)
            continue;
        perpWallDist =
            (side == 0) ? (sideDistX - deltaDistX)
            : (sideDistY - deltaDistY);
        zBuffer[x] = perpWallDist;
        double wallX;
        if (side == 0)
            wallX = posY + perpWallDist * rayDirY;
        else
            wallX = posX + perpWallDist * rayDirX;

        wallX -= floor(wallX);
        int lineHeight = int(screenHeight / perpWallDist);
        int drawStart = -lineHeight / 2 + screenHeight / 2;
        int drawEnd = lineHeight / 2 + screenHeight / 2;

        if (drawStart < 0) drawStart = 0;
        if (drawEnd >= screenHeight) drawEnd = screenHeight - 1;

        sf::RectangleShape column;
        column.setPosition(sf::Vector2f(float(x), float(drawStart)));
        column.setSize(sf::Vector2f(1.f, float(drawEnd - drawStart)));
        int texX = int(wallX * wallTexture.getSize().x);
        if (map.at(mapY).at(mapX) == 1) {
            column.setTexture(&wallTexture);
            column.setTextureRect(sf::IntRect(
                { texX,
                0 },
                { 1,
                int(wallTexture.getSize().y) }
                ));
        }
        else if (map.at(mapY).at(mapX) == 2) {
            column.setTexture(&npcTexture);

        }
        else if (map.at(mapY).at(mapX) == 3) {
            column.setTexture(&doorsTexture);
            column.setTextureRect(sf::IntRect(
                { texX,
                0 },
                { 1,
                int(doorsTexture.getSize().y) }
            ));
        }
        else if (map.at(mapY).at(mapX) == 4) {
            column.setTexture(&chestTexture);
            column.setTextureRect(sf::IntRect(
                { texX,
                0 },
                { 1,
                int(chestTexture.getSize().y) }
            ));

        }
        else if (map.at(mapY).at(mapX) == 5) {
            column.setTexture(&teleportTex);
            column.setTextureRect(sf::IntRect(
                { texX,
                10 },
                { 5,
                int(teleportTex.getSize().y) }
            ));

        }

        if (side == 1)
            column.setFillColor(sf::Color(180, 180, 180));

        window.draw(column,&asciShader);
    }

    for (int i = 0; i < npcs.size(); i++) {
        double spriteX = npcs[i].x - posX;
        double spriteY = npcs[i].y - posY;

        double invDet = 1.0 / (planeX * dirY - dirX * planeY);
        if (npcs[i].pong) {
            pg.startPong(pls, pongWindow, pongText);
        }
        double transformX = invDet * (dirY * spriteX - dirX * spriteY);
        double transformY = invDet * (-planeY * spriteX + planeX * spriteY);
        if (npcs[i].follow) {
            npcs[i].x = int(posX) - 1;
            npcs[i].y = int(posY) - 1;
            if (map[int(npcs[i].y)][int(npcs[i].x)] == 1) {
                npcs[i].x = int(posX) + 1;
                npcs[i].y = int(posY) + 1;
            }
        }
        if (transformY > 0)
        {
            if (npcs[i].isAlive) {
                int spriteScreenX =
                    int((screenWidth / 2) * (1 + transformX / transformY));

                int spriteHeight = abs(int(screenHeight / transformY));
                int drawStartY = -spriteHeight / 2 + screenHeight / 2;
                int drawEndY = spriteHeight / 2 + screenHeight / 2;

                if (drawStartY < 0) drawStartY = 0;
                if (drawEndY >= screenHeight) drawEndY = screenHeight - 1;

                int spriteWidth = spriteHeight;
                int drawStartX = -spriteWidth / 2 + spriteScreenX;
                int drawEndX = spriteWidth / 2 + spriteScreenX;

                if (drawEndX >= screenWidth) drawEndX = screenWidth - 1;

                sf::Sprite sprite(*npcs[i].texture);
                sprite.setPosition(
                    sf::Vector2f(float(drawStartX), float(drawStartY))
                );

                sprite.setScale(Vector2f(
                    float(drawEndX - drawStartX) / npcs[i].texture->getSize().x,
                    float(drawEndY - drawStartY) / npcs[i].texture->getSize().y)
                );


                if (transformY > 0 &&
                    spriteScreenX >= 0 &&
                    spriteScreenX < screenWidth &&
                    transformY < zBuffer[spriteScreenX])
                {
                    window.draw(sprite);
                }
                // NPC INTERACT
                if (abs(npcs[i].x - posX) <= 0.5f && abs(npcs[i].y - posY) <= 0.5f) {
                    if (!pls.isInteracting && !npcs[i].attacked) {
                        testText.setString(npcs[i].Name + "\n Press E to Interact");
                        testText.setCharacterSize(24);
                        testText.setPosition({ screenWidth / 2, screenHeight / 2 });
                        testText.setFillColor(sf::Color::Red);
                        window.draw(testText);
                    }
                    if (!interactLayout)
                    {
                        interactLayout = tgui::VerticalLayout::create();
                        interactLayout->setSize("50%", "30%");
                        interactLayout->setPosition("50% - width / 2", "50% - height / 2");
                        interactLayout->setVisible(false);
                        gui.add(interactLayout);
                        auto editBoxUsername = tgui::EditBox::create();
                        editBoxUsername->setSize("20%", 10);
                        editBoxUsername->setDefaultText("test");
                        interactLayout->add(editBoxUsername);
                        auto button = tgui::Button::create("Send");
                        button->setSize("20%", 10);
                        int npcId = currentNpcId;
                        button->onPress([this, &gui, &pls, &eq, &pongWindow, &pongText, &pg, &dropWindow, npcId,editBoxUsername] {
                            tgui::String text = editBoxUsername->getText(); 
                            textRequest(text, gui, pls, eq, pongWindow, pongText, pg, dropWindow, currentNpcId);
                            cout << "\n id text req: " << currentNpcId;
                            });
                        interactLayout->add(button);
                        auto exitButton = tgui::Button::create("Exit");
                        exitButton->setSize("20%", 10);
                        exitButton->onPress([&] {
                            pls.isInteracting = false;
                            interactLayout->setVisible(false);
                            });

                        interactLayout->add(exitButton);
                    }
                    if (Keyboard::isKeyPressed(Keyboard::Key::E) && !pls.isInteracting)
                    {
                        currentNpcId = i;
                        cout << currentNpcId;
                        pls.isInteracting = true;
                        interactLayout->setVisible(true);
                    }
                }
            }
       }

    }
 
  if (map[int(posY) - 1][int(posX)] == 3) {
        doorsInteraction(int(posX), int(posY) - 1, window);
    }
    else if (map[int(posY) + 1][int(posX)] == 3) {
        doorsInteraction(int(posX), int(posY) + 1, window);
    }
    else if (map[int(posY)][int(posX) + 1] == 3) {
        doorsInteraction(int(posX) + 1, int(posY), window);
    }
    else if (map[int(posY)][int(posX) - 1] == 3) {
        doorsInteraction(int(posX) - 1, int(posY), window);
    }
    if (map[int(posY) - 1][int(posX)] == 4) {
        chestInteraction(int(posX), int(posY) - 1, window, eq, dropWindow, pls);
    }
    else if (map[int(posY) + 1][int(posX)] == 4) {
        chestInteraction(int(posX), int(posY) + 1, window, eq, dropWindow, pls);
    }
    else if (map[int(posY)][int(posX) + 1] == 4) {
        chestInteraction(int(posX) + 1, int(posY), window, eq, dropWindow, pls);
    }
    else if (map[int(posY)][int(posX) - 1] == 4) {
        chestInteraction(int(posX) - 1, int(posY), window, eq, dropWindow, pls);
    }
    if (map[int(posY) - 1][int(posX)] == 5) {
        exitInteraction(int(posX), int(posY) - 1, window, eq, dropWindow, pls, stateGame, stateMap);
    }
    else if (map[int(posY) + 1][int(posX)] == 5) {
        exitInteraction(int(posX), int(posY) + 1, window, eq, dropWindow, pls, stateGame, stateMap);
    }
    else if (map[int(posY)][int(posX) + 1] == 5) {
        exitInteraction(int(posX) + 1, int(posY), window, eq, dropWindow, pls, stateGame, stateMap);
    }
    else if (map[int(posY)][int(posX) - 1] == 5) {
        exitInteraction(int(posX) - 1, int(posY), window, eq, dropWindow, pls, stateGame, stateMap);
    }

   if (!pls.isInteracting ) {
        if (Keyboard::isKeyPressed(Keyboard::Key::W))
        {
            if (map[int(posY)][int(posX + dirX * moveSpeed)] == 0)
                posX += dirX * moveSpeed;

            if (map[int(posY + dirY * moveSpeed)][int(posX)] == 0)
                posY += dirY * moveSpeed;
        }
        if (Keyboard::isKeyPressed(Keyboard::Key::S))
        {
            if (map[int(posY)][int(posX - dirX * moveSpeed)] == 0)
                posX -= dirX * moveSpeed;

            if (map[int(posY - dirY * moveSpeed)][int(posX)] == 0)
                posY -= dirY * moveSpeed;
        }
        if (Keyboard::isKeyPressed(Keyboard::Key::D))
        {
            double oldDirX = dirX;
            dirX = dirX * cos(-rotSpeed) - dirY * sin(-rotSpeed);
            dirY = oldDirX * sin(-rotSpeed) + dirY * cos(-rotSpeed);
            double oldPlaneX = planeX;
            planeX = planeX * cos(-rotSpeed) - planeY * sin(-rotSpeed);
            planeY = oldPlaneX * sin(-rotSpeed) + planeY * cos(-rotSpeed);
        }
        if (Keyboard::isKeyPressed(Keyboard::Key::A))
        {
            double oldDirX = dirX;
            dirX = dirX * cos(rotSpeed) - dirY * sin(rotSpeed);
            dirY = oldDirX * sin(rotSpeed) + dirY * cos(rotSpeed);
            double oldPlaneX = planeX;
            planeX = planeX * cos(rotSpeed) - planeY * sin(rotSpeed);
            planeY = oldPlaneX * sin(rotSpeed) + planeY * cos(rotSpeed);
        }
    }
}




