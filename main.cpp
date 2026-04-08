#include<windows.h>
#include<stdio.h>
#include<iostream>
using namespace std;

int getConsoleWidth()
{
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
	return csbi.srWindow.Right - csbi.srWindow.Left + 1;
}

void gotoxy(int x, int y)
{
	COORD pos;
	pos.X = x;
	pos.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void printCentered(const char* text, int y)
{
	int width = getConsoleWidth();
	int len = strlen(text);
	int x = (width - len) / 2;
	gotoxy(x, y);
	cout << text;
}

void setColor(int c)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}



int odd(int number) {
	return number & 1;
}



char** create2DArr(int rows, int cols) {
	char** arr = new char* [rows];
	for (int i = 0; i < rows; i++) {
		arr[i] = new char[cols];
	}
	return arr;
}

void fill2DArr(char** arr, int rows, int cols) {
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			arr[i][j] = '-';
		}
	}
	//return 0;
}

void addSymbol(char** arr, int rows, int cols, char symbol) {
	arr[--rows][--cols] = symbol;
	//return 0;
}

void Print2DArr(char** arr, int rows, int cols) {
	for (int i = 0; i < rows; i++) {
		if(i>0) printf_s("\n");
		
		for (int j = 0; j < cols; j++) {
			printf_s("%c", arr[i][j]);
			printf_s("  ");
		}
	}
	printf_s("\n\n\n");
	//return 0;
}

bool checkRows(char** arr, int rows, int cols) {
	int target = (rows == 3) ? 3 : 4;

	for (int i = 0; i < rows; i++) {
		int count = 1;

		for (int j = 0; j < cols - 1; j++) {

			if (arr[i][j] != '-' && arr[i][j] == arr[i][j + 1]) {
				count++;

				if (count == target) {
					return true;
				}
			}
			else {
				count = 1;
			}
		}
	}

	return false;
}

bool checkCols(char** arr, int rows, int cols) {
	int target = (rows == 3) ? 3 : 4;

	for (int i = 0; i < rows; i++) {
		int count = 1;

		for (int j = 0; j < cols - 1; j++) {

			if (arr[j][i] != '-' && arr[j][i] == arr[j + 1][i]) {
				count++;

				if (count == target) {
					return true;
				}
			}
			else {
				count = 1;
			}
		}
	}

	return false;
}

bool checkUpDiagonal(char** arr, int rows) {
	int target = (rows == 3) ? 3 : 4;
	int count = 1;
	int limit = (target == 3) ? 2 : 4;
	for (int k = 0; k < limit; k++) {
		if (arr[k][k] != '-' && arr[k][k] == arr[k + 1][k + 1]) {
			count++;
			if (count == target) {
				return true;
			}
		}
		else {
			count = 1;
		}
	}
	
	if (target == 3) return false;

	count = 1;
	for (int k = 0; k < target-1; k++) {
		if (arr[k][k + 1] != '-' && arr[k][k + 1] == arr[k + 1][k + 1 + 1]) {
			count++;
			if (count == target) {
				return true;
			}
		}
		else {
			count = 1;
		}
	}
	
	count = 1;
	for (int k = 0; k < target-1; k++) {
		if (arr[k + 1][k] != '-' && arr[k + 1][k] == arr[k + 1 + 1][k + 1]) {
			count++;
			if (count == target) {
				return true;
			}
		}
		else {
			count = 1;
		}
	}
	return false;
}

bool checkDownDiagonal(char** arr, int rows) {
	int target = (rows == 3) ? 3 : 4;
	int count = 1;
	int cols = 0;
	int k = (target == 3) ? 2 : 4;

	for (k; k > 0; k--) {
		if (arr[k][cols] != '-' && arr[k][cols] == arr[k - 1][cols + 1]) {
			count++;
			if (count == target) {
				return true;
			}
		}
		else {
			count = 1;
		}
		cols++;
	}

	if (target == 3) return false;
	
	count = 1;
	cols = 0;
	for (k = target-1; k > 0; k--) {
		if (arr[k][cols] != '-' && arr[k][cols] == arr[k - 1][cols + 1]) {
			count++;
			if (count == target) {
				return true;
			}
		}
		else {
			count = 1;
		}
		cols++;
	}
	
	count = 1;
	cols = 1;
	for (k = target; k > 0; k--) {
		if (arr[k][cols] != '-' && arr[k][cols] == arr[k - 1][cols + 1]) {
			count++;
			if (count == target) {
				return true;
			}
		}
		else {
			count = 1;
		}
		cols++;
	}
	return false;
}

