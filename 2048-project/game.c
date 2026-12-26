#include "game.h"


/********************************************************/
/****************** Provided functions ******************/
/********************************************************/

void add_random_number(int board[MAX_ROWS][MAX_COLUMNS]){
    int rows[MAX_ROWS*MAX_COLUMNS];
    int cols[MAX_ROWS*MAX_COLUMNS];
    int total = 0;
    for(int r=0; r<MAX_ROWS; ++r){
        for(int c=0; c<MAX_COLUMNS; ++c){
            if(board[r][c] == 0){
                rows[total] = r;
                cols[total] = c;
                ++total;
            }
        }
    }
    
    if(total > 0){
        int pos = rand()%total;
        // 75% -> 2; 25% -> 4
        int value;
        if(rand()%4 == 0) value = 4;
        else value = 2;
        printf("Added number %d at (%d,%d)\n", value, rows[pos], cols[pos] );
        board[rows[pos]][cols[pos]] = value;
    }
}

void print_options(int board[MAX_ROWS][MAX_COLUMNS]){
    printf("Move options:\n");
    if(can_move_up(board))
        printf("\t%d. Move up\n", MOVE_UP);
    if(can_move_right(board))
        printf("\t%d. Move right\n", MOVE_RIGHT);
    if(can_move_down(board))
        printf("\t%d. Move down\n", MOVE_DOWN);
    if(can_move_left(board))
        printf("\t%d. Move left\n", MOVE_LEFT);
    printf("\t%d. Show best move\n", SHOW_BEST_MOVE);
    printf("\t%d. Quit game\n", QUIT_GAME);
}

void print_row(char start_symb, char end_symb, int n_cols){
    printf("%c", start_symb);
    for(int col=0; col<n_cols; ++col){
        printf("-----");
        if(col+1<n_cols) printf("+");
    }
    printf("%c\n", end_symb);
}

void print_board(int board[MAX_ROWS][MAX_COLUMNS]){
    // Before row
    print_row('/', '\\', MAX_COLUMNS);

    // Print each row
    for(int row=0; row<MAX_ROWS; ++row){
        for(int col=0; col<MAX_COLUMNS; ++col){
            if(board[row][col] > 0)
                printf("|%*d", 5, board[row][col]);
            else printf("|%*s", 5, "");
        }
        printf("|\n");
        if(row+1 < MAX_ROWS)
            print_row('|', '|', MAX_COLUMNS);
    }

    // After last row
    print_row('\\', '/', MAX_COLUMNS);
}

bool is_valid_option(int option, int board[MAX_ROWS][MAX_COLUMNS]){
    switch (option)
    {
    case MOVE_UP:
        return can_move_up(board);
    case MOVE_RIGHT:
        return can_move_right(board);
    case MOVE_DOWN:
        return can_move_down(board);
    case MOVE_LEFT:
        return can_move_left(board);
    case SHOW_BEST_MOVE:
        return true;
    case QUIT_GAME:
        return true;
    default:
        return false;
    }
}

int apply_move_option(int option, int board[MAX_COLUMNS][MAX_COLUMNS]){
    switch (option)
    {
    case MOVE_UP:
        return move_up(board);
    case MOVE_RIGHT:
        return move_right(board);
    case MOVE_DOWN:
        return move_down(board);
    case MOVE_LEFT:
        return move_left(board);
    }
    return 0;
}


/********************************************************/
/************* LAB 1 - functions to program *************/
/********************************************************/


bool is_goal(int board[MAX_ROWS][MAX_COLUMNS]){
    // @brief Computes whether the board is in a goal state
    // @Returns:
    // - true, if GOAL_VALUE is found in the board
    // - false, otherwise
    for(int i = 0; i<MAX_ROWS; i++){
        for(int j = 0; j<MAX_COLUMNS; j++){
            if(board[i][j] == GOAL_VALUE){
                return true;
            }

        }
    }
    return false;
}


bool is_terminal(int board[MAX_ROWS][MAX_COLUMNS]){
    // @brief Computes whether the board is in a terminal state
    // @Returns:
    // - true, if the board is_goal or no valid move is available
    // - false, otherwise
    if (is_goal(board) || (!can_move_down(board) && !can_move_left(board) && !can_move_right(board) && !can_move_up(board))) {
        return true;
    }
    return false;
}

int move_right(int board[MAX_ROWS][MAX_COLUMNS]){
    // @brief Move all numbers in board to the RIGHT, 
    //        merging adjacent and equal values
    // @Returns the aggregated score of all merged values
    int score = 0;

    for (int row = 0; row < MAX_ROWS; ++row) {
        for (int col = MAX_COLUMNS - 2; col >= 0; --col) {
            if (board[row][col] != 0) {
                int targetCol = col;
                while (targetCol < MAX_COLUMNS - 1 && (board[row][targetCol + 1] == 0 || board[row][targetCol + 1] == board[row][col])) {
                    ++targetCol;
                }

                if (targetCol != col) {
                    if (board[row][targetCol] == board[row][col]) {
                        board[row][targetCol] *= 2;
                        board[row][col] = 0;
                        score += board[row][targetCol];
                    } else {
                        board[row][targetCol] = board[row][col];
                        board[row][col] = 0;
                    }
                }
            }
        }
    }
    return score;
}

