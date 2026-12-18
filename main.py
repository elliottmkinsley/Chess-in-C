# main.py
import pygame
from SubProcess import ChessEngine, ENGINE
import asyncio

# Initialize pygame
pygame.display.init()
pygame.font.init()

# Define constants

# Window size
WIDTH, HEIGHT = 640, 688

# Row and col size
ROWS, COLS = 8, 8

# Size of each square
SQUARE_SIZE = WIDTH // COLS

# Board colors
WHITE = (255, 255, 255)
BLACK = (0, 0, 0)
TEAL = (100, 139, 133)
CREAM = (233, 231, 211)

# Transparent green background
HIGHLIGHT_COLOR = (0, 255, 0, 100)

# Orange border for selected piece
SELECTED_COLOR = (248, 166, 71)

# Remap chess pieces from C program
C_PIECE_TO_PYGAME = {

    'R': 'wr',  # White rook
    'G': 'wn',  # White knight
    'B': 'wb',  # White bishop
    'Q': 'wq',  # White queen
    'K': 'wk',  # White king
    'P': 'wp',  # White pawn
    'r': 'br',  # Black rook
    'g': 'bn',  # Black knight
    'b': 'bb',  # Black bishop
    'q': 'bq',  # Black queen
    'k': 'bk',  # Black king
    'p': 'bp',  # Black pawn
    'X': '--',  # Empty square
    }

# Draw the six silhouettes at double resolution with no external artwork.
def piece_image(name):
    canvas = pygame.Surface((200, 200), pygame.SRCALPHA)
    face, ink = ((252, 248, 231), (29, 43, 54))
    if name[0] == 'b':
        face, ink = (36, 50, 66), (242, 233, 207)

    def shape(points):
        pygame.draw.polygon(canvas, face, points)
        pygame.draw.lines(canvas, ink, True, points, 5)

    def disk(center, radius):
        pygame.draw.circle(canvas, face, center, radius)
        pygame.draw.circle(canvas, ink, center, radius, 5)

    piece = name[1]
    if piece == 'p':
        shape([(88, 86), (112, 86), (119, 126), (143, 154), (57, 154), (81, 126)])
        disk((100, 68), 31)
    elif piece == 'n':
        shape([(52, 154), (95, 92), (54, 110), (35, 93), (77, 50),
               (76, 26), (101, 40), (128, 45), (149, 72), (154, 154)])
        pygame.draw.circle(canvas, ink, (82, 66), 6)
        pygame.draw.lines(canvas, ink, False, [(112, 57), (130, 81), (134, 132)], 5)
    elif piece == 'r':
        shape([(52, 154), (72, 130), (72, 81), (48, 68), (48, 35),
               (72, 35), (72, 53), (88, 53), (88, 35), (112, 35),
               (112, 53), (128, 53), (128, 35), (152, 35), (152, 68),
               (128, 81), (128, 130), (148, 154)])
        pygame.draw.line(canvas, ink, (70, 85), (130, 85), 5)
    else:
        shape([(52, 154), (80, 119), (81, 93), (119, 93), (120, 119), (148, 154)])
        if piece == 'b':
            disk((100, 31), 11)
            shape([(100, 34), (133, 74), (118, 106), (82, 106), (67, 74)])
            pygame.draw.line(canvas, ink, (97, 78), (119, 51), 6)
        elif piece == 'q':
            shape([(73, 102), (44, 48), (79, 75), (100, 31),
                   (121, 75), (156, 48), (127, 102)])
            for position in [(44, 48), (100, 31), (156, 48)]:
                disk(position, 10)
        else:
            shape([(93, 63), (93, 42), (76, 42), (76, 29), (93, 29), (93, 13),
                   (107, 13), (107, 29), (124, 29), (124, 42), (107, 42), (107, 63)])
            shape([(72, 102), (51, 78), (66, 55), (100, 63), (134, 55), (149, 78), (128, 102)])
        shape([(67, 98), (133, 98), (133, 111), (67, 111)])
    shape([(49, 151), (151, 151), (161, 173), (39, 173)])
    return pygame.transform.smoothscale(canvas, (SQUARE_SIZE, SQUARE_SIZE))


