#include "equipment.h"

void equipment::setEquipmentStats(player& pls, int itemIndex)
{
	pls.damage -= pls.addDamage;
	pls.addDamage = ownedItemsList[itemIndex].addDamage;
	pls.damage += pls.addDamage;
}


void equipment::getPlayerStats(player& pls, int &value)
{
	playerHP = pls.HP;
	HPStatText->setText(tgui::String("HP: " +  to_string(pls.HP)));
	MoneyStatText->setText(tgui::String("Money: " +  to_string(pls.Money) + " Valued at: " + to_string(pls.MoneyValue)));
	playerName->setText(tgui::String("Name: " + tgui::String(pls.PlayerNameSet)));
	damageStatText->setText(tgui::String("Damage: " + to_string(pls.damage)));
}
void equipment::equipmentInit(tgui::Gui& eqGui, RenderWindow &window, player &pls)
{
	eqGui.setOverrideMouseCursor(tgui::Cursor::Type::Hand);
	playerHP = pls.HP;
	/*Texture item1Tex; 
	item1Tex.loadFromFile("Game/Textures/Items/1.png");
	Texture item2Tex;
	item2Tex.loadFromFile("Game/Textures/Items/2.jpg");*/
	struct playerItems item1 {
		"Item1",
			"Weapon",
			1,
			1,
			"Game/Textures/Items/1.png",
			"Game/Textures/Items/Sprites_64/1.png",
	};
	struct playerItems item2 {
		"Item2",
			"Weapon",
			2,
			2,
			"Game/Textures/Items/2.jpg",
			"Game/Textures/Items/Sprites_64/2.jpg",
	};
	struct playerItems item3 {
		"Item3",
			"Weapon",
			3,
			3,
			"Game/Textures/Items/Sprites_64/2.jpg",
	};
	struct playerItems item4 {
		"Item4",
			"Weapon",
			4,
			4,
			"Game/Textures/Items/1.png",
			"Game/Textures/Items/Sprites_64/2.jpg",
	};
	struct playerItems item5 {
		"Item5",
			"Weapon",
			55,
			55,
			"Game/Textures/Items/1.png",
			"Game/Textures/Items/Sprites_64/2.jpg",
	};
	struct playerItems healItem1 {
		"Item1",
			"Heal",
			0,
			50,
			"Game/Textures/Items/1.png",
			"Game/Textures/Items/Sprites_64/2.jpg",
	};
	itemsList.push_back(item1);
	itemsList.push_back(item2);
	itemsList.push_back(item3);
	itemsList.push_back(item4);
	itemsList.push_back(item5);
	itemsList.push_back(healItem1);
	ownedItemsList.push_back(item1);


	tabs->add("Inventory");
	tabs->add("Equip");
	tabs->add("Stats");
	tabs->setPosition("50% - width / 2", "0");
	tabs->setSize("100%", "7%");
	tabs->getRenderer()->setTextColor(tgui::Color::Black);
	eqGui.add(tabs);

	tgui::Panel::Ptr panel1 = tgui::Panel::create();
	panel1->setSize("90%", "80%");
	panel1->setPosition("50% - width / 2", "50% - height / 2");
	eqGui.add(panel1, "FirstPanel");
	comboBox = tgui::ComboBox::create();
	comboBox->setSize(120, 21);

	comboBox->setSelectedItemByIndex(0);
	comboBox->setPosition(100, 100);
	comboBox->onItemSelect([&,this](int index) {
		setEquipmentStats(pls, index);
		});

	tgui::Panel::Ptr panel2 = tgui::Panel::copy(panel1);
	tgui::Panel::Ptr panel3 = tgui::Panel::copy(panel1);
	eqGui.add(panel2, "SecondPanel");
	panel2->add(comboBox);
	eqGui.add(panel3, "ThirdPanel");
	auto statsColumn = tgui::VerticalLayout::create();
	statsColumn->setSize("100%", "100%");
	statsColumn->addSpace(1);
	playerName = tgui::Label::create();
	playerName->setTextSize(18); 
	playerName->getRenderer()->setTextColor(tgui::Color::Black);
	damageStatText = tgui::Label::create();
	damageStatText->setTextSize(15);
	damageStatText->getRenderer()->setTextColor(tgui::Color::Black);
	HPStatText = tgui::Label::create();
	HPStatText->setTextSize(15);
	HPStatText->getRenderer()->setTextColor(tgui::Color::Black);
	MoneyStatText = tgui::Label::create();
	MoneyStatText->setTextSize(15);
	MoneyStatText->getRenderer()->setTextColor(tgui::Color::Black);
	panel3->add(statsColumn);
	statsColumn->add(playerName);
	statsColumn->add(damageStatText);
	statsColumn->add(HPStatText);
	statsColumn->add(MoneyStatText);
	grid = tgui::Grid::create();
	grid->setSize("90%", "90%");
	grid->setPosition("50% - width / 2", "0%");
	panel1->add(grid);

	grid->setWidgetPadding(row, col, { 10, 10});
	
}

