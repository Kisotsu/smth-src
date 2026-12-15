#pragma once
#include "main.h"
#include "raycaster.h"
class miniMap

{

public:
    CircleShape playerShape;
    void mapInit();
    void mapDraw(RenderWindow& window, float posX, float posY, double dPosX, double dPosY);
    Vector2f playerShapepos() {
        return Vector2f(int(posXx), int(posYy));
    }
    private:
        struct mapData {
            bool entered = false;
            int x; 
            int y;
        };
        vector<mapData> vecMD;
        int posXx;
        int posYy;
        View view1;
        CircleShape renderMap;
        vector<RectangleShape>mapSqr;
        RectangleShape sqr;
        raycaster rc;
        string shaderAddress = "shader.frag";
        Shader shader{};
};

