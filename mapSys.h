#pragma once
#include "main.h"
#include "storeSys.h"
#include "equipment.h"
#include "raycaster.h";
class mapSys
{
	private: 
		CircleShape playerShape;
		RectangleShape rectiP;
		RectangleShape renderOv;
		Shader asciShader;
		bool EPressed;
		sf::Vector2f round(const sf::Vector2f vector)
		{
			return sf::Vector2f{ std::round(vector.x), std::round(vector.y) };
		}
		Texture playerMapTexture;
	public:
		struct iP {
			Vector2f pos;
			int type;
			RectangleShape rectiP;
			int mapVecId;
			vector<vector<int>> map;
		};
		struct store {
			Vector2f pos;
			RectangleShape rectiP;
			vector<int> itemsId;
		};
		vector<Vector2f> allZeroPos;
		vector<iP> iPVec;
		View view1;
		bool isMovePlayerPressed = false;
		void buttonSelection(bool answer, bool& stateMap, bool& stateGame, RenderWindow& window, int mapId, raycaster& rc);
		void mapPopUp(RenderWindow& window, bool& stateMap, bool& stateGame, Text& text, tgui::Gui& gui, RenderWindow& mapPopUpWindow, int mapId, raycaster& rc);
		void interactablePlaceDraw(RenderWindow& window, bool& stateMap, bool& stateGame, Text& text, tgui::Gui& gui, RenderWindow& mapPopUpWindow, raycaster& rc);
		void interactablePlace();
		void mapStore();
		void mapSysInit(RenderWindow& window);
		void movePlayerToClosestInt();
		void movement(RenderWindow &window);
};
