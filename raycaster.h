#pragma once
#include "main.h"
#include "equipment.h"
#include "pong.h"

#define mapWidth 8
#define mapHeight 8
#define screenHeight 480
#define screenWidth 960
#define texWidth 64
#define texHeight 64
class raycaster
{

public:
    vector<RectangleShape>stripe;
    RectangleShape returnRect() {
        for (int i = 0; i < stripe.size(); i++)
            return stripe[i];
    }
    struct spriteNpc {
        int id;
        double x;
        double y; 
        string Name;
        bool follow;
        int HP;
        int damage;
        bool attacked = false;
        bool isAlive = true;
        sf::Texture* texture;
        bool pong = false;
    };
    vector<spriteNpc> npcs;
    //int map[mapWidth][mapHeight] = {
    //    {1,1,1,1,1,1,1,1},
    //    {1,4,0,0,0,0,0,1},
    //    {1,1,1,3,1,1,1,1},
    //    {1,0,0,0,0,0,0,1},
    //    {1,0,0,0,0,0,0,1},
    //    {1,0,0,0,0,0,5,1},
    //    {1,0,0,0,0,0,0,1},
    //    {1,1,1,1,1,1,1,1},
    //};
    vector<vector<int>> map;

    Shader asciShader;

    void rayCaster(float deltaTime, RenderWindow &window, Vector2f PlayerPosMap, tgui::Gui &gui, player& pls, equipment& eq, RenderWindow& pongWindow, Text& pongText, pong& pg, RenderWindow& dropWindow, bool &stateGame, bool& stateMap);
    int exitPosX = 0;
    int mapXx = 0;
    int mapYy = 0;
    void getExitCords();
    spriteNpc npc1;
    spriteNpc npc2;
    void texturesInit();
    double posX = 4.0;
    double posY = 4.0;
    double perpWallDist;
    void buttonChangeInteraction(bool state, player& pls);
    void textRequest(const tgui::String& enteredText, tgui::Gui& gui, player& pls, equipment& eq, RenderWindow& pongWindow, Text& pongText, pong& pg, RenderWindow& dropWindow, int npcId);
    void attackNpc(int npcId, player& pls, equipment& eq, RenderWindow& dropWindow);
    void teleportInteraction();
    void doorsInteraction(int x, int y, RenderWindow& window); 
    void exitInteraction(int x, int y, RenderWindow& window, equipment& eq, RenderWindow& dropWindow, player& pls, bool& stateGame, bool&stateMap);
    void chestInteraction(int x, int y, RenderWindow& window, equipment& eq, RenderWindow& dropWindow, player& pls);
private:
    int currentNpcId = -1;
    int attackCurrentNpcId = -1;
    tgui::String enteredText;
    tgui::VerticalLayout::Ptr interactLayout;
    tgui::VerticalLayout::Ptr attackInteractLayout;
   
    float speed;
    double dirX = -1, dirY = 0;
    double planeX = 0, planeY = 0.66;
    Angle angleDeg;
    double moveSpeed = 0.0;
    double rotSpeed = 0.0;
    sf::Texture wallTexture;
    sf::Texture doorsTexture;
    sf::Texture chestTexture;
    sf::Texture npcTexture;
    sf::Texture npc2Texture;
    sf::Texture teleportTex;
    SoundBuffer doorOpenSfx;
    std::unique_ptr<sf::Sound> doorOpen;
    SoundBuffer chestOpenSfx;
    std::unique_ptr<sf::Sound> chestOpen;
    std::unique_ptr<sf::Font> interActionFont;
    std::unique_ptr<sf::Text> interActionText;
    Font testFont2;

    Color color = Color::Red;
};

