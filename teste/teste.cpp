#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3


void gotoxy(int x, int y) {
    printf("\033[%d;%dH", y, x);
}

int** printMat(int** mat, int** buffer) {
    for(int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (mat[i][j] == buffer[i][j])
                continue;
            buffer[i][j] = mat[i][j];
            gotoxy(i + 1, j + 1);
            switch (mat[i][j]) {
            case 0:
                printf(" ");
                break;
            case 1:
                printf("%c", 186);
                break;
            case 2:
                printf("%c", 205);
                break;
            case 3:
                printf("\033[31m%c\033[0m", 219);
                break;
            case 4:
                printf("\033[34m%c\033[0m", 177);
                break;
            case 5 + UP:
                printf("\033[33m%c\033[0m", 94);
                break;
            case 5 + DOWN:
                printf("\033[33m%c\033[0m", 76);
                break;
            case 5 + LEFT:
                printf("\033[33m%c\033[0m", 60);
                break;
            case 5 + RIGHT:
                printf("\033[33m%c\033[0m", 62);
                break;
            default:
                printf("?");
            }
        }
    }
	return buffer;
}

int distance(int x1, int y1, int x2, int y2) {
	int dx = x2 - x1;
	int dy = y2 - y1;
	return sqrt(dx * dx + dy * dy);
}


int main() {
    int** mat, ** buffer, posx = 10, posy = 12, monsterx[3], monstery[3], direction = RIGHT, shootx, shooty, shooting = 0, shooting_direction, frame = 0;
    char input = 0;
	srand(time(NULL));
	mat = new int* [WIDTH];
	buffer = new int* [WIDTH];
    for (int i = 0; i < WIDTH; i++) {
		mat[i] = new int[HEIGHT];
		buffer[i] = new int[HEIGHT];
        for (int j = 0; j < HEIGHT; j++) {
            mat[i][j] = 0;
            if (i == 0 || i == WIDTH - 1) {
                mat[i][j] = 1;
            }
            if (j == 0 || j == HEIGHT - 1) {
                mat[i][j] = 2;
            }

        }
    }
	monsterx[0] = WIDTH - 2; monstery[0] = HEIGHT / 3;
    monsterx[1] = WIDTH - 2; monstery[1] = HEIGHT / 3 * 2;
    monsterx[2] = WIDTH - 2; monstery[2] = HEIGHT / 3 * 3 - 1;
	mat[posx][posy] = 3;
	mat[monsterx[0]][monstery[0]] = 4;
    mat[monsterx[1]][monstery[1]] = 4;
    mat[monsterx[2]][monstery[2]] = 4;

    printf("\033[?25l");
    while (input != 27) {
		if (_kbhit()) {
            input = _getch();
            switch (input) {
                case 'w':
                    if (mat[posx][posy - 1] == 0) {
                        mat[posx][posy] = 0;
                        posy--;
                        mat[posx][posy] = 3;
                    }
					direction = UP;
                    break;
                case 's':
                    if (mat[posx][posy + 1] == 0) {
                        mat[posx][posy] = 0;
                        posy++;
                        mat[posx][posy] = 3;
                    }
					direction = DOWN;
                    break;
                case 'a':
                    if (mat[posx - 1][posy] == 0) {
                        mat[posx][posy] = 0;
                        posx--;
                        mat[posx][posy] = 3;
                    }
					direction = LEFT;
                    break;
                case 'd':
                    if (mat[posx + 1][posy] == 0) {
                        mat[posx][posy] = 0;
                        posx++;
                        mat[posx][posy] = 3;
                    }
					direction = RIGHT;
                    break;
                case ' ':
                    if (shooting == 0) {
						shooting_direction = direction;
						shooty = posy;
						shootx = posx;
						shooting = 1;
                    }
                    break;
			}
        }
        if (frame++ == 0) {
            for (int i = 0; i < 3; i++) {
                int direction_x = 0, direction_y = 0;
                int new_monsterx = monsterx[i], new_monstery = monstery[i];
                if (monsterx[i] == -1 && monstery[i] == -1)
                    continue;
                if (distance(posx, posy, monsterx[i], monstery[i]) > 15) {
                    direction_x = (rand() % 3) - 1;
                    direction_y = (rand() % 3) - 1;
                }
                else {
                    if (posx > monsterx[i])
                        direction_x = 1;
                    else if (posx < monsterx[i])
                        direction_x = -1;
                    else
                        direction_x = 0;

                    if (posy > monstery[i])
                        direction_y = 1;
                    else if (posy < monstery[i])
                        direction_y = -1;
                    else
                        direction_y = 0;

                }
                new_monsterx += direction_x;
                new_monstery += direction_y;
                if (mat[new_monsterx][new_monstery] == 0) {
                    //mat[monsterx[i]][monstery[i]] = 0;
                    monsterx[i] = new_monsterx;
                    monstery[i] = new_monstery;
                    mat[monsterx[i]][monstery[i]] = 4;
                }
                if (mat[new_monsterx][new_monstery] == 3) {
                    //mat[monsterx[i]][monstery[i]] = 0;
                    monsterx[i] = new_monsterx;
                    monstery[i] = new_monstery;
                    mat[monsterx[i]][monstery[i]] = 4;
                    gotoxy(1, HEIGHT + 2);
                    printf("            Game Over!");
                    input = 27;
                }
            }

        }
        else
            frame = 0;
        
        if (shooting == 1) {
			int x = shootx, y = shooty;
            switch (shooting_direction) {
            case UP:
                shooty--;
                break;
            case DOWN:
                shooty++;
                break;
            case LEFT:
                shootx--;
                break;
            case RIGHT:
                shootx++;
                break;
            }
            if (mat[shootx][shooty] == 0) {
                mat[shootx][shooty] = 5 + shooting_direction;
                if (mat[x][y] != 3)
                    mat[x][y] = 0;
            }
            if (mat[shootx][shooty] == 1 || mat[shootx][shooty] == 2 || mat[shootx][shooty] == 4) {
                shooting = 0;
				mat[x][y] = 0;
                
            }
            if (mat[shootx][shooty] == 4) {
                int alive = 3;
                for (int i = 0; i < 3; i++){
                    if (monsterx[i] == shootx && monstery[i] == shooty) {
                        mat[monsterx[i]][monstery[i]] = 0;
                        monsterx[i] = -1;
                        monstery[i] = -1;
                    }
                    if (monsterx[i] == -1 && monstery[i] == -1)
						alive--;
                }
				if (alive == 0) {
					gotoxy(1, HEIGHT + 2);
                    printf("            You Win!");
                    input = 27;
                }
            }
        }
        printMat(mat, buffer);
		Sleep(1000 / 30);
    }
    for (int i = 0; i < WIDTH; i++) {
		delete mat[i];
		delete buffer[i];
    }
	delete mat;
	delete buffer;
	gotoxy(1, HEIGHT + 3);
    printf("\033[?25h");
    Sleep(2000);
    return 0;

}