void equipment::itemList(player &pls)
{
	

}
void equipment::getRandomItemFromList(RenderWindow &dropWindow, player& pls)
{
	if (!itemsList.empty()) {
		random_device rd;
		mt19937 gen(rd());
		uniform_int_distribution<int> distrib(0, itemsList.size() - 1);
		int itemIndex = distrib(gen);
		ownedItemsList.push_back(itemsList[itemIndex]);
		addEquipmentOnDrop(ownedItemsList.size() - 1, dropWindow, pls);
	}
	else {
		cerr << "List empty";
	}
}

void equipment::showDropPopUp(int i, RenderWindow &dropWindow,Text &textDropText)
{
	Texture texture{};

	if (!texture.loadFromFile(ownedItemsList[i].itemSprite64)) {

		cerr << "Failed to load texture for item: " << i;
	};
	//Texture tex(itemTexture);
	Sprite sprt(texture);
	sw::SpinningCard spinCard(sprt);
	spinCard.setOrigin({ 16, 16 });
	spinCard.setPosition({ 64,32 });
	sf::RenderWindow dropWindow1(
		sf::VideoMode({ 128, 128 }),
		"Item Dropped: " + ownedItemsList[i].Name,
		sf::Style::Titlebar | sf::Style::Close
	);
	Clock spinClock{};

	while (dropWindow1.isOpen())
	{
		while (const std::optional event = dropWindow1.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				dropWindow1.close();
		}
		spinCard.spin(sf::degrees(spinClock.getElapsedTime().asSeconds() * 200.f));
		
		dropWindow1.clear();
		dropWindow1.draw(spinCard);
		dropWindow1.draw(textDropText);
		dropWindow1.display();
	}
}

void equipment::addEquipmentOnDrop(int i, RenderWindow &window, player &pls)
{
	rectShape.setSize({ 64, 64 });
	rectShape.setOrigin({ rectShape.getSize().x / 2, rectShape.getSize().y / 2 });
	rectShape.setPosition(Vector2f{ 64,32 });
	Font testFont;
	testFont.openFromFile("Game/Fonts/1.otf");
	Text dropText(testFont);
	dropText.setString("Item Dropped: \n" + ownedItemsList[i].Name);
	dropText.setCharacterSize(18);
	dropText.setPosition({ 64, 64 + 12 });
	dropText.setFillColor(sf::Color::Red);
	FloatRect rc = dropText.getLocalBounds();
	dropText.setOrigin({ rc.size.x / 2, rc.size.y / 2 });
	showDropPopUp(i, window, dropText);
	comboBox->removeAllItems();

	for (int index = 0; index < ownedItemsList.size(); index++)
	{
		auto& item = ownedItemsList[index];
		if (ownedItemsList[index].type == "Weapon") {
			comboBox->addItem(ownedItemsList[index].Name);
		}
		auto toolTip = tgui::Label::create();

		if (item.type == "Heal")
		{
			toolTip->setText(item.Name + "\n Heal " + std::to_string(item.addHP));
		}
		else if (item.type == "Weapon")
		{
			toolTip->setText(item.Name +
				"\n Damage: " + std::to_string(item.addDamage) +
				"\n Health: " + std::to_string(item.addHP));
		}
		toolTip->getRenderer()->setBackgroundColor(tgui::Color::White);
		toolTip->getRenderer()->setBorderColor(tgui::Color::Black);
		toolTip->getRenderer()->setBorders(2);

		auto card = tgui::Panel::create({ 64, 84 });
		card->setToolTip(toolTip);

		if (item.type == "Heal")
		{
			card->onDoubleClick([this, index, card, &pls]
				{
					if (index < ownedItemsList.size())
					{
						pls.playerAddHealth(ownedItemsList[index].addHP);
						ownedItemsList.erase(ownedItemsList.begin() + index);
						grid->remove(card);
					}
				});
		}

		auto column = tgui::VerticalLayout::create();
		column->setSize("100%", "100%");
		column->addSpace(2);
		card->add(column);
		pic = tgui::Picture::create(tgui::Texture(item.itemIcon));
		pic->setSize(32, 32);
		column->add(pic);
		auto lbl = tgui::Label::create(item.Name);
		lbl->setHorizontalAlignment(tgui::HorizontalAlignment::Center);
		lbl->getRenderer()->setTextColor(tgui::Color::Black);
		column->add(lbl);
		grid->addWidget(card, row, col);
		col++;
		if (col == 3)
		{
			col = 0;
			row++;
		}
	}
}

void equipment::equipmentMenu(RenderWindow& window, tgui::Gui &eqGui)
{
	if (tabs->getSelected() == "Inventory") {
		eqGui.get("FirstPanel")->setVisible(true);
		eqGui.get("ThirdPanel")->setVisible(false);
		eqGui.get("SecondPanel")->setVisible(false);
	}
	else if (tabs->getSelected() == "Equip") {
		eqGui.get("FirstPanel")->setVisible(false);
		eqGui.get("SecondPanel")->setVisible(true);
		eqGui.get("ThirdPanel")->setVisible(false);

	}
	else if (tabs->getSelected() == "Stats") {
		eqGui.get("FirstPanel")->setVisible(false);
		eqGui.get("SecondPanel")->setVisible(false);
		eqGui.get("ThirdPanel")->setVisible(true);
	}
}


