#include "PhotoResizer.h"
#include "main.h"
#include "raycaster.h"
#include "miniMap.h"
#include "equipment.h"
#include "pong.h"
#include "mapSys.h"
#include "MoneyChart.h"
#include "imgui.h"
#include "imgui-SFML.h"

#define Max_Digits 10
int main()
{
    sf::ContextSettings contextSettings;
    contextSettings.antiAliasingLevel = 0u;
    RenderWindow window(sf::VideoMode({ screenWidth, screenHeight }), "Game", Style::Default, State::Windowed, contextSettings);
    window.setFramerateLimit(60);
    ImGui::SFML::Init(window);
    void updateTextSize();
    RenderWindow mapWindow(sf::VideoMode({ 256, 256 }), "Map", Style::Titlebar);
    mapWindow.setPosition({ 50, 50 });
    RenderWindow eqWindow(sf::VideoMode({ 256, 512 }), "Equipment", Style::Titlebar);
    RenderWindow chatWindow(sf::VideoMode({ 730, 256 }), "Pong", Style::Titlebar);
    RenderWindow moneyChartWindow(sf::VideoMode({ 730, 256 }), "Market", Style::Titlebar);
    RenderWindow dropWindow;
    RenderWindow mapPopUpWindow(sf::VideoMode({ 460, 156 }), "Confirmation", Style::Close);
    mapPopUpWindow.setVisible(false);
    sw::Crosshair crosshair(sf::Color::Green, sf::Color::Red, chatWindow);
    dropWindow.setActive(false);
    PhotoResizer pr;
    eqWindow.setPosition({ 1490, 50 });
    chatWindow.setPosition({ window.getPosition().x,800});
    raycaster rc;
    miniMap mp;
    equipment eq;
    player pls; 
    pong Pong;
    MoneyChart mc;
    mapSys mpS;
    Font pongFont;
    bool stateGame = false;
    bool stateMap = true;
    bool stateStore = false;
    cout << stateGame << endl << stateMap;
    mpS.mapSysInit(window);
    mp.mapInit();
    moneyChartWindow.setPosition({ 600, 0 });
    vector<array<Vertex, 2Ui64>> lines;
    mc.chartInit(moneyChartWindow, lines);
    sw::ProgressBar progressBar{};
    progressBar.setShowBackgroundAndFrame(true);
    progressBar.setPosition((sf::Vector2f(window.getSize()) - progressBar.getSize()) / 2.f);
    bool isIncreasing{ true };
    sf::Clock clockBar{};
    float previousTime{ 0.f };
    if (!pongFont.openFromFile("Game/Fonts/1.otf")) {
        cerr << "Failed to load font";
    }
    Text pongText(pongFont);
    Text mapText(pongFont);
    pls.PlayerInit();
    rc.texturesInit();
    Clock deltaClock;
    tgui::Gui gui{ window };
    tgui::Gui eqGui{ eqWindow };
    tgui::Gui mapPopUpGui{ mapPopUpWindow };
    tgui::Gui chatGui{ chatWindow };


    eq.equipmentInit(eqGui, eqWindow, pls);
    bool isImGui = false;
    Pong.managePong(pls, chatWindow);
    sw::BitmapFont bitFont;
    sw::BitmapText bitText;
    sf::Texture fontTexture;
    if (!fontTexture.loadFromFile("Game/Textures/Texts/01.png")) 
    {
        std::cerr << "Could not load font texture." << std::endl;
        return EXIT_FAILURE;
    }

    bitFont.setExternalTexture(fontTexture);
    bitFont.setNumberOfTilesPerRow(16u);
    bitFont.setDefaultTextureRect({ { 0, 0 }, { 8, 8 } });
    bitText.setBitmapFont(bitFont);
    bitText.setString("Pozdrawiam");
    FloatRect bitTextFR = bitText.getLocalBounds();
    bitText.setOrigin({ bitTextFR.size.x / 2, bitTextFR.size.y / 2 });
    bitText.setScale({ 3, 3 });
    bitText.setPosition(Vector2f{ float(window.getSize().x) / 2, float(window.getSize().y) / 2 - 50});
    sw::Starfield3d starfield(sf::Vector2f(window.getSize()));
    starfield.setFrontScale(5.f);
    sf::Clock clockStar;
    const float speed{ 300.f };
    pr.resizePictures();
    eq.getRandomItemFromList(dropWindow, pls);
    View view2;
    int clicked = 0;
    view2.setSize({ window.getView().getSize().x, window.getView().getSize().y });
    view2.setCenter({ window.getView().getCenter().x, window.getView().getCenter().y });
    
        while (window.isOpen())
        {
            eq.getPlayerStats(pls, pls.MoneyValue);
            eq.itemList(pls);
            float deltaTime = deltaClock.restart().asSeconds();
        
            while (const std::optional event = window.pollEvent())
            {
                ImGui::SFML::ProcessEvent(window, *event);
                gui.handleEvent(*event);
                if (event->is<sf::Event::Closed>())
                    window.close();
            }
            while (const std::optional event = eqWindow.pollEvent())
            {
                eqGui.handleEvent(*event);

                if (event->is<sf::Event::Closed>())
                    eqWindow.close();
            } 
            while (const std::optional event = chatWindow.pollEvent())
            {

                chatGui.handleEvent(*event);
                if (event->is<sf::Event::Closed>())
                    chatWindow.close();
            }
            while (const std::optional event = dropWindow.pollEvent())
            {

                if (event->is<sf::Event::Closed>())
                    dropWindow.close();
            }
            while (const std::optional event = mapPopUpWindow.pollEvent())
            {

                if (event->is<sf::Event::Closed>())
                    mapPopUpWindow.close();
            }
            while (const std::optional event = moneyChartWindow.pollEvent())
            {

                if (event->is<sf::Event::Closed>())
                    moneyChartWindow.close();
            }
            moneyChartWindow.clear();

            mc.chartSystem(moneyChartWindow, lines, pls);

            moneyChartWindow.display();

            if (!pr.isResizing) {
            


                if (stateGame) {
                    window.setView(view2);
                    const float time{ clockStar.getElapsedTime().asSeconds() };
                    const float frameTime{ time - previousTime };
                    previousTime = time;
                    starfield.move({ frameTime * 100.f * -std::cos(time), 0.f, frameTime * 300.f * std::sin(time) });
                    gui.onViewChange([&gui] {  const float windowHeight = gui.getView().getRect().height;
                    gui.setTextSize(static_cast<unsigned int>(0.07f * windowHeight)); });
                    Vector2f ps = mp.playerShapepos();
                    float posDif = sqrt(pow((rc.npcs.back().x - rc.posX), 2) + (pow((rc.npcs.back().y - rc.posY), 2)));

                    ImGui::SFML::Update(window, deltaClock.restart());
                    ImGui::Begin("Game");
                    ImGui::Text("PlayerPosX = %f", rc.posX);
                    ImGui::Text("PlayerPosY = %f", rc.posY);
                    ImGui::Text("Npc pos dif = %f", posDif);
                    ImGuiIO& io = ImGui::GetIO();

                    ImGui::Text("FPS: %.1f (%.3f ms/frame)", io.Framerate, 1000.0f / io.Framerate);

                    ImGui::End();
                    window.clear();
                    
                    mapWindow.clear();
                    chatWindow.clear();
                    eqWindow.clear();
                    window.draw(starfield);
                    rc.rayCaster(deltaTime, window, ps, gui, pls, eq, chatWindow, pongText, Pong, dropWindow, stateGame, stateMap);
                    rc.getExitCords();
                    int hej = int(rc.posX);
                    int hej2 = int(rc.posY);
                    eq.equipmentMenu(eqWindow, eqGui);
                    mp.mapDraw(mapWindow, hej, hej2, rc.posX, rc.posY);
                    Pong.drawPong(pls, chatWindow, pongText);
                    chatWindow.draw(crosshair);
                    gui.draw();
                    eqGui.draw();
                    chatGui.draw();
                    ImGui::SFML::Render(window);


                    eqWindow.display();
                    chatWindow.display();
                    window.display();

                    mapWindow.display();
                }
                if (stateMap) {
                    ImGui::SFML::Update(window, deltaClock.restart());
                    ImGui::Begin("Map Debug");
                    if (ImGui::Button("Teleport to closest Dung")) {
                        mpS.movePlayerToClosestInt();
                    }
                    ImGui::End();
                    window.clear();
                    window.setView(mpS.view1);
                    mpS.interactablePlaceDraw(window, stateMap, stateGame, mapText, mapPopUpGui, mapPopUpWindow, rc);
                    mpS.movement(window);
                    ImGui::SFML::Render(window);
                    window.display();

                }
            }

            else {
                const float frame{ clockBar.restart().asSeconds() * 0.3f };
                const float target{ isIncreasing ? progressBar.getRatio() + frame : progressBar.getRatio() - frame };
                if (target < pr.maxNum)
                    isIncreasing = true;
                else if (target > pr.startNum)
                    isIncreasing = false;
                progressBar.setRatio(target);
                window.clear();
                window.draw(progressBar);
                window.draw(bitText);
                window.display();
            }

    }
    ImGui::SFML::Shutdown();

}