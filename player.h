#pragma once
#include "main.h";


class player {
	public:
		void playerTakeDamage(int Amount);
		void playerAddHealth(int Amount);
		void playerTakeMoney(int Amount);
		bool isInteracting; 
		int addDamage = 0;
		int HP = 100;
		int maxHP = 100;
		int damage = 10;
		int hitChance = 50;
		int Money = 100;
		int MoneyValue = 100;
		void playerAddMoney(int Amount);
		void moneyModif(float Amount);
		void PlayerInit();
		std::string PlayerNameSet = "Player";
		int& getHP()
		{
			return HP;
		}

	private:
};
