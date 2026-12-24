#include <iostream>
#include <string>
#include <time.h>
#include <conio.h>

#define MAX_Y_SIZE	10
#define MAX_X_SIZE	10



using namespace std;

int main()
{
	bool bRunning = true;

	int PlayerX = 1;
	int PlayerY = 1;
	char PlayerShape = 'P';

	int MonsterX = 8;
	int MonsterY = 8;
	char MonsterShape = 'M';

	int Map[MAX_Y_SIZE][MAX_X_SIZE] =
	{
		{1,1,1,1,1,1,1,1,1,1},
		{1,0,0,0,0,0,0,0,0,1},
		{1,0,0,0,0,0,0,0,0,1},
		{1,0,0,0,0,0,0,0,0,1},
		{1,0,0,0,0,0,0,0,0,1},
		{1,0,0,0,0,0,0,0,0,1},
		{1,0,0,0,0,0,0,0,0,1},
		{1,0,0,0,0,0,0,0,0,1},
		{1,0,0,0,0,0,0,0,0,1},
		{1,1,1,1,1,1,1,1,1,1},
	};

	char MapData[10] = { ' ', '#', };

	while (bRunning)
	{
		//Input
		int Key = 0;
		int NextPlayerX = PlayerX;
		int NextPlayerY = PlayerY;

		int NextMonsterX = MonsterX;
		int NextMonsterY = MonsterY;

		if (_kbhit())
		{
			Key = _getch();
			Key = tolower(Key);
		}




		//Tick

		switch (Key)
		{
			//w
		case 119: case 87:
		{
			NextPlayerY--;
		}
		break;
		//a
		case 97: case 65:
			NextPlayerX--;
			break;
			//s
		case 115: case 83:
			NextPlayerY++;
			break;
			//d
		case 100: case 68:
			NextPlayerX++;
			break;
		default:
			break;
		}

		int MonsterMove = rand() % 4;

		switch (MonsterMove)
		{
		case 0:
			NextMonsterY--;
			break;
		case 1:
			NextMonsterX--;
			break;
		case 2:
			NextMonsterY++;
			break;
		case 3:
			NextMonsterX++; 
				break;
		default:
			break;
		}

		if (Map[NextPlayerY][NextPlayerX] == 0)
		{
			PlayerX = NextPlayerX;
			PlayerY = NextPlayerY;
		}

		if (Map[NextMonsterY][NextMonsterX] == 0)
		{
			MonsterX = NextMonsterX;
			MonsterY = NextMonsterY;
		}


		//Render
		system("cls");
		for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
		{
			for (int X = 0; X < MAX_Y_SIZE; ++X)
			{
				if (PlayerX == X && PlayerY == Y)
				{
					cout << PlayerShape << " ";
				}
				else if (MonsterX == X && MonsterY == Y)
				{
					cout << MonsterShape << " ";
				}
				else
				{
					cout << MapData[Map[Y][X]] << " ";
				}
			}
			cout << endl;
		}

	}

	return 0;
}