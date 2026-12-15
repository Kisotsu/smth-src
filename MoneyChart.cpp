#include "MoneyChart.h"

void MoneyChart::chartInit(RenderWindow& window, vector<array<Vertex, 2Ui64>> &lines)
{
	moneyResetClock.start();
	int winX = window.getSize().x;
	int winY = window.getSize().y;
	basePriceLine.setSize({ float(winX), 1.f });
	basePriceLine.setOrigin({ basePriceLine.getSize().x / 2, basePriceLine.getSize().y / 2 });
	basePriceLine.setPosition({ float(winX) / 2, float(winY) / 2 });

	std::array line =
	{
		sf::Vertex{sf::Vector2f(0, 128)},
		sf::Vertex{sf::Vector2f(0, 128)}
	};
	line.begin()->color = Color::Green;
	lines.push_back(line);

}

void MoneyChart::chartSystem(RenderWindow& windowm, vector<array<Vertex, 2Ui64>>& lines, player& ps)
{

	srand(time(NULL));

	std::random_device rseed;
	std::mt19937 rng(rseed());
	std::uniform_int_distribution<int> dist(-10, 10);
	if (moneyResetClock.getElapsedTime().asSeconds() >=5.f) {
		valueToChange = dist(rng);

			std::array line = {
				sf::Vertex{sf::Vector2f(lines[lines.size() - 1].rbegin()->position.x, lines[lines.size() - 1].rbegin()->position.y)},
				sf::Vertex{sf::Vector2f(lines[lines.size() - 1].rbegin()->position.x + 50, lines[lines.size() - 1].rbegin()->position.y + valueToChange)}
			};
			if (line.rbegin()->position.y > 128) {
				line.begin()->color = Color::Green;
				line.rbegin()->color = Color::Green;
		
			}
			else {
				line.begin()->color = Color::Red;
				line.rbegin()->color = Color::Red;
			}

			if (line.rbegin()->position.x >= 730) {
				line.begin()->position.x = 0;
				line.rbegin()->position.x = 0;
				lines.clear();
			}
			if (line.rbegin()->position.y <= 0) {
				cout << "PEAK HIGH";
				if (valueToChange > 0) {
					valueToChange = 0;
				}	
			}
			if (line.rbegin()->position.y >= 256) {
				cout << "PEAK LOW";

				if (valueToChange > 0) {
					valueToChange = 0;
				}	
			}
			lines.push_back(line);
			moneyMod = line.rbegin()->position.y;
			ps.moneyModif(moneyMod);
			moneyResetClock.restart();
	}
	windowm.draw(basePriceLine);
	for (int i = 0; i < lines.size(); i++) {
		windowm.draw(lines[i].data(), lines[i].size(), PrimitiveType::Lines);
	}
}
