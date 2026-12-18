#include "chessUtility.h"

void copyBoard( ChessBoardType **destinationBoard, ChessBoardType **sourceBoard )
   {
   // initialize functions/variables
      int rowIndex, colIndex;

   for( rowIndex = 0; rowIndex < BOARD_SIZE; rowIndex++ )
      {

      for( colIndex = 0; colIndex < BOARD_SIZE; colIndex++ )
         {

         destinationBoard[rowIndex][colIndex] = sourceBoard[rowIndex][colIndex];
         }
      }
   }

char determineOppositeSide( char currentTurn )
   {
   if( currentTurn == 'P' )
      {

      return 'O';
      }

   else if( currentTurn == 'O' )
      {

      return 'P';
      }

   // if not given a valid current turn return X
   return 'X';
   }

void determineSides( ChessBoardType **board )
   {

   // initialize functions/variables
      int boardRowIndex, boardColIndex;

   // set the first 16 chess pieces members to oponent
   for( boardRowIndex = 0; boardRowIndex < 2; boardRowIndex++ )
      {

      for( boardColIndex = 0; boardColIndex < 8; boardColIndex++ )
         {

         board[ boardRowIndex ][ boardColIndex ].side = 'O';
         }
      }

   // set the last 16 chess pieces to player
   for( boardRowIndex = 6; boardRowIndex < 8; boardRowIndex++ )
      {

      for( boardColIndex = 0; boardColIndex < 8; boardColIndex++ )
         {

         board[ boardRowIndex ][ boardColIndex ].side = 'P';
         }

      }

   }

char determineType( ChessBoardType **board, int boardRow, int boardCol )
   {

   // return the type at given position
   return board[ boardRow][ boardCol ].type;
   }

ChessBoardType **fillBoard( ChessBoardType **board)
   {

      // initilaize functions/variables
      int rowIndex, colIndex;

      // create the initial boards layout
      char initialPieces[] =
      {
       'R', 'G', 'B', 'Q', 'K', 'B', 'G', 'R',
       'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P',
       'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X',
       'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X',
       'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X',
       'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X',
       'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P',
       'R', 'G', 'B', 'Q', 'K', 'B', 'G', 'R',
      };

   // fill the board with the appropriate types and NON player
   for( rowIndex = 0; rowIndex < BOARD_SIZE; rowIndex++ )
      {

      for( colIndex = 0; colIndex < BOARD_SIZE; colIndex++ )
         {

         board[ rowIndex ][ colIndex ].type = initialPieces[ rowIndex * BOARD_SIZE + colIndex ];
         board[ rowIndex ][ colIndex ].side = NON_PLAYER;
         board[ rowIndex ][ colIndex ].highlight = false;
         board[ rowIndex ][ colIndex ].hasMoved = false;

         }

      }

   // determines the sides of every piece
   determineSides( board );
   return board;
   }

bool checkIfValidPosition( ChessBoardType **board, char currentType,
                           char currentTurn, int initialRow, int initialCol, int currentRow, int currentCol, int *currentState, bool initialPawn )
   {

   // sort the current type
   switch( currentType )
      {

     case PAWN:
         if( checkPawnPositions( board, currentTurn, currentRow, currentCol, initialRow, initialCol, currentState, initialPawn ) )
            {

            return true;
            }
         break;

      case ROOK:
         if( checkRookPositions(board, currentTurn, currentRow, currentCol, initialRow, initialCol, currentState ) )
            {

             return true;
            }
         break;

      case KNIGHT:

         if( checkKnightPositions( board, currentTurn, currentRow, currentCol, initialRow, initialCol, currentState ) )
            {

            return true;
            }
         break;

      case BISHOP:

         if( checkBishopPositions( board, currentTurn, currentRow, currentCol, initialRow, initialCol, currentState ) )
            {

            return true;
            }
         break;

      case QUEEN:
         if( checkBishopPositions( board, currentTurn, currentRow, currentCol, initialRow, initialCol, currentState ) || checkRookPositions( board, currentTurn, currentRow, currentCol, initialRow, initialCol, currentState )  )
            {

            return true;
            }
         break;

      case KING:
         if( checkKingPositions( board, currentTurn, currentRow, currentCol, initialRow, initialCol, currentState ) )
            {

            return true;
            }
         break;
      }

   return false;
   }

