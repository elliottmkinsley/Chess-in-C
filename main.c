#include "chessUtility.h"
#include <stdio.h>

void outputBoard(ChessBoardType **board, int gameCondition)
   {
   // initialize functions/variables

      int rowIndex, colIndex;

   // Output board (piece types)
   for( rowIndex = 0; rowIndex < BOARD_SIZE; rowIndex++ )
      {

      for (colIndex = 0; colIndex < BOARD_SIZE; colIndex++)
         {

         printf("%c ", board[rowIndex][colIndex].type);
         }

      printf("\n");
      fflush(stdout);
      }

   // Output sides (Player or Opponent)
   for( rowIndex = 0; rowIndex < BOARD_SIZE; rowIndex++ )
      {
      for (colIndex = 0; colIndex < BOARD_SIZE; colIndex++)
         {

         printf("%c ", board[rowIndex][colIndex].side);
         }

      printf("\n");
      fflush(stdout);
      }

   // Output highlights (1 or 0 depending on highlight)
   for( rowIndex = 0; rowIndex < BOARD_SIZE; rowIndex++ )
      {

      for( colIndex = 0; colIndex < BOARD_SIZE; colIndex++ )
         {

         printf("%d ", board[rowIndex][colIndex].highlight);
         }

      printf("\n");
      fflush(stdout);
      }
   printf("%d\n", gameCondition);
   }

// The wire format has exactly two zero-based digits separated by a space.
static bool readSquare(int *row, int *col)
   {
   char line[8];
   if( !fgets(line, sizeof line, stdin) || line[0] < '0' || line[0] > '7' ||
       line[1] != ' ' || line[2] < '0' || line[2] > '7' || line[3] != '\n' )
      return false;
   *row = line[0] - '0';
   *col = line[2] - '0';
   return true;
   }

int main(void)
   {
   ChessBoardType cells[BOARD_SIZE][BOARD_SIZE], *board[BOARD_SIZE];
   for( int row = 0; row < BOARD_SIZE; row++ )
      board[row] = cells[row];

   fillBoard(board);
   setbuf(stdout, NULL);

   char currentTurn = 'P';
   int start_row, start_col, end_row, end_col;
   int gameCondition = 0;
   outputBoard(board, gameCondition);
   while( gameCondition == 0 && readSquare(&start_row, &start_col) )
      {
      highlightAttack(board, currentTurn, start_row, start_col);
      outputBoard(board, gameCondition);
      if( !readSquare(&end_row, &end_col) ) break;
      bool valid = board[end_row][end_col].highlight;
      highlightAttack(board, currentTurn, -1, -1);
      if( valid )
         {
         movePiece(board, currentTurn, end_row, end_col, MOVING, start_row, start_col);
         currentTurn = switchTurn(currentTurn);
         gameCondition = gameStatus(board, currentTurn);
         }
      outputBoard(board, gameCondition);
      }
   return 0;
   }