PIECE_IMAGES = {name: piece_image(name) for name in C_PIECE_TO_PYGAME.values() if name != '--'}

# Initialize the window based on width and height pixel count
WIN = pygame.display.set_mode( ( WIDTH, HEIGHT ) )

# set the window caption to chess
pygame.display.set_caption('Chess')

# Function name: draw_chessboard
# Process: creates a board of squares for rows and columns (8 for both)
#  make each square opposite colors using modulo 2
#  rectify (draw) each of these pieces to the board
# Input: current window
# Output: a drawn chessboard
# Dependencies: rect
def draw_chessboard(win):

    #initialize each color in array to alternate
    colors = [ CREAM, TEAL ]

    # for loop to make a chessboard
    for row in range( ROWS ):

        for col in range( COLS ):

            color = colors[ ( row + col ) % 2 ]
            pygame.draw.rect( win, color, ( col * SQUARE_SIZE,
                             row * SQUARE_SIZE, SQUARE_SIZE, SQUARE_SIZE ) )

# Function name: draw_highlights
# Process: goes over each highlight in 2d array, if the highlight is 1 (true)
# highlight the current square with transparent green
# Input: current window, highlighting array
# Output: a highlighted chessboard
# Dependencies: fill, blit
def draw_highlights(win, highlights):

    for row in range( ROWS ):

        for col in range( COLS ):

            # check if the board at current index is true for highlighting
            if highlights[row][col] == '1':

                # define surface to fill ( current square )
                highlight_surface = pygame.Surface( ( SQUARE_SIZE, SQUARE_SIZE ),
                                                                     pygame.SRCALPHA )

                # fill the current square with transparent green
                highlight_surface.fill( ( 0, 255, 0, 100 ) )

                # blit (basically another draw but for image ) green surface onto square position
                win.blit(highlight_surface, (col * SQUARE_SIZE, row * SQUARE_SIZE))

# Function name: draw_selected
# Process: at the selected position, the current square will turn red
#  for selecting a piece before moving
# Input: current window, selected piece position
# Output: a red square around the selected piece
# Dependencies: rect
def draw_selected(win, selected_pos):

    # check if valid selected position
    if selected_pos:

        # if true, assign the row and col to selected_position
        row, col = selected_pos

        # draw a red border around the selected square
        pygame.draw.rect( win, SELECTED_COLOR,
                         ( col * SQUARE_SIZE, row * SQUARE_SIZE, SQUARE_SIZE, SQUARE_SIZE), 3)

# Function name: draw_pieces
# Process: draw each piece on the current board
# Input: current window, piece board, side board
# Output: every piece and adjacent side of the current board
# ( overlaps ontop of plane board with no pieces )
# Dependencies: get, blit
def draw_pieces(win, board, sides):

    # traverse all conditional boards ( piece, sides )
    for row in range(ROWS):

        for col in range(COLS):

            # assign the current piece
            piece = board[ row ][ col ]

            # assign the current side
            side = sides[ row ][ col ]

            # check if the current square is empty
            if piece == 'X':
                pygame_piece = '--'  # No piece for an empty square
            else:

                # check if the current side is white
                if side == 'P':

                    # get the current white piece
                    pygame_piece = C_PIECE_TO_PYGAME.get( piece.upper(), '--' )

                # check if the current side is black
                elif side == 'O':

                    # get the current black piece
                    pygame_piece = C_PIECE_TO_PYGAME.get( piece.lower(), '--' )

            # if the current piece is not empty
            if pygame_piece != '--':

                # get the current piece image
                image = PIECE_IMAGES.get( pygame_piece )

                # if getting the image was a success
                if image:

                    # try to draw the image to the screen
                    try:
                        win.blit(image, ( col * SQUARE_SIZE, row * SQUARE_SIZE ) )

                    # otherwise throw an exception for not drawing
                    except Exception as e:
                        print( f"Error blitting image for piece '{ pygame_piece }': { e }" )

                # otherwise, no image found and report
                else:
                    print( f"No image found for piece '{ pygame_piece }'." )

