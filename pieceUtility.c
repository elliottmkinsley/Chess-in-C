#include "chessUtility.h"

bool checkBishopPositions( ChessBoardType **board, char currentTurn, int currentRow, int currentCol, int initialRow, int initialCol, int *currentState )
   {
   // initialize functions/variables
      int wkgRow, wkgCol;
      char oppositeSide = determineOppositeSide( currentTurn );

   // check up left along the diagonal
   for (wkgRow = initialRow - 1, wkgCol = initialCol - 1; wkgRow >= 0 && wkgCol >= 0; wkgRow--, wkgCol--)
      {
      if( *currentState == CHECK && board[ wkgRow ][ wkgCol ].type == KING && board[ wkgRow ][ wkgCol ].side == oppositeSide )
         {

         return true;
         }

      // stop searching if a piece from the current turn is found
      if( board[ wkgRow ][ wkgCol ].side == currentTurn )
         {

         break;
         }

      // stop searching and report true if current positions match with search
      if( wkgRow == currentRow && wkgCol == currentCol )
         {

         return true;
         }

      // check if the current search index hits an opponent
      if( board[ wkgRow ][ wkgCol ].side == oppositeSide )
         {

         // if this matches the current positions report true
         if( wkgRow == currentRow && wkgCol == currentCol )
            {

            return true;
            }

         break;
         }
      }

   // check up right along the diagonal
   for( wkgRow = initialRow - 1, wkgCol = initialCol + 1; wkgRow >= 0 && wkgCol < BOARD_SIZE; wkgRow--, wkgCol++ )
      {

      if( *currentState == CHECK && board[ wkgRow ][ wkgCol ].type == KING && board[ wkgRow ][ wkgCol ].side == oppositeSide )
        {

        return true;
        }

      // stop searching if a piece from the current turn is found
      if( board[ wkgRow ][ wkgCol ].side == currentTurn )
         {

         break;
         }

      // stop searching and report true if current positions match with search
      if( wkgRow == currentRow && wkgCol == currentCol )
         {

         return true;
         }

      // check if the current search index hits an opponent
      if( board[ wkgRow ][ wkgCol ].side == oppositeSide )
         {

         // if this matches the current positions report true
         if( wkgRow == currentRow && wkgCol == currentCol )
            {

            return true;
            }

         break;
         }
      }

   // check up right along the diagonal
   for( wkgRow = initialRow + 1, wkgCol = initialCol + 1; wkgRow < BOARD_SIZE && wkgCol < BOARD_SIZE; wkgRow++, wkgCol++  )
      {

      if( *currentState == CHECK && board[ wkgRow ][ wkgCol ].type == KING && board[ wkgRow ][ wkgCol ].side == oppositeSide )
        {

        return true;
        }

      // stop searching if a piece from the current turn is found
      if( board[ wkgRow ][ wkgCol ].side == currentTurn )
         {

         break;
         }

      // stop searching and report true if current positions match with search
      if( wkgRow == currentRow && wkgCol == currentCol )
         {

         return true;
         }

      // check if the current search index hits an opponent
      if( board[ wkgRow ][ wkgCol ].side == oppositeSide )
         {

         // if this matches the current positions report true
         if( wkgRow == currentRow && wkgCol == currentCol )
            {

            return true;
            }

         break;
         }
      }

   // check to the bishop diagonal towards the lower left
   for( wkgRow = initialRow + 1, wkgCol = initialCol - 1; wkgRow < BOARD_SIZE && wkgCol >= 0; wkgRow++, wkgCol-- )
      {

      if( *currentState == CHECK && board[ wkgRow ][ wkgCol ].type == KING && board[ wkgRow ][ wkgCol ].side == oppositeSide )
         {

         return true;
         }

      // stop searching if a piece from the current turn is found
      if( board[ wkgRow ][ wkgCol ].side == currentTurn )
         {

         break;
         }

      // stop searching and report true if current positions match with search
      if( wkgRow == currentRow && wkgCol == currentCol )
         {

         return true;
         }

      // check if the current search index hits an opponent
      if( board[ wkgRow ][ wkgCol ].side == oppositeSide )
         {

         // if this matches the current positions report true
         if( wkgRow == currentRow && wkgCol == currentCol )
            {

            return true;
            }

         break;
         }
      }

   // if no positions match return false
   return false;
   }

