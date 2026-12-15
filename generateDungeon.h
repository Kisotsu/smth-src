// BASED ON 
//https://roguebasin.com/index.php/C%2B%2B_Example_of_Dungeon-Building_Algorithm#:~:text=Print()%3B%0A%7D-,Version%203,-Improved%20algorithm%20and
#include <random>
#include <vector>
#include <iostream>
class generateDungeon
{

public:
	struct mapMap {
		int id = 0;
		std::vector<std::vector<int>> map;
	};
	std::vector<std::vector<int>> map;
	std::vector<mapMap> mapS;
	enum Tile
	{
		Unused = '1',
		Floor = '0',
		Corridor = '0',
		Wall = '1',
		ClosedDoor = '3',
		OpenDoor = '3',
		UpStairs = '1',
		DownStairs = '1'
	};
	struct Rectt
	{
		int x, y;
		int width, height;
	};
	enum Direction
	{
		North,
		South,
		West,
		East,
		DirectionCount
	};

public:
	generateDungeon(int width, int height)
		: _width(width)
		, _height(height)
		, _tiles(width* height, Unused)
		, _rooms()
		, _exits()
	{
	}
	void main();
	void generate(int maxFeatures);
	void print();
	void setTile(int x, int y, char tile);

private:
	char getTile(int x, int y) const
	{
		if (x < 0 || y < 0 || x >= _width || y >= _height)
			return Unused;

		return _tiles[x + y * _width];
	}
	int getTileAsInt(int x, int y) const
	{
		if (x < 0 || y < 0 || x >= _width || y >= _height)
			return int(Unused);
		int lol = _tiles[x + y * _width] - '0';
		int xd = lol;
		return xd;
	}

	bool createFeature();
	

	bool createFeature(int x, int y, Direction dir);

	bool makeRoom(int x, int y, Direction dir, bool firstRoom = false);

	bool makeCorridor(int x, int y, Direction dir);

	bool placeRect(const Rectt& rect, char tile);

	bool placeObject(char tile);

private:
	int _width, _height;
	std::vector<char> _tiles;
	std::vector<Rectt> _rooms; // rooms for place stairs or monsters
	std::vector<Rectt> _exits; // 4 sides of rooms or corridors
};