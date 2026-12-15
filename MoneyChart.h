#pragma once
#include "main.h"


using namespace sf;
using namespace std;

class MoneyChart
{

	private: 
		RectangleShape basePriceLine;
		Clock moneyResetClock;
		float valueToChange;
	public: 
		float moneyMod;
		void chartInit(RenderWindow& window, vector<array<Vertex, 2Ui64>>& lines);
		void chartSystem(RenderWindow& windowm, vector<array<Vertex, 2Ui64>>& lines, player& ps);
};