bool checkRookPositions( ChessBoardType **board, char currentTurn, int currentRow, int currentCol, int initialRow, int initialCol, int *currentState )
   {
   // initialize functions/variables
        int wkgIndex;
        char oppositeSide;

   oppositeSide = determineOppositeSide( currentTurn );

    // Check if the user input a teammate
   if( *currentState != CHECK && board[ currentRow ][ currentCol ].side == currentTurn )
      {

      return false;
      }

  // check upwards of the rook starting one ahead
  for( wkgIndex = initialRow - 1; wkgIndex >= 0; wkgIndex-- )
     {

     // check to see if the opponents king is put into check
     if( *currentState == CHECK && board[ wkgIndex ][ initialCol ].type == KING && board[ wkgIndex ][ initialCol ].side == oppositeSide )
        {

        return true;
        }

     // stop searching if a piece from the current turn is found
     if( board[ wkgIndex ][ initialCol ].side == currentTurn )
        {

        break;
        }

     // stop searching and report true if current positions match with search
     if( wkgIndex == currentRow && initialCol == currentCol )
        {

        return true;
        }

     // check if the current search index hits an opponent
     if( board[ wkgIndex ][ initialCol ].side == oppositeSide )
        {

        // if this matches the current positions report true
        if( wkgIndex == currentRow && initialCol == currentCol )
           {

           return true;
           }

        break;
        }
     }

  // check downwards of the rook starting one behind
  for( wkgIndex = initialRow + 1; wkgIndex < BOARD_SIZE; wkgIndex++ )
     {

     // check to see if the opponents king is put into check
     if( *currentState == CHECK && board[ wkgIndex ][ initialCol ].type == KING && board[ wkgIndex ][ initialCol ].side == oppositeSide )
        {

        return true;
        }

     // stop searching if a piece from the current turn is found
     if( board[ wkgIndex ][ initialCol ].side == currentTurn )
        {

        break;
        }

     // stop searching and report true if current positions match with search
     if( wkgIndex == currentRow && initialCol == currentCol )
        {

        return true;
        }

     // check if the current search index hits an opponent
     if( board[ wkgIndex ][ initialCol ].side == oppositeSide )
        {

        // if this matches the current positions report true
        if( wkgIndex == currentRow && initialCol == currentCol )
           {

           return true;
           }

        break;
        }
     }

  // check to the right of the rook starting one to the right
  for( wkgIndex = initialCol + 1; wkgIndex < BOARD_SIZE; wkgIndex++ )
     {

     // check to see if the opponents king is put into check
     if( *currentState == CHECK && board[ initialRow ][ wkgIndex ].type == KING && board[ initialRow ][ wkgIndex ].side == oppositeSide )
        {

        return true;
        }

     // stop searching if a piece from the current turn is found
     if( board[ initialRow ][ wkgIndex ].side == currentTurn )
        {

        break;
        }

     // stop searching and report true if current positions match with search
     if( initialRow == currentRow && wkgIndex == currentCol )
        {

        return true;
        }

     // check if the current search index hits an opponent
     if( board[ initialRow ][ wkgIndex ].side == oppositeSide )
        {

        // if this matches the current positions report true
        if( initialRow == currentRow && wkgIndex == currentCol )
           {

           return true;
           }

        break;
        }
     }

  // check to the left of the rook starting one to the left
  for( wkgIndex = initialCol - 1; wkgIndex >= 0; wkgIndex-- )
     {

     // check to see if the opponents king is put into check
     if( *currentState == CHECK && board[ initialRow ][ wkgIndex ].type == KING && board[ initialRow ][ wkgIndex ].side == oppositeSide )
        {

        return true;
        }

     // stop searching if a piece from the current turn is found
     if( board[ initialRow ][ wkgIndex ].side == currentTurn )
        {

        break;
        }

     // stop searching and report true if current positions match with search
     if( initialRow == currentRow && wkgIndex == currentCol )
        {

        return true;
        }

     // check if the current search index hits an opponent
     if( board[ initialRow ][ wkgIndex ].side == oppositeSide )
        {

        // if this matches the current positions report true
        if( initialRow == currentRow && wkgIndex == currentCol )
           {

           return true;
           }

        break;
        }
     }

   // if no positions match return false
   return false;
   }

// The caller only tests squares on the board.
bool checkKnightPositions( ChessBoardType **board, char currentTurn, int currentRow,
                           int currentCol, int initialRow, int initialCol, int *currentState )
   {
   int dr = abs(currentRow - initialRow), dc = abs(currentCol - initialCol);
   (void)currentState;
   return dr * dc == 2 && board[currentRow][currentCol].side != currentTurn;
   }

bool checkPawnPositions( ChessBoardType **board, char currentTurn, int currentRow,
                         int currentCol, int initialRow, int initialCol,
                         int *currentState, bool initialPawn )
   {
   int step = currentTurn == 'P' ? -1 : 1;
   int advance = (currentRow - initialRow) * step;
   if( abs(currentCol - initialCol) == 1 && advance == 1 )
      return *currentState == CHECK ||
             board[currentRow][currentCol].side == determineOppositeSide(currentTurn);

   if( *currentState == CHECK || currentCol != initialCol ||
       board[currentRow][currentCol].type != NON_PLAYER )
      return false;

   return advance == 1 || (initialPawn && advance == 2 &&
                           board[initialRow + step][initialCol].type == NON_PLAYER);
   }

bool checkKingPositions( ChessBoardType **board, char currentTurn, int currentRow,
                         int currentCol, int initialRow, int initialCol, int *currentState )
   {
   int distance = abs(currentCol - initialCol);
   if( distance <= 1 && abs(currentRow - initialRow) <= 1 )
      return board[currentRow][currentCol].side != currentTurn;

   // Castling is a move, never an attack. Check the transit square as well.
   int home = currentTurn == 'P' ? 7 : 0;
   if( *currentState == CHECK || initialRow != home || currentRow != home ||
       initialCol != 4 || distance != 2 || board[home][4].hasMoved )
      return false;
   int rookCol = currentCol == 6 ? 7 : 0;
   int step = currentCol == 6 ? 1 : -1;
   ChessBoardType rook = board[home][rookCol];
   if( rook.type != ROOK || rook.side != currentTurn || rook.hasMoved )
      return false;
   for( int col = 4 + step; col != rookCol; col += step )
      if( board[home][col].type != NON_PLAYER )
         return false;
   return !isInCheck(board, currentTurn) &&
          !putsOwnKingInCheck(board, currentTurn, home, 4, home, 4 + step);
   }

void pieceMoveHelper( ChessBoardType **board, int initialRow, int initialCol, int currentRow, int currentCol, char currentType, char currentTurn )
  {

   board[ currentRow ][ currentCol ].type = currentType;
   board[ currentRow ][ currentCol ].side = currentTurn;
   board[ initialRow ][ initialCol ].type = 'X';
   board[ initialRow ][ initialCol ].side = NON_PLAYER;
  }
