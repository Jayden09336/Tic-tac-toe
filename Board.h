#pragma once

#include <iostream>
#include <vector>
#include <memory> //wtf is this

#define empty 0
#define X 1
#define Y 2

enum BoardState {
	CONTINUE,
	DRAW,
	XWIN,
	OWIN
};

#define board_exception_alreadyOccupied -1 //SUPER IMPORTANT DONT REMOVE

class Board {
private:
	std::vector<std::vector<int>> board_values;
public:
	void clearBoard();
	Board();
	BoardState check_horizontally();
	BoardState check_vertically();
	BoardState check_diagonally();
	BoardState check_board_state();
	void set_board_value(size_t, size_t, bool);
	int value_at(size_t, size_t);
	bool isFull();
};
