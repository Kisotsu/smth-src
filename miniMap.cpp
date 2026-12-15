#include "miniMap.h"
RenderTexture mapRT({ 256, 256 });

void miniMap::mapInit() {
    for (int y = 0; y < mapHeight; y++){
        for (int x = 0; x < mapWidth; x++)
        {
          
           
        }
    }
}


void miniMap::mapDraw(RenderWindow& window, float posX, float posY, double dPosX, double dPosY)
{
    if (shader.loadFromFile(shaderAddress, Shader::Type::Fragment)) {
    };
 
    mapRT.clear(Color::Transparent);
    view1 = View();
    renderMap.setRadius({ float(window.getSize().x / 2) });
    renderMap.setOrigin({ float(renderMap.getRadius()), float(renderMap.getRadius()) });
    renderMap.setPosition({ float(window.getSize().x / 2), float(window.getSize().y / 2) });
    view1.setCenter({ float(posX),float(posY) });
    window.setView(view1);
    mapRT.setSmooth(true);
    playerShape.setRadius(10.f);
    playerShape.setOrigin({ playerShape.getRadius(), playerShape.getRadius() });
    float winX = window.getSize().x / 7;
    float winY = window.getSize().y / 7; sqr.setSize({ winX,winY });
   
    sqr.setOrigin({ sqr.getSize().x / 2, sqr.getSize().y / 2 });

    int y = 0;
    for (y; y < rc.map.size(); y++)
    {
        for (int x = 0; x < rc.map[y].size(); x++)
        {
            if (rc.map[y][x] == 1)
            {
                sqr.setFillColor(Color::White);
            }
            else if (rc.map[y][x] == 2) {
                sqr.setFillColor(Color::Cyan);
            }
            else {
                sqr.setFillColor(Color::Transparent);
                sqr.setOutlineColor(Color::White);
            }
            sqr.setPosition({ (float)x * sqr.getSize().x, float(y) * sqr.getSize().y });
            window.draw(sqr);
        }
    }
    posXx = int(posX * sqr.getSize().x);
    posYy = int(posY * sqr.getSize().y);
    playerShape.setPosition({ float(posXx),float(posYy) });

    window.draw(playerShape);
}