# Function name: get_board_pos
# Process: converts the x and y pixel to the selected board position
# this was redone so that the squares are more aligned.
# Input: x pixel cordinate, y pixel cordinate
# Output: every piece and adjacent side of the current board
# ( overlaps ontop of plane board with no pieces )
# Dependencies: NONE
def get_board_pos( x, y ):
    return y // SQUARE_SIZE, x // SQUARE_SIZE

def draw_status(win, current_player, condition):
    status = {1: 'Checkmate', 2: 'Stalemate'}.get(condition)
    if not status:
        status = "White to move" if current_player == 'P' else "Black to move"
    pygame.draw.rect(win, (29, 43, 54), (0, WIDTH, WIDTH, HEIGHT - WIDTH))
    font = pygame.font.Font(None, 30)
    win.blit(font.render(status, True, WHITE), (16, WIDTH + 14))
    hint = font.render('Esc to exit', True, (179, 203, 201))
    win.blit(hint, (WIDTH - hint.get_width() - 16, WIDTH + 14))


async def main( chess_board, chess_sides, chess_highlights, c_engine ):

    # create a clock for framerate
    clock = pygame.time.Clock()

    selected_piece = None
    current_player = 'P'
    selected_pos = None
    game_condition = 0

    # initialize local variables
    run = True

    # this is the main game loop to handle conditions
    while run:

        # set FPS to 60
        clock.tick( 60 )

        # Yield to other tasks between frames.
        await asyncio.sleep(0)

        # check for each event
        for event in pygame.event.get():

            if event.type == pygame.QUIT or (event.type == pygame.KEYDOWN and event.key == pygame.K_ESCAPE):
                run = False
                break

            if game_condition or event.type != pygame.MOUSEBUTTONDOWN:
                continue

            if event.button == 1 and 0 <= event.pos[0] < WIDTH and 0 <= event.pos[1] < WIDTH:
                # determine mouseclick coordinates (in pixels)
                x, y = event.pos

                # get the board positon (indexes) from the pixels
                row, col = get_board_pos(x, y)

                # check to see if this is the first click (selecting)
                if not selected_piece:

                    # get the current piece type
                    selected_piece = chess_board[ row ][ col ]

                    # get the current piece side (either (O)ponent, (P)layer)
                    side = chess_sides[ row ][ col ]

                    # check to see if the selected side is current player
                        # and not empty (no pieces)
                    if side == current_player and selected_piece != 'X':

                        # assign the selected position
                        selected_pos = (row, col)

                        # Send the selection to C program to get highlights
                        game_condition, new_board, new_sides, new_highlights = c_engine.select_piece( row, col )

                        # check to see if there is new information
                        if new_board and new_sides and new_highlights:

                            # make the conditional boards equal the updated board
                            chess_board = new_board
                            chess_sides = new_sides
                            chess_highlights = new_highlights

                    # otherwise ignore since its not the players piece
                    else:
                        selected_piece = None
                        selected_pos = None

                # otherwise, its in the moving state (post selecting)
                else:

                    # assign the end row/col (where the user selected)
                    end_row, end_col = row, col

                    # move the pieces using chess engine, capture pieces, highlights, and sides
                    game_condition, new_board, new_sides, new_highlights = c_engine.move_piece( end_row, end_col )

                    # Check if the move was valid by comparing boards
                    if new_board != chess_board or new_sides != chess_sides:

                        # Move was valid, move the pieces in python
                        chess_board = new_board
                        chess_sides = new_sides

                        # Switch sides after a successful move
                        current_player = 'O' if current_player == 'P' else 'P'
                    chess_highlights = new_highlights
                    selected_piece = None
                    selected_pos = None

        # Draw everything
        draw_chessboard( WIN )
        draw_highlights( WIN, chess_highlights )
        draw_selected( WIN, selected_pos )
        draw_pieces( WIN, chess_board, chess_sides )
        draw_status(WIN, current_player, game_condition)

        pygame.display.update()


if __name__ == "__main__":
    if not ENGINE.is_file():
        raise SystemExit("Compile the C engine first. See the build instructions in README.md.")
    c_engine = ChessEngine()
    try:
        asyncio.run(main(*c_engine.get_initial_board(), c_engine))
    finally:
        c_engine.close()
        pygame.quit()
