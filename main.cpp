#include <iostream>
#include <string>
#include <time.h>
#include <conio.h>

#define MAX_Y_SIZE	10
#define MAX_X_SIZE	10

using namespace std;

//Declare
void Input();
void Render();
void Tick();
bool Battle();

bool bRunning = true;

struct FVector2D
{
	int X;
	int Y;
};

typedef struct _CharacterInfo
{
	FVector2D Location;
	char Shape;

	int Attack;
	int HP;
	float Percent;
	int KillCount;
} FCharacterInfo;


FCharacterInfo PlayerInfo{ 1,1,'P', 30, 100, 0.7f, 0};
FCharacterInfo MonsterInfo{ 8,8,'M', 20, 100 , 0.5f, 0};

int Key = 0;

int MonsterExcuteMoveTick = 10;
int MonsterTickCount = 1;

int Map[MAX_Y_SIZE][MAX_X_SIZE] =
{
	{ 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
	{ 1,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,1 },
	{ 1,0,0,0,0,0,0,0,0,1 },
	{ 1,1,1,1,1,1,1,1,1,1 },
};

char MapData[10] = { ' ', '#', };
int NextPlayerX = 0;
int NextPlayerY = 0;

int NextMonsterX = 0;
int NextMonsterY = 0;


int main()
{
	PlayerInfo.Location.X = 1;
	PlayerInfo.Location.Y = 1;
	PlayerInfo.Shape = 'P';
	FCharacterInfo MonsterInfo;

	//Logic Start
	while (bRunning)
	{
		Input();
		Tick();
		Render();
	}
	return 0;
}

//Implementation, Define
void Input()
{
	Key = 0;

	if (_kbhit())
	{
		Key = _getch();
	}



}
void Tick()
{
	NextPlayerX = PlayerInfo.Location.X;
	NextPlayerY = PlayerInfo.Location.Y;

	NextMonsterX = MonsterInfo.Location.X;
	NextMonsterY = MonsterInfo.Location.Y;


	switch (Key)
	{
		//w
	case 119: case 87:
		NextPlayerY--;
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
	case 27:
		bRunning = false;
	default:
		break;
	}


	if (MonsterTickCount % MonsterExcuteMoveTick == 0)
	{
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

		MonsterTickCount = 0;
	}

	if (Map[NextPlayerY][NextPlayerX] == 0)
	{
		PlayerInfo.Location.X = NextPlayerX;
		PlayerInfo.Location.Y = NextPlayerY;
	}

	if (Map[NextMonsterY][NextMonsterX] == 0)
	{
		MonsterInfo.Location.X = NextMonsterX;
		MonsterInfo.Location.Y = NextMonsterY;
	}

	if (MonsterInfo.Location.X == PlayerInfo.Location.X &&
		MonsterInfo.Location.Y == PlayerInfo.Location.Y)
	{
		if (Battle())
		{

		}
		else
		{
			bRunning = false;
		}

	}

	MonsterTickCount++;
}
void Render()
{
	system("cls");
	for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
	{
		for (int X = 0; X < MAX_Y_SIZE; ++X)
		{
			if (PlayerInfo.Location.X == X &&
				PlayerInfo.Location.Y == Y)
			{
				cout << PlayerInfo.Shape << " ";
			}
			else if (MonsterInfo.Location.X == X &&
				MonsterInfo.Location.Y == Y)
			{
				cout << MonsterInfo.Shape << " ";
			}
			else
			{
				cout << MapData[Map[Y][X]] << " ";
			}
		}
		cout << endl;
	}

	cout << "Player Kill Count : " << PlayerInfo.KillCount << endl;
	cout << "Monster Kill Count : " << MonsterInfo.KillCount << endl;
}



bool Battle()
{
	PlayerInfo.HP = 100;
	MonsterInfo.HP = 50;



	float PlayerDamage = (float)(rand() % 100 + 1) / 100.0f;
	float MonsterDamage = (float)(rand() % 100 + 1) / 100.0f;

	while (PlayerInfo.HP > 0 && MonsterInfo.HP > 0)
	{
		MonsterInfo.HP -= (int)(PlayerInfo.Attack * PlayerDamage);
		PlayerInfo.HP -= (int)(MonsterInfo.Attack * MonsterDamage);
	}

	if (PlayerInfo.HP <= 0)
	{
		MonsterInfo.KillCount++;
		return true;
	}
	else if (MonsterInfo.HP <= 0)
	{
		PlayerInfo.KillCount++;
		return true;
	}

}
