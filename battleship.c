#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define BOARD_SIZE 10
#define SHIPS_COUNT 5

char player_board[BOARD_SIZE][BOARD_SIZE];
char computer_board[BOARD_SIZE][BOARD_SIZE];
char player_view[BOARD_SIZE][BOARD_SIZE];

int ships[SHIPS_COUNT] = {5, 4, 3, 3, 2};

void initialize_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = '~';
        }
    }
}

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("  A B C D E F G H I J
");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("
");
    }
}

int is_valid_placement(char board[BOARD_SIZE][BOARD_SIZE], int row, int col, int dir, int len) {
    if (dir == 0) { // Horizontal
        if (col + len > BOARD_SIZE) return 0;
        for (int i = 0; i < len; i++) {
            if (board[row][col + i] != '~') return 0;
        }
    } else { // Vertical
        if (row + len > BOARD_SIZE) return 0;
        for (int i = 0; i < len; i++) {
            if (board[row + i][col] != '~') return 0;
        }
    }
    return 1;
}

void place_ship(char board[BOARD_SIZE][BOARD_SIZE], int row, int col, int dir, int len) {
    if (dir == 0) {
        for (int i = 0; i < len; i++) {
            board[row][col + i] = 'S';
        }
    } else {
        for (int i = 0; i < len; i++) {
            board[row + i][col] = 'S';
        }
    }
}

void place_ships_randomly(char board[BOARD_SIZE][BOARD_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < SHIPS_COUNT; i++) {
        int row, col, dir;
        do {
            row = rand() % BOARD_SIZE;
            col = rand() % BOARD_SIZE;
            dir = rand() % 2;
        } while (!is_valid_placement(board, row, col, dir, ships[i]));
        place_ship(board, row, col, dir, ships[i]);
    }
}

void player_place_ships() {
    int row, col, dir;
    char col_char;
    for (int i = 0; i < SHIPS_COUNT; i++) {
        print_board(player_board);
        printf("Place your ship of size %d
", ships[i]);
        do {
            printf("Enter starting coordinate (e.g., A5): ");
            scanf(" %c%d", &col_char, &row);
            col = toupper(col_char) - 'A';
            printf("Enter direction (0 for horizontal, 1 for vertical): ");
            scanf("%d", &dir);
        } while (!is_valid_placement(player_board, row, col, dir, ships[i]));
        place_ship(player_board, row, col, dir, ships[i]);
    }
}

int check_win(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 'S') {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    initialize_board(player_board);
    initialize_board(computer_board);
    initialize_board(player_view);

    place_ships_randomly(computer_board);
    player_place_ships();

    int game_over = 0;
    int turn = 0;
    while (!game_over) {
        if (turn == 0) { // Player's turn
            printf("Your turn.
");
            print_board(player_view);
            int row, col;
            char col_char;
            printf("Enter coordinate to attack (e.g., A5): ");
            scanf(" %c%d", &col_char, &row);
            col = toupper(col_char) - 'A';

            if (computer_board[row][col] == 'S') {
                printf("Hit!
");
                player_view[row][col] = 'X';
                computer_board[row][col] = 'X';
            } else {
                printf("Miss!
");
                player_view[row][col] = 'O';
            }
            if (check_win(computer_board)) {
                printf("You win!
");
                game_over = 1;
            }
        } else { // Computer's turn
            printf("Computer's turn.
");
            int row, col;
            do {
                row = rand() % BOARD_SIZE;
                col = rand() % BOARD_SIZE;
            } while (player_board[row][col] == 'X' || player_board[row][col] == 'O');

            if (player_board[row][col] == 'S') {
                printf("Computer hit!
");
                player_board[row][col] = 'X';
            } else {
                printf("Computer miss!
");
                player_board[row][col] = 'O';
            }
            print_board(player_board);
            if (check_win(player_board)) {
                printf("Computer wins!
");
                game_over = 1;
            }
        }
        turn = 1 - turn;
    }

    return 0;
}
