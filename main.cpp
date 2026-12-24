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
			PlayerY -= 1;
			break;
			//a
		case 97:
			PlayerX -= 1;
			break;
			//s
		case 115:
			PlayerY += 1;
			break;
			//d
		case 100:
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