void deleteArr(char** arr, int rows) {
	for (int i = 0; i < rows; i++) {
		delete[] arr[i];
	}
	delete[] arr;

	//return 0;
}

int main() {
	system("cls");
	int rows = 0, columns = 0, area = 0;
	int	broqch = 1, square = 0;
	int result = 2;
	char** arr;
	char symbol, choice, extra = '\n';

	setColor(11);
	printCentered("TIC TAC TOE", 9);
	setColor(7);
	printCentered("Press ENTER", 11);
	setColor(9);
	printCentered("to play", 13);
	setColor(7);
	
	do {
		scanf_s("%c", &symbol, 1);
		if(symbol == '\n') system("cls");
	} while (symbol != '\n');
	
	start:
	
	do {
		printf_s("enter one number of rows and columns (3 or 5): ");
		scanf_s("%d", &square);
		if (square != 3 && square != 5) {
			printf_s("Invalid Input! \n");
			continue;
		}
		rows = square;
		columns = rows;
		area = square * square;		//max number of moves
	} while (square != 3 && square != 5);

	arr = create2DArr(rows, columns);
	fill2DArr(arr, rows, columns);
	printf_s("turn: %d \n \n", broqch);
	Print2DArr(arr, rows, columns);
	while (broqch <= area) {
		if (odd(broqch)) {
			printf_s("enter position for X (row, column): ");
			scanf_s("%d %d%c", &rows, &columns, &extra);
		//	printf_s("%d %d",rows, columns);
		//	result = scanf_s("%d %d", &rows, &columns);
		//	printf_s("%d",result);
			if (extra != '\n') {
				printf("Invalid input! Please enter two numbers.\n");

				// clear the input buffer
				while (getchar() != '\n');

				continue; // ask again
			}

			if (rows < 1 || rows > square || columns < 1 || columns > square) {
				printf("Position out of range! Try again.\n");
				while (getchar() != '\n');
				continue;
			}

			if (arr[rows - 1][columns - 1] != '-') {
				printf("That position is already taken! Try again.\n");
				while (getchar() != '\n');
				continue;
			}
			addSymbol(arr, rows, columns, 'X');
		}
		else {
			printf_s("enter position for O (row, column): ");
			scanf_s("%d %d%c", &rows, &columns, &extra);
		//	result = scanf_s("%d %d", &rows, &columns);

			if (extra != '\n') {
				printf("Invalid input! Please enter two numbers.\n");

				// clear the input buffer
				while (getchar() != '\n');

				continue; // ask again
			}

			if (rows < 1 || rows > square || columns < 1 || columns > square) {
				printf("Position out of range! Try again.\n");
				continue;
			}

			if (arr[rows - 1][columns - 1] != '-') {
				printf("That position is already taken! Try again.\n");
				continue;
			}
			addSymbol(arr, rows, columns, 'O');
		}
		broqch++;
		if(broqch <= area)
		printf_s("turn: %d \n \n", broqch);
		Print2DArr(arr, square, square);
		/*
		if (checkRows(arr, square, square)) {
			printf_s("checkRows \n");
		}

		if (checkCols(arr, square, square)) {
			printf_s("checkCols \n");
		}
		
		if (checkUpDiagonal(arr, square)) {
			printf_s("checkUpDiagonal \n");
		}

		if (checkDownDiagonal(arr, square)) {
			printf_s("checkDownDiagonal \n");
		}
		*/

		if (checkRows(arr, square, square) || checkCols(arr, square, square) || checkUpDiagonal(arr, square) || checkDownDiagonal(arr, square)) {
			if (broqch & 1) {
				printf_s("O wins.");
				printf_s("\n");
				break;
			}
			else {
				printf_s("X wins.");
				printf_s("\n");
				break;
			}
		}
	}


	if (!checkRows(arr, square, square) && !checkCols(arr, square, square) && !checkUpDiagonal(arr, square) && !checkDownDiagonal(arr, square)) {
		printf_s("Draw.");
		printf_s("\n");

	}

	do {
		printf("Play again? (y/n): ");
		scanf_s("%c", &choice, 1);
		printf_s("\n");
		
		if (choice == 'y' || choice == 'Y') {
		//	sameSymbol = 0;
			broqch = 1;
			deleteArr(arr, square);
			system("cls");
			goto start;
		}

	} while (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N');
	
	deleteArr(arr, square);
	
}

