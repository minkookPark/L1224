#include <iostream>
#include <string>
#include <time.h>
#include <conio.h>

#define MAX_Y_SIZE	10
#define MAX_X_SIZE	10

#define INPUT_W 119 || 87
#define INPUT_S 115
#define INPUT_A 97
#define INPUT_D 100


using namespace std;

int main()
{
	bool bRunning = true;

	int PlayerX = 1;
	int PlayerY = 1;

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
		int Key;
		Key = _getch();

		system("cls");

		//Tick

		switch (Key)
		{
			//w
		case 119:
		case 87:
			PlayerY -= 1;
			break;
			//a
		case 97:
		case 65:
			PlayerX -= 1;
			break;
			//s
		case 115:
		case 83:
			PlayerY += 1;
			break;
			//d
		case 100:
		case 68:
			PlayerX += 1;
			break;
		default:
			break;
		}


		//Render
		for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
		{
			for (int X = 0; X < MAX_Y_SIZE; ++X)
			{
				if (PlayerX == X && PlayerY == Y)
				{
					cout << "P ";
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