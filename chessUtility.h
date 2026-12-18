#ifndef CHESS_UTILITY_H
#define CHESS_UTILITY_H

#include <stdbool.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define PAWN 'P'
#define BISHOP 'B'
#define KNIGHT 'G'
#define ROOK 'R'
#define QUEEN 'Q'
#define KING 'K'
#define NON_PLAYER 'X'
#define MOVING -2
#define CHECK 4

typedef struct ChessBoardStruct
   {
   char type;
   char side;
   bool highlight;
   bool hasMoved;
   } ChessBoardType;

bool checkBishopPositions( ChessBoardType **board, char currentTurn, int currentRow, int currentCol, int initialRow, int initialCol, int *currentState );
bool checkRookPositions( ChessBoardType **board, char currentTurn, int currentRow, int currentCol, int initialRow, int initialCol, int *currentState );
bool checkKnightPositions( ChessBoardType **board, char currentTurn, int currentRow,
                           int currentCol, int initialRow, int initialCol, int *currentState );
bool checkPawnPositions( ChessBoardType **board, char currentTurn, int currentRow,
                         int currentCol, int initialRow, int initialCol,
                         int *currentState, bool initialPawn );
bool checkKingPositions( ChessBoardType **board, char currentTurn, int currentRow,
                         int currentCol, int initialRow, int initialCol, int *currentState );
void pieceMoveHelper( ChessBoardType **board, int initialRow, int initialCol, int currentRow, int currentCol, char currentType, char currentTurn );
void copyBoard( ChessBoardType **destinationBoard, ChessBoardType **sourceBoard );
char determineOppositeSide( char currentTurn );
void determineSides( ChessBoardType **board );
char determineType( ChessBoardType **board, int boardRow, int boardCol );
ChessBoardType **fillBoard( ChessBoardType **board);
bool checkIfValidPosition( ChessBoardType **board, char currentType,
                           char currentTurn, int initialRow, int initialCol, int currentRow, int currentCol, int *currentState, bool initialPawn );
void movePiece( ChessBoardType **board, char currentTurn,
                               int currentRow, int currentCol, int currentState,
                                                int initialRow, int initialCol );
char switchTurn( char currentTurn );
bool isInCheck(ChessBoardType **board, char turn);
bool putsOwnKingInCheck( ChessBoardType **board, char currentTurn, int initialRow,
                         int initialCol, int currentRow, int currentCol );
void highlightAttack(ChessBoardType **board, char turn, int row, int col);
int gameStatus(ChessBoardType **board, char turn);

#endif
