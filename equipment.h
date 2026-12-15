#include "main.h"
#include <TGUI/Widgets/ComboBox.hpp>

#pragma once
class equipment
{
public:
	tgui::Gui eqGui;
	struct playerItems {
		std::string Name = "";
		std::string type = "";
		int addDamage = 0;
		int addHP = 0;
		std::string itemIcon = "";
		std::string itemSprite64 = "";
	};
	RectangleShape rectShape;
	RenderWindow dropWindow;
	Texture itemTexture;
	Image sprtImage;
	void itemList(player& pls);
	void getRandomItemFromList(RenderWindow& dropWindow, player& pls);
	void getPlayerStats(player& ps, int& value);
	int playerHP;
	vector<playerItems> itemsList;
	vector<playerItems> ownedItemsList;
	tgui::Label::Ptr HPStatText;
	tgui::Label::Ptr MoneyStatText;
	tgui::Picture::Ptr pic;
	tgui::Label::Ptr lbl;
	tgui::Label::Ptr toolTip;
	tgui::Grid::Ptr grid;
	int row = 0;
	int col = 0;
	tgui::Label::Ptr playerName;
	tgui::Label::Ptr damageStatText;
	void equipmentMenu(RenderWindow& window, tgui::Gui& gui);
	void equipmentInit(tgui::Gui& gui, RenderWindow& window, player &pls);
	tgui::Tabs::Ptr tabs = tgui::Tabs::create();
	tgui::Panel::Ptr card;
	void showDropPopUp(int i, RenderWindow& dropWindow, Text& textDropText);
	void addEquipmentOnDrop(int i, RenderWindow& window, player& pls);
	void setEquipmentStats(player& pls, int itemIndex);
	tgui::ComboBox::Ptr comboBox;
private:
};

