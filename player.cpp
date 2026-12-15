#include "player.h"

void player::playerTakeDamage(int Amount)
{
	HP -= Amount;
	if (HP <= 0)
		abort();
}

void player::playerAddHealth(int Amount)
{
	HP += Amount;
	if (HP > maxHP) {
		HP = maxHP;
		return;
	}
}
void player::playerTakeMoney(int Amount)
{
	if (Money < Amount)
		return;
	Money -= Amount;
}

void player::playerAddMoney(int Amount)
{
	Money += Amount;
}

void player::moneyModif(float Amount)
{
	Amount = Amount / 100;
	MoneyValue = (Money * Amount);
}

void player::PlayerInit() {
	HP; 
	Money;
	damage; 
	MoneyValue;
	PlayerNameSet;
	isInteracting = false;
}
