#include "Board.h"

void Board::clearBoard() {
    board_values = {
        {empty, empty, empty},
        {empty, empty, empty},
        {empty, empty, empty}
    };
}
Board::Board() {
    clearBoard();
}
BoardState Board::check_horizontally() {
    for (size_t i_y = 0; i_y < 3; i_y++) {
        if (board_values[0][i_y] == board_values[1][i_y] && board_values[0][i_y] == board_values[2][i_y] && board_values[0][i_y] != empty) {
            if (board_values[0][i_y] == X) return XWIN;
            else return OWIN;
        }
    }

    return CONTINUE;
}
BoardState Board::check_vertically() {
    for (size_t i_x = 0; i_x < 3; i_x++) {
        if (board_values[i_x][0] == board_values[i_x][1] && board_values[i_x][0] == board_values[i_x][2] && board_values[i_x][0] != empty) {
            if (board_values[i_x][0] == X) return XWIN;
            else return OWIN;
        }
    }

    return CONTINUE;
}
BoardState Board::check_diagonally() {
    if (board_values[0][0] == board_values[1][1] && board_values[0][0] == board_values[2][2] && board_values[0][0] != empty) {
        if (board_values[0][0] == X) return XWIN;
        else return OWIN;
    }
    if (board_values[2][0] == board_values[1][1] && board_values[2][0] == board_values[0][2] && board_values[2][0] != empty) {
        if (board_values[2][0] == X) return XWIN;
        else return OWIN;
    }
    return CONTINUE;
}
BoardState Board::check_board_state() {
    //returns CONTINUE, DRAW, OWIN, XWIN
    BoardState state = check_diagonally();
    if (state != CONTINUE) return state;
    state = check_horizontally();
    if (state != CONTINUE) return state;
    state = check_vertically();
    if (state != CONTINUE) return state;
    if(isFull()) return DRAW;
    return CONTINUE;
}
void Board::set_board_value(size_t at_x, size_t at_y, bool isPlayerX_turn) {
    board_values[at_x][at_y] = (isPlayerX_turn) ? X : Y;
}
int Board::value_at(size_t x_pos, size_t y_pos) {
    return board_values[x_pos][y_pos];
}
bool Board::isFull(){
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if(board_values[i][j] == empty) return false;
        }
    }
    return true;
}