void movePiece( ChessBoardType **board, char currentTurn,
                               int currentRow, int currentCol, int currentState,
                                                int initialRow, int initialCol )
   {
   // initialize functions/variables
      char currentType;

   // determine the type of chess piece played
   currentType = determineType( board, initialRow, initialCol );

   // determine if it is the players turn
      // handle the event of each piece
   switch( currentType )
      {

      case PAWN:
         pieceMoveHelper( board, initialRow, initialCol, currentRow, currentCol, currentType, currentTurn );
         break;

      case ROOK:
         pieceMoveHelper( board, initialRow, initialCol, currentRow, currentCol, currentType, currentTurn );
         break;

      case KNIGHT:
         pieceMoveHelper( board, initialRow, initialCol, currentRow, currentCol, currentType, currentTurn );
         break;

      case BISHOP:
         pieceMoveHelper( board, initialRow, initialCol, currentRow, currentCol, currentType, currentTurn );
         break;

      case KING:
         pieceMoveHelper( board, initialRow, initialCol, currentRow, currentCol, currentType, currentTurn );
         break;

      case QUEEN:
         pieceMoveHelper( board, initialRow, initialCol, currentRow, currentCol, currentType, currentTurn );
         break;
      }

   (void)currentState;
   if( currentType == KING && abs(currentCol - initialCol) == 2 )
      {
      int rookCol = currentCol == 6 ? 7 : 0;
      int rookEnd = currentCol == 6 ? 5 : 3;
      pieceMoveHelper(board, initialRow, rookCol, currentRow, rookEnd, ROOK, currentTurn);
      board[currentRow][rookEnd].hasMoved = true;
      }
   if( currentType == PAWN && (currentRow == 0 || currentRow == 7) )
      board[currentRow][currentCol].type = QUEEN;
   // mark that the piece has been moved at least once
   board[ currentRow ][ currentCol ].hasMoved = true;
   }

char switchTurn( char currentTurn )
   {

   if( currentTurn == 'P' )
      {

      return 'O';
      }
   else
      {

      return 'P';
      }
   }

// An attack is a geometric test. Do not recursively generate legal replies.
bool isInCheck(ChessBoardType **board, char turn)
   {
   int kr = -1, kc = -1;
   for( int r = 0; r < BOARD_SIZE; r++ )
      for( int c = 0; c < BOARD_SIZE; c++ )
         if( board[r][c].type == KING && board[r][c].side == turn )
            {
            kr = r;
            kc = c;
            }
   if( kr < 0 ) return true;

   char opponent = determineOppositeSide(turn);
   for( int r = 0; r < BOARD_SIZE; r++ )
      for( int c = 0; c < BOARD_SIZE; c++ )
         {
         int state = CHECK;
         if( board[r][c].side == opponent &&
             checkIfValidPosition(board, board[r][c].type, opponent, r, c, kr, kc, &state, false) )
            return true;
         }
   return false;
   }

bool putsOwnKingInCheck( ChessBoardType **board, char currentTurn, int initialRow,
                         int initialCol, int currentRow, int currentCol )
   {
   ChessBoardType cells[BOARD_SIZE][BOARD_SIZE], *checkedBoard[BOARD_SIZE];
   for( int row = 0; row < BOARD_SIZE; row++ )
      checkedBoard[row] = cells[row];

   copyBoard(checkedBoard, board);
   movePiece(checkedBoard, currentTurn, currentRow, currentCol, MOVING, initialRow, initialCol);
   return isInCheck(checkedBoard, currentTurn);
   }

// Use one test for highlights, moves and end-of-game checks.
static bool legalMove(ChessBoardType **board, char turn, int row, int col, int toRow, int toCol)
   {
   if( board[row][col].side != turn || board[toRow][toCol].side == turn ||
       board[toRow][toCol].type == KING )
      return false;
   int state = MOVING;
   bool initialPawn = row == (turn == 'P' ? 6 : 1);
   return checkIfValidPosition(board, board[row][col].type, turn, row, col,
                               toRow, toCol, &state, initialPawn) &&
          !putsOwnKingInCheck(board, turn, row, col, toRow, toCol);
   }

void highlightAttack(ChessBoardType **board, char turn, int row, int col)
   {
   for( int r = 0; r < BOARD_SIZE; r++ )
      for( int c = 0; c < BOARD_SIZE; c++ )
         board[r][c].highlight = row >= 0 && legalMove(board, turn, row, col, r, c);
   }

int gameStatus(ChessBoardType **board, char turn)
   {
   for( int row = 0; row < BOARD_SIZE; row++ )
      for( int col = 0; col < BOARD_SIZE; col++ )
         if( board[row][col].side == turn )
            for( int r = 0; r < BOARD_SIZE; r++ )
               for( int c = 0; c < BOARD_SIZE; c++ )
                  if( legalMove(board, turn, row, col, r, c) ) return 0;
   return isInCheck(board, turn) ? 1 : 2;
   }