int move_left(int board[MAX_ROWS][MAX_COLUMNS]){
    // @brief Move all numbers in board to the LEFT, 
    //        merging adjacent and equal values
    // @Returns the aggregated score of all merged values
    int score = 0;

    for (int row = 0; row < MAX_ROWS; ++row) {
        for (int col = 1; col < MAX_COLUMNS; ++col) {
            if (board[row][col] != 0) {
                int targetCol = col;
                while (targetCol > 0 && (board[row][targetCol - 1] == 0 || board[row][targetCol - 1] == board[row][col])) {
                    --targetCol;
                }

                if (targetCol != col) {
                    if (board[row][targetCol] == board[row][col]) {
                        board[row][targetCol] *= 2;
                        board[row][col] = 0;
                        score += board[row][targetCol];
                    } else {
                        board[row][targetCol] = board[row][col];
                        board[row][col] = 0;
                    }
                }
            }
        }
    }

    return score;
}

int move_up(int board[MAX_ROWS][MAX_COLUMNS]){
    // @brief Move all numbers in board to the UP, 
    //        merging adjacent and equal values
    // @Returns the aggregated score of all merged values
    int score = 0;

    for (int col = 0; col < MAX_COLUMNS; ++col) {
        for (int row = 1; row < MAX_ROWS; ++row) {
            if (board[row][col] != 0) {
                int targetRow = row;
                while (targetRow > 0 && (board[targetRow - 1][col] == 0 || board[targetRow - 1][col] == board[row][col])) {
                    --targetRow;
                }

                if (targetRow != row) {
                    if (board[targetRow][col] == board[row][col]) {
                        board[targetRow][col] *= 2;
                        board[row][col] = 0;
                        score += board[targetRow][col];
                    } else {
                        board[targetRow][col] = board[row][col];
                        board[row][col] = 0;
                    }
                }
            }
        }
    }

    return score;
}

int move_down(int board[MAX_ROWS][MAX_COLUMNS]){
    // @brief Move all numbers in board to the DOWN, 
    //        merging adjacent and equal values
    // @Returns the aggregated score of all merged values
    int score = 0;

    for (int col = 0; col < MAX_COLUMNS; ++col) {
        for (int row = MAX_ROWS - 2; row >= 0; --row) {
            if (board[row][col] != 0) {
                int targetRow = row;
                while (targetRow < MAX_ROWS - 1 && (board[targetRow + 1][col] == 0 || board[targetRow + 1][col] == board[row][col])) {
                    ++targetRow;
                }

                if (targetRow != row) {
                    if (board[targetRow][col] == board[row][col]) {
                        board[targetRow][col] *= 2;
                        board[row][col] = 0;
                        score += board[targetRow][col];
                    } else {
                        board[targetRow][col] = board[row][col];
                        board[row][col] = 0;
                    }
                }
            }
        }
    }

    return score;
}

bool can_move_up(int board[MAX_ROWS][MAX_COLUMNS]){
    // @brief Computes whether the UP move is available for the given board
    // @Returns:
    // - true, if UP move would change the board,
    // - false, otherwise
    for (int col = 0; col < MAX_COLUMNS; ++col) {
        for (int row = 1; row < MAX_ROWS; ++row) {
            if (board[row][col] != 0 && (board[row - 1][col] == 0 || board[row - 1][col] == board[row][col])) {
                return true;
            }
        }
    }
    return false;
}

bool can_move_right(int board[MAX_ROWS][MAX_COLUMNS]){   
    // @brief Computes whether the RIGHT move is available for the given board
    // @Returns:
    // - true, if RIGHT move would change the board,
    // - false, otherwise
    for (int row = 0; row < MAX_ROWS; ++row) {
        for (int col = 0; col < MAX_COLUMNS - 1; ++col) {
            if (board[row][col] != 0 && (board[row][col + 1] == 0 || board[row][col + 1] == board[row][col])) {
                return true;
            }
        }
    }
    return false;
}

bool can_move_down(int board[MAX_ROWS][MAX_COLUMNS]){
    // @brief Computes whether the DOWN move is available for the given board
    // @Returns:
    // - true, if DOWN move would change the board,
    // - false, otherwise
    for (int col = 0; col < MAX_COLUMNS; ++col) {
        for (int row = 0; row < MAX_ROWS - 1; ++row) {
            if (board[row][col] != 0 && (board[row + 1][col] == 0 || board[row + 1][col] == board[row][col])) {
                return true;
            }
        }
    }
    return false;
}

bool can_move_left(int board[MAX_ROWS][MAX_COLUMNS]){
    // @brief Computes whether the LEFT move is available for the given board
    // @Returns:
    // - true, if LEFT move would change the board,
    // - false, otherwise
    for (int row = 0; row < MAX_ROWS; ++row) {
        for (int col = 1; col < MAX_COLUMNS; ++col) {
            if (board[row][col] != 0 && (board[row][col - 1] == 0 || board[row][col - 1] == board[row][col])) {
                return true;
            }
        }
    }
    return false;
}


/********************************************************/
/************* LAB 2 - functions to program *************/
/********************************************************/

void init_game_state(GameState *game_state){
    // @brief Set the game state score and all board cells to 0, and
    //        adds the number 2 in two random cells of the board
    // @Returns: nothing
    game_state->score = 0;      // establim puntuació a 0

    for(int i = 0; i < 4; i++){     // recorrem totes les caselles de la taula i les establim a 0
        for (int j = 0; j < 4; j++){
            game_state->board[i][j] = 0;
        }
    }
    for(int cont = 0; cont < 2; cont++){add_random_number(game_state->board);} // afegim num 2 en dos caselles aleatories de la taula

}


void print_game_state(GameState* game_state){       
    // @brief Prints the game state score and board on the screen
    // @Returns: nothing
    printf("La puntuación es de: %d\n", game_state->score);     // imprimeix puntuació estat joc per pantalla

    print_board(game_state->board);     // imprimeix la taula del joc
}

