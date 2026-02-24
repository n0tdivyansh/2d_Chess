// ---------------------------------------------
// Section: Includes, Constants, Enums
// ---------------------------------------------

#include <SFML/Graphics.hpp>
#include <iostream>
#include <map>
#include <string>
#include <vector>

// Board dimensions
const int BOARD_SIZE = 8;
const float TILE_SIZE = 80.0f;
const float BOARD_OFFSET_X = 50.0f;
const float BOARD_OFFSET_Y = 50.0f;
const float SIDEBAR_WIDTH = 250.0f;
const float WINDOW_WIDTH =
    BOARD_OFFSET_X * 2 + TILE_SIZE * BOARD_SIZE + SIDEBAR_WIDTH;
const float WINDOW_HEIGHT = BOARD_OFFSET_Y * 2 + TILE_SIZE * BOARD_SIZE;

// Piece image assets directory
const std::string ASSETS_DIR = "assets/pieces/";

// Colors
const sf::Color LIGHT_TILE(240, 216, 181);
const sf::Color DARK_TILE(181, 136, 99);
const sf::Color SELECTED_COLOR(255, 255, 0, 180);
const sf::Color LEGAL_MOVE_COLOR(100, 200, 100, 120);
const sf::Color SIDEBAR_BG(250, 250, 250);
const sf::Color TEXT_COLOR(50, 50, 50);

// Enums
enum class PieceType { NONE, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

enum class PieceColor { NONE, WHITE, BLACK };

// ---------------------------------------------
// Section: Piece Structs and Board Representation
// ---------------------------------------------

struct Piece {
  PieceType type;
  PieceColor color;
  bool hasMoved; // Used for pawn double move logic

  Piece() : type(PieceType::NONE), color(PieceColor::NONE), hasMoved(false) {}
  Piece(PieceType t, PieceColor c) : type(t), color(c), hasMoved(false) {}

  bool isEmpty() const { return type == PieceType::NONE; }

  char getSymbol() const {
    if (type == PieceType::NONE)
      return ' ';
    char symbol = ' ';
    switch (type) {
    case PieceType::KING:
      symbol = 'K';
      break;
    case PieceType::QUEEN:
      symbol = 'Q';
      break;
    case PieceType::ROOK:
      symbol = 'R';
      break;
    case PieceType::BISHOP:
      symbol = 'B';
      break;
    case PieceType::KNIGHT:
      symbol = 'N';
      break;
    case PieceType::PAWN:
      symbol = 'P';
      break;
    default:
      symbol = ' ';
      break;
    }
    return symbol;
  }

  std::string getImageFileName() const {
    if (type == PieceType::NONE)
      return "";

    std::string colorPrefix =
        (color == PieceColor::WHITE) ? "white_" : "black_";
    std::string pieceName;

    switch (type) {
    case PieceType::KING:
      pieceName = "king";
      break;
    case PieceType::QUEEN:
      pieceName = "queen";
      break;
    case PieceType::ROOK:
      pieceName = "rook";
      break;
    case PieceType::BISHOP:
      pieceName = "bishop";
      break;
    case PieceType::KNIGHT:
      pieceName = "knight";
      break;
    case PieceType::PAWN:
      pieceName = "pawn";
      break;
    default:
      return "";
    }

    return colorPrefix + pieceName + ".png";
  }
};

struct Position {
  int row, col;
  Position() : row(-1), col(-1) {}
  Position(int r, int c) : row(r), col(c) {}
  bool isValid() const {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
  }
  bool operator==(const Position &other) const {
    return row == other.row && col == other.col;
  }
};

// Board representation
Piece board[BOARD_SIZE][BOARD_SIZE];

// Initialize the board with starting position
void initializeBoard() {
  // Clear board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = Piece();
    }
  }

  // Set up black pieces (top of board)
  board[0][0] = Piece(PieceType::ROOK, PieceColor::BLACK);
  board[0][1] = Piece(PieceType::KNIGHT, PieceColor::BLACK);
  board[0][2] = Piece(PieceType::BISHOP, PieceColor::BLACK);
  board[0][3] = Piece(PieceType::QUEEN, PieceColor::BLACK);
  board[0][4] = Piece(PieceType::KING, PieceColor::BLACK);
  board[0][5] = Piece(PieceType::BISHOP, PieceColor::BLACK);
  board[0][6] = Piece(PieceType::KNIGHT, PieceColor::BLACK);
  board[0][7] = Piece(PieceType::ROOK, PieceColor::BLACK);

  for (int i = 0; i < BOARD_SIZE; i++) {
    board[1][i] = Piece(PieceType::PAWN, PieceColor::BLACK);
  }

  // Set up white pieces (bottom of board)
  for (int i = 0; i < BOARD_SIZE; i++) {
    board[6][i] = Piece(PieceType::PAWN, PieceColor::WHITE);
  }

  board[7][0] = Piece(PieceType::ROOK, PieceColor::WHITE);
  board[7][1] = Piece(PieceType::KNIGHT, PieceColor::WHITE);
  board[7][2] = Piece(PieceType::BISHOP, PieceColor::WHITE);
  board[7][3] = Piece(PieceType::QUEEN, PieceColor::WHITE);
  board[7][4] = Piece(PieceType::KING, PieceColor::WHITE);
  board[7][5] = Piece(PieceType::BISHOP, PieceColor::WHITE);
  board[7][6] = Piece(PieceType::KNIGHT, PieceColor::WHITE);
  board[7][7] = Piece(PieceType::ROOK, PieceColor::WHITE);
}

// ---------------------------------------------
// Section: Move Generation (Rook, Bishop, Knight, Pawn, Queen, King)
// ---------------------------------------------

// Forward declarations for check detection
Position findKing(PieceColor color);
bool isSquareAttacked(const Position &pos, PieceColor attackerColor);
bool wouldBeInCheck(const Position &from, const Position &to,
                    PieceColor kingColor);

// Check if a move is on the board and doesn't capture own piece
bool isValidTarget(const Position &pos, PieceColor currentColor) {
  if (!pos.isValid())
    return false;
  Piece &target = board[pos.row][pos.col];
  return target.isEmpty() || target.color != currentColor;
}

// Generate moves for sliding pieces (Rook, Bishop, Queen)
void addSlidingMoves(std::vector<Position> &moves, const Position &from,
                     int rowDir, int colDir, PieceColor currentColor) {
  Position current(from.row + rowDir, from.col + colDir);

  while (current.isValid()) {
    Piece &target = board[current.row][current.col];

    if (target.isEmpty()) {
      moves.push_back(current);
    } else {
      if (target.color != currentColor) {
        moves.push_back(current); // Capture
      }
      break; // Blocked
    }

    current.row += rowDir;
    current.col += colDir;
  }
}

// Rook moves: horizontal and vertical
std::vector<Position> getRookMoves(const Position &from, PieceColor color) {
  std::vector<Position> moves;

  // Four directions: up, down, left, right
  addSlidingMoves(moves, from, -1, 0, color); // Up
  addSlidingMoves(moves, from, 1, 0, color);  // Down
  addSlidingMoves(moves, from, 0, -1, color); // Left
  addSlidingMoves(moves, from, 0, 1, color);  // Right

  return moves;
}

// Bishop moves: diagonals
std::vector<Position> getBishopMoves(const Position &from, PieceColor color) {
  std::vector<Position> moves;

  // Four diagonal directions
  addSlidingMoves(moves, from, -1, -1, color); // Up-left
  addSlidingMoves(moves, from, -1, 1, color);  // Up-right
  addSlidingMoves(moves, from, 1, -1, color);  // Down-left
  addSlidingMoves(moves, from, 1, 1, color);   // Down-right

  return moves;
}

// Queen moves: combination of rook and bishop
std::vector<Position> getQueenMoves(const Position &from, PieceColor color) {
  std::vector<Position> moves = getRookMoves(from, color);
  std::vector<Position> bishopMoves = getBishopMoves(from, color);
  moves.insert(moves.end(), bishopMoves.begin(), bishopMoves.end());
  return moves;
}

// Knight moves: L-shaped
std::vector<Position> getKnightMoves(const Position &from, PieceColor color) {
  std::vector<Position> moves;

  // All 8 possible L-shaped moves
  int offsets[8][2] = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
                       {1, -2},  {1, 2},  {2, -1},  {2, 1}};

  for (int i = 0; i < 8; i++) {
    Position target(from.row + offsets[i][0], from.col + offsets[i][1]);
    if (isValidTarget(target, color)) {
      moves.push_back(target);
    }
  }

  return moves;
}

// King moves: one square in any direction
std::vector<Position> getKingMoves(const Position &from, PieceColor color) {
  std::vector<Position> moves;

  // All 8 surrounding squares
  for (int dr = -1; dr <= 1; dr++) {
    for (int dc = -1; dc <= 1; dc++) {
      if (dr == 0 && dc == 0)
        continue;
      Position target(from.row + dr, from.col + dc);
      if (isValidTarget(target, color)) {
        moves.push_back(target);
      }
    }
  }

  return moves;
}

// Pawn moves: forward + diagonal capture + double move from start
std::vector<Position> getPawnMoves(const Position &from, PieceColor color) {
  std::vector<Position> moves;

  int direction = (color == PieceColor::WHITE) ? -1 : 1;
  int startRow = (color == PieceColor::WHITE) ? 6 : 1;

  // Forward move
  Position forward(from.row + direction, from.col);
  if (forward.isValid() && board[forward.row][forward.col].isEmpty()) {
    moves.push_back(forward);

    // Double move from starting position
    if (from.row == startRow) {
      Position doubleForward(from.row + 2 * direction, from.col);
      if (doubleForward.isValid() &&
          board[doubleForward.row][doubleForward.col].isEmpty()) {
        moves.push_back(doubleForward);
      }
    }
  }

  // Diagonal captures
  Position captureLeft(from.row + direction, from.col - 1);
  if (captureLeft.isValid() &&
      !board[captureLeft.row][captureLeft.col].isEmpty() &&
      board[captureLeft.row][captureLeft.col].color != color) {
    moves.push_back(captureLeft);
  }

  Position captureRight(from.row + direction, from.col + 1);
  if (captureRight.isValid() &&
      !board[captureRight.row][captureRight.col].isEmpty() &&
      board[captureRight.row][captureRight.col].color != color) {
    moves.push_back(captureRight);
  }

  return moves;
}

// Get pseudo-legal moves for any piece (doesn't check for pins/checks)
std::vector<Position> getPseudoLegalMoves(const Position &from) {
  if (!from.isValid())
    return {};

  Piece &piece = board[from.row][from.col];
  if (piece.isEmpty())
    return {};

  switch (piece.type) {
  case PieceType::PAWN:
    return getPawnMoves(from, piece.color);
  case PieceType::KNIGHT:
    return getKnightMoves(from, piece.color);
  case PieceType::BISHOP:
    return getBishopMoves(from, piece.color);
  case PieceType::ROOK:
    return getRookMoves(from, piece.color);
  case PieceType::QUEEN:
    return getQueenMoves(from, piece.color);
  case PieceType::KING:
    return getKingMoves(from, piece.color);
  default:
    return {};
  }
}

// Find the king of a given color
Position findKing(PieceColor color) {
  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      Piece &piece = board[row][col];
      if (piece.type == PieceType::KING && piece.color == color) {
        return Position(row, col);
      }
    }
  }
  return Position(); // Should never happen in a valid game
}

// Check if a square is attacked by the given color
bool isSquareAttacked(const Position &pos, PieceColor attackerColor) {
  if (!pos.isValid())
    return false;

  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      Piece &piece = board[row][col];
      if (piece.isEmpty() || piece.color != attackerColor)
        continue;

      std::vector<Position> moves = getPseudoLegalMoves(Position(row, col));
      for (const Position &move : moves) {
        if (move == pos)
          return true;
      }
    }
  }
  return false;
}

// Check if making a move would leave the king in check
bool wouldBeInCheck(const Position &from, const Position &to,
                    PieceColor kingColor) {
  // Save the state
  Piece movingPiece = board[from.row][from.col];
  Piece capturedPiece = board[to.row][to.col];

  // Make the move temporarily
  board[to.row][to.col] = movingPiece;
  board[from.row][from.col] = Piece();

  // Find king position (might have moved if the moving piece is the king)
  Position kingPos =
      (movingPiece.type == PieceType::KING) ? to : findKing(kingColor);

  // Check if king is attacked
  PieceColor enemyColor =
      (kingColor == PieceColor::WHITE) ? PieceColor::BLACK : PieceColor::WHITE;
  bool inCheck = isSquareAttacked(kingPos, enemyColor);

  // Restore the state
  board[from.row][from.col] = movingPiece;
  board[to.row][to.col] = capturedPiece;

  return inCheck;
}

// Get legal moves (excludes moves that would leave king in check)
std::vector<Position> getLegalMoves(const Position &from) {
  if (!from.isValid())
    return {};

  Piece &piece = board[from.row][from.col];
  if (piece.isEmpty())
    return {};

  std::vector<Position> pseudoLegal = getPseudoLegalMoves(from);
  std::vector<Position> legal;

  for (const Position &move : pseudoLegal) {
    if (!wouldBeInCheck(from, move, piece.color)) {
      legal.push_back(move);
    }
  }

  return legal;
}

// Check if a player is in check
bool isInCheck(PieceColor color) {
  Position kingPos = findKing(color);
  PieceColor enemyColor =
      (color == PieceColor::WHITE) ? PieceColor::BLACK : PieceColor::WHITE;
  return isSquareAttacked(kingPos, enemyColor);
}

// Check if a player has any legal moves
bool hasLegalMoves(PieceColor color) {
  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      Piece &piece = board[row][col];
      if (piece.isEmpty() || piece.color != color)
        continue;

      std::vector<Position> moves = getLegalMoves(Position(row, col));
      if (!moves.empty())
        return true;
    }
  }
  return false;
}

// Check for checkmate
bool isCheckmate(PieceColor color) {
  return isInCheck(color) && !hasLegalMoves(color);
}

// Check for stalemate
bool isStalemate(PieceColor color) {
  return !isInCheck(color) && !hasLegalMoves(color);
}

// ---------------------------------------------
// Section: Game State (turns, selection, legal moves)
// ---------------------------------------------

enum class GameStatus { PLAYING, CHECK, CHECKMATE, STALEMATE };

struct GameState {
  PieceColor currentTurn;
  Position selectedPiece;
  std::vector<Position> legalMoves;
  GameStatus status;
  PieceColor winner; // Only valid if status is CHECKMATE
  bool waitingForPromotion;
  Position promotionPos;

  GameState()
      : currentTurn(PieceColor::WHITE), status(GameStatus::PLAYING),
        winner(PieceColor::NONE), waitingForPromotion(false) {}

  void reset() {
    currentTurn = PieceColor::WHITE;
    selectedPiece = Position();
    legalMoves.clear();
    status = GameStatus::PLAYING;
    winner = PieceColor::NONE;
    waitingForPromotion = false;
    promotionPos = Position();
    initializeBoard();
  }

  void updateGameStatus() {
    if (isCheckmate(currentTurn)) {
      status = GameStatus::CHECKMATE;
      winner = (currentTurn == PieceColor::WHITE) ? PieceColor::BLACK
                                                  : PieceColor::WHITE;
    } else if (isStalemate(currentTurn)) {
      status = GameStatus::STALEMATE;
    } else if (isInCheck(currentTurn)) {
      status = GameStatus::CHECK;
    } else {
      status = GameStatus::PLAYING;
    }
  }

  void selectPiece(const Position &pos) {
    if (!pos.isValid())
      return;

    Piece &piece = board[pos.row][pos.col];

    // Can only select pieces of current turn
    if (!piece.isEmpty() && piece.color == currentTurn) {
      selectedPiece = pos;
      legalMoves = getLegalMoves(pos);
    }
  }

  bool isLegalMove(const Position &pos) {
    for (const Position &move : legalMoves) {
      if (move == pos)
        return true;
    }
    return false;
  }

  void movePiece(const Position &to) {
    if (!selectedPiece.isValid() || !to.isValid())
      return;
    if (status == GameStatus::CHECKMATE || status == GameStatus::STALEMATE)
      return;

    // Move the piece
    board[to.row][to.col] = board[selectedPiece.row][selectedPiece.col];
    board[to.row][to.col].hasMoved = true;
    board[selectedPiece.row][selectedPiece.col] = Piece();

    // Pawn promotion — pause for user choice
    if (board[to.row][to.col].type == PieceType::PAWN) {
      if ((board[to.row][to.col].color == PieceColor::WHITE && to.row == 0) ||
          (board[to.row][to.col].color == PieceColor::BLACK && to.row == 7)) {
        waitingForPromotion = true;
        promotionPos = to;
        selectedPiece = Position();
        legalMoves.clear();
        return; // Don't switch turns yet
      }
    }

    // Switch turn
    currentTurn = (currentTurn == PieceColor::WHITE) ? PieceColor::BLACK
                                                     : PieceColor::WHITE;

    // Clear selection
    selectedPiece = Position();
    legalMoves.clear();

    // Update game status (check for checkmate/stalemate)
    updateGameStatus();
  }

  void completePromotion(PieceType chosenType) {
    if (!waitingForPromotion)
      return;

    board[promotionPos.row][promotionPos.col].type = chosenType;
    waitingForPromotion = false;
    promotionPos = Position();

    // Now switch turn
    currentTurn = (currentTurn == PieceColor::WHITE) ? PieceColor::BLACK
                                                     : PieceColor::WHITE;

    // Update game status
    updateGameStatus();
  }
};

// ---------------------------------------------
// Section: Rendering (board, pieces, highlights, UI panel)
// ---------------------------------------------

// Texture storage for piece images
std::map<std::string, sf::Texture> pieceTextures;
bool usingImages = false;

// Load piece textures from files
bool loadPieceTextures() {
  std::vector<std::string> pieceFiles = {
      "white_king.png",   "white_queen.png",  "white_rook.png",
      "white_bishop.png", "white_knight.png", "white_pawn.png",
      "black_king.png",   "black_queen.png",  "black_rook.png",
      "black_bishop.png", "black_knight.png", "black_pawn.png"};

  for (const std::string &fileName : pieceFiles) {
    sf::Texture texture;
    if (!texture.loadFromFile(ASSETS_DIR + fileName)) {
      std::cout << "Warning: Could not load " << fileName
                << ", falling back to text mode\n";
      return false;
    }
    pieceTextures[fileName] = texture;
  }

  std::cout << "Successfully loaded piece images\n";
  return true;
}

// Convert board position to screen coordinates
sf::Vector2f boardToScreen(int row, int col) {
  return sf::Vector2f(BOARD_OFFSET_X + col * TILE_SIZE,
                      BOARD_OFFSET_Y + row * TILE_SIZE);
}

// Convert screen coordinates to board position
Position screenToBoard(float x, float y) {
  int col = static_cast<int>((x - BOARD_OFFSET_X) / TILE_SIZE);
  int row = static_cast<int>((y - BOARD_OFFSET_Y) / TILE_SIZE);
  return Position(row, col);
}

// Draw the chess board
void drawBoard(sf::RenderWindow &window) {
  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      sf::RectangleShape tile(sf::Vector2f(TILE_SIZE, TILE_SIZE));
      tile.setPosition(boardToScreen(row, col));

      // Checkerboard pattern
      if ((row + col) % 2 == 0) {
        tile.setFillColor(LIGHT_TILE);
      } else {
        tile.setFillColor(DARK_TILE);
      }

      window.draw(tile);
    }
  }
}

// Draw selected piece highlight
void drawSelection(sf::RenderWindow &window, const Position &selected) {
  if (!selected.isValid())
    return;

  sf::RectangleShape highlight(sf::Vector2f(TILE_SIZE, TILE_SIZE));
  highlight.setPosition(boardToScreen(selected.row, selected.col));
  highlight.setFillColor(sf::Color::Transparent);
  highlight.setOutlineColor(SELECTED_COLOR);
  highlight.setOutlineThickness(4.0f);

  window.draw(highlight);
}

// Draw legal move indicators (circles)
void drawLegalMoves(sf::RenderWindow &window,
                    const std::vector<Position> &moves) {
  for (const Position &move : moves) {
    sf::CircleShape circle(12.0f);
    sf::Vector2f tilePos = boardToScreen(move.row, move.col);
    circle.setPosition(sf::Vector2f(tilePos.x + TILE_SIZE / 2 - 12.0f,
                                    tilePos.y + TILE_SIZE / 2 - 12.0f));
    circle.setFillColor(LEGAL_MOVE_COLOR);

    window.draw(circle);
  }
}

// Draw pieces (using images if available, otherwise text)
void drawPieces(sf::RenderWindow &window, sf::Font &font) {
  for (int row = 0; row < BOARD_SIZE; row++) {
    for (int col = 0; col < BOARD_SIZE; col++) {
      Piece &piece = board[row][col];
      if (piece.isEmpty())
        continue;

      sf::Vector2f tilePos = boardToScreen(row, col);

      if (usingImages) {
        // Draw piece using image
        std::string fileName = piece.getImageFileName();
        if (pieceTextures.find(fileName) != pieceTextures.end()) {
          sf::Sprite sprite(pieceTextures[fileName]);

          // Scale sprite to fit tile (with some padding)
          sf::Vector2u textureSize = pieceTextures[fileName].getSize();
          float scale =
              (TILE_SIZE * 0.85f) / std::max(textureSize.x, textureSize.y);
          sprite.setScale(sf::Vector2f(scale, scale));

          // Center sprite in tile
          sf::FloatRect spriteBounds = sprite.getLocalBounds();
          sprite.setPosition(sf::Vector2f(
              tilePos.x + (TILE_SIZE - spriteBounds.size.x * scale) / 2,
              tilePos.y + (TILE_SIZE - spriteBounds.size.y * scale) / 2));

          window.draw(sprite);
          continue;
        }
      }

      // Fallback: Draw piece using text
      sf::Text text(font);
      text.setString(piece.getSymbol());
      text.setCharacterSize(48);

      // Color based on piece color
      if (piece.color == PieceColor::WHITE) {
        text.setFillColor(sf::Color::White);
        text.setOutlineColor(sf::Color::Black);
        text.setOutlineThickness(2.0f);
      } else {
        text.setFillColor(sf::Color::Black);
        text.setOutlineColor(sf::Color::White);
        text.setOutlineThickness(1.0f);
      }

      // Center the text in the tile
      sf::FloatRect bounds = text.getLocalBounds();
      text.setPosition(sf::Vector2f(
          tilePos.x + TILE_SIZE / 2 - bounds.size.x / 2 - bounds.position.x,
          tilePos.y + TILE_SIZE / 2 - bounds.size.y / 2 - bounds.position.y));

      window.draw(text);
    }
  }
}

// Draw sidebar UI panel
void drawSidebar(sf::RenderWindow &window, sf::Font &font,
                 const GameState &game, const sf::RectangleShape &restartButton,
                 const sf::RectangleShape &exitButton) {
  float sidebarX = BOARD_OFFSET_X * 2 + TILE_SIZE * BOARD_SIZE;

  // Background
  sf::RectangleShape sidebar(sf::Vector2f(SIDEBAR_WIDTH, WINDOW_HEIGHT));
  sidebar.setPosition(sf::Vector2f(sidebarX, 0));
  sidebar.setFillColor(SIDEBAR_BG);
  window.draw(sidebar);

  // Title
  sf::Text title(font);
  title.setString("Chess Game");
  title.setCharacterSize(32);
  title.setFillColor(TEXT_COLOR);
  title.setStyle(sf::Text::Bold);
  sf::FloatRect titleBounds = title.getLocalBounds();
  title.setPosition(
      sf::Vector2f(sidebarX + SIDEBAR_WIDTH / 2 - titleBounds.size.x / 2, 40));
  window.draw(title);

  // Divider
  sf::RectangleShape divider1(sf::Vector2f(SIDEBAR_WIDTH - 40, 2));
  divider1.setPosition(sf::Vector2f(sidebarX + 20, 100));
  divider1.setFillColor(sf::Color(200, 200, 200));
  window.draw(divider1);

  // Status text (turn indicator or game over message)
  sf::Text statusText(font);
  std::string statusStr;
  sf::Color statusColor = TEXT_COLOR;

  if (game.status == GameStatus::CHECKMATE) {
    statusStr =
        (game.winner == PieceColor::WHITE) ? "White Wins!" : "Black Wins!";
    statusColor = sf::Color(220, 20, 60); // Crimson red
  } else if (game.status == GameStatus::STALEMATE) {
    statusStr = "Stalemate!";
    statusColor = sf::Color(255, 140, 0); // Dark orange
  } else if (game.status == GameStatus::CHECK) {
    statusStr = (game.currentTurn == PieceColor::WHITE) ? "White in Check!"
                                                        : "Black in Check!";
    statusColor = sf::Color(255, 69, 0); // Red-orange
  } else {
    statusStr = (game.currentTurn == PieceColor::WHITE) ? "White to move"
                                                        : "Black to move";
  }

  statusText.setString(statusStr);
  statusText.setCharacterSize(22);
  statusText.setFillColor(statusColor);
  statusText.setStyle(sf::Text::Bold);
  sf::FloatRect statusBounds = statusText.getLocalBounds();
  statusText.setPosition(sf::Vector2f(
      sidebarX + SIDEBAR_WIDTH / 2 - statusBounds.size.x / 2, 140));
  window.draw(statusText);

  // Game over message if applicable
  if (game.status == GameStatus::CHECKMATE ||
      game.status == GameStatus::STALEMATE) {
    sf::Text gameOverText(font);
    gameOverText.setString("Game Over");
    gameOverText.setCharacterSize(18);
    gameOverText.setFillColor(TEXT_COLOR);
    sf::FloatRect gameOverBounds = gameOverText.getLocalBounds();
    gameOverText.setPosition(sf::Vector2f(
        sidebarX + SIDEBAR_WIDTH / 2 - gameOverBounds.size.x / 2, 180));
    window.draw(gameOverText);
  }

  // Divider
  sf::RectangleShape divider2(sf::Vector2f(SIDEBAR_WIDTH - 40, 2));
  divider2.setPosition(sf::Vector2f(sidebarX + 20, 220));
  divider2.setFillColor(sf::Color(200, 200, 200));
  window.draw(divider2);

  // Restart button
  window.draw(restartButton);

  sf::Text restartText(font);
  restartText.setString("Restart Game");
  restartText.setCharacterSize(20);
  restartText.setFillColor(sf::Color::White);
  sf::FloatRect restartTextBounds = restartText.getLocalBounds();
  sf::FloatRect restartBounds = restartButton.getGlobalBounds();
  restartText.setPosition(
      sf::Vector2f(restartBounds.position.x + restartBounds.size.x / 2 -
                       restartTextBounds.size.x / 2,
                   restartBounds.position.y + restartBounds.size.y / 2 -
                       restartTextBounds.size.y / 2 - 3));
  window.draw(restartText);

  // Exit button
  window.draw(exitButton);

  sf::Text exitText(font);
  exitText.setString("Exit Game");
  exitText.setCharacterSize(20);
  exitText.setFillColor(sf::Color::White);
  sf::FloatRect exitTextBounds = exitText.getLocalBounds();
  sf::FloatRect exitBounds = exitButton.getGlobalBounds();
  exitText.setPosition(sf::Vector2f(
      exitBounds.position.x + exitBounds.size.x / 2 - exitTextBounds.size.x / 2,
      exitBounds.position.y + exitBounds.size.y / 2 -
          exitTextBounds.size.y / 2 - 3));
  window.draw(exitText);
}

// Promotion piece options
const PieceType PROMOTION_CHOICES[] = {PieceType::QUEEN, PieceType::ROOK,
                                       PieceType::BISHOP, PieceType::KNIGHT};
const char PROMOTION_LABELS[] = {'Q', 'R', 'B', 'N'};
const float PROMO_BTN_SIZE = 70.0f;
const float PROMO_SPACING = 10.0f;

// Draw promotion picker overlay
void drawPromotionPicker(sf::RenderWindow &window, sf::Font &font,
                         const GameState &game) {
  if (!game.waitingForPromotion)
    return;

  // Semi-transparent backdrop over the whole window
  sf::RectangleShape backdrop(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
  backdrop.setFillColor(sf::Color(0, 0, 0, 120));
  window.draw(backdrop);

  // Panel background centered on the board
  float totalWidth = 4 * PROMO_BTN_SIZE + 3 * PROMO_SPACING + 40;
  float panelHeight = PROMO_BTN_SIZE + 60;
  float boardCenterX = BOARD_OFFSET_X + (TILE_SIZE * BOARD_SIZE) / 2;
  float boardCenterY = BOARD_OFFSET_Y + (TILE_SIZE * BOARD_SIZE) / 2;

  sf::RectangleShape panel(sf::Vector2f(totalWidth, panelHeight));
  panel.setPosition(sf::Vector2f(boardCenterX - totalWidth / 2,
                                 boardCenterY - panelHeight / 2));
  panel.setFillColor(sf::Color(45, 45, 55, 240));
  panel.setOutlineColor(sf::Color(100, 100, 120));
  panel.setOutlineThickness(2.0f);
  window.draw(panel);

  // Title text
  sf::Text title(font);
  title.setString("Promote pawn to:");
  title.setCharacterSize(18);
  title.setFillColor(sf::Color::White);
  sf::FloatRect titleBounds = title.getLocalBounds();
  title.setPosition(sf::Vector2f(boardCenterX - titleBounds.size.x / 2,
                                 boardCenterY - panelHeight / 2 + 8));
  window.draw(title);

  // Determine promotion color
  PieceColor promoColor =
      board[game.promotionPos.row][game.promotionPos.col].color;

  // Draw 4 piece option buttons
  float startX = boardCenterX - (4 * PROMO_BTN_SIZE + 3 * PROMO_SPACING) / 2;
  float btnY = boardCenterY - panelHeight / 2 + 35;

  for (int i = 0; i < 4; i++) {
    float btnX = startX + i * (PROMO_BTN_SIZE + PROMO_SPACING);

    // Button background
    sf::RectangleShape btn(sf::Vector2f(PROMO_BTN_SIZE, PROMO_BTN_SIZE));
    btn.setPosition(sf::Vector2f(btnX, btnY));
    btn.setFillColor(sf::Color(70, 70, 85));
    btn.setOutlineColor(sf::Color(150, 150, 170));
    btn.setOutlineThickness(1.5f);
    window.draw(btn);

    // Try drawing piece image
    if (usingImages) {
      Piece tempPiece(PROMOTION_CHOICES[i], promoColor);
      std::string fileName = tempPiece.getImageFileName();
      if (pieceTextures.find(fileName) != pieceTextures.end()) {
        sf::Sprite sprite(pieceTextures[fileName]);
        sf::Vector2u texSize = pieceTextures[fileName].getSize();
        float scale = (PROMO_BTN_SIZE * 0.8f) / std::max(texSize.x, texSize.y);
        sprite.setScale(sf::Vector2f(scale, scale));
        sf::FloatRect sb = sprite.getLocalBounds();
        sprite.setPosition(
            sf::Vector2f(btnX + (PROMO_BTN_SIZE - sb.size.x * scale) / 2,
                         btnY + (PROMO_BTN_SIZE - sb.size.y * scale) / 2));
        window.draw(sprite);
        continue;
      }
    }

    // Fallback: text label
    sf::Text label(font);
    label.setString(PROMOTION_LABELS[i]);
    label.setCharacterSize(36);
    label.setFillColor(sf::Color::White);
    sf::FloatRect lb = label.getLocalBounds();
    label.setPosition(sf::Vector2f(
        btnX + PROMO_BTN_SIZE / 2 - lb.size.x / 2 - lb.position.x,
        btnY + PROMO_BTN_SIZE / 2 - lb.size.y / 2 - lb.position.y));
    window.draw(label);
  }
}

// Check if a promotion picker button was clicked, return the chosen PieceType
// Returns PieceType::NONE if nothing was clicked
PieceType getPromotionClick(float mouseX, float mouseY) {
  float boardCenterX = BOARD_OFFSET_X + (TILE_SIZE * BOARD_SIZE) / 2;
  float boardCenterY = BOARD_OFFSET_Y + (TILE_SIZE * BOARD_SIZE) / 2;
  float totalWidth = 4 * PROMO_BTN_SIZE + 3 * PROMO_SPACING + 40;
  float panelHeight = PROMO_BTN_SIZE + 60;
  float startX = boardCenterX - (4 * PROMO_BTN_SIZE + 3 * PROMO_SPACING) / 2;
  float btnY = boardCenterY - panelHeight / 2 + 35;

  for (int i = 0; i < 4; i++) {
    float btnX = startX + i * (PROMO_BTN_SIZE + PROMO_SPACING);
    if (mouseX >= btnX && mouseX <= btnX + PROMO_BTN_SIZE && mouseY >= btnY &&
        mouseY <= btnY + PROMO_BTN_SIZE) {
      return PROMOTION_CHOICES[i];
    }
  }
  return PieceType::NONE;
}

// ---------------------------------------------
// Section: Main Loop (events, updates, drawing)
// ---------------------------------------------

int main() {
  // Create window
  sf::RenderWindow window(
      sf::VideoMode(sf::Vector2u(static_cast<unsigned int>(WINDOW_WIDTH),
                                 static_cast<unsigned int>(WINDOW_HEIGHT))),
      "Chess Game - Mobile Style", sf::Style::Titlebar | sf::Style::Close);
  window.setFramerateLimit(60);

  // Load font - try multiple paths for cross-platform support
  sf::Font font;
  bool fontLoaded = false;
  std::vector<std::string> fontPaths = {
      // Linux fonts
      "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
      "/usr/share/fonts/TTF/DejaVuSans.ttf",
      "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
      "/usr/share/fonts/liberation-sans/LiberationSans-Regular.ttf",
      "/usr/share/fonts/truetype/freefont/FreeSans.ttf",
      "/usr/share/fonts/noto/NotoSans-Regular.ttf",
      "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf",
      "/usr/share/fonts/google-noto/NotoSans-Regular.ttf",
      "/usr/local/share/fonts/truetype/DejaVuSans.ttf",
      // macOS fonts
      "/System/Library/Fonts/Helvetica.ttc",
      "/System/Library/Fonts/SFNSText.ttf",
      // Windows fonts
      "C:/Windows/Fonts/arial.ttf", "C:/Windows/Fonts/calibri.ttf",
      "C:/Windows/Fonts/segoeui.ttf"};
  for (const std::string &path : fontPaths) {
    if (font.openFromFile(path)) {
      fontLoaded = true;
      std::cout << "Loaded font: " << path << "\n";
      break;
    }
  }
  if (!fontLoaded) {
    std::cout << "Error: Could not load any system font\n";
    return -1;
  }

  // Try to load piece images (fallback to text if not available)
  usingImages = loadPieceTextures();

  // Initialize game
  GameState game;
  initializeBoard();

  // Create restart button
  float sidebarX = BOARD_OFFSET_X * 2 + TILE_SIZE * BOARD_SIZE;
  sf::RectangleShape restartButton(sf::Vector2f(180, 50));
  restartButton.setPosition(sf::Vector2f(sidebarX + 35, 260));
  restartButton.setFillColor(sf::Color(70, 130, 180));

  // Create exit button
  sf::RectangleShape exitButton(sf::Vector2f(180, 50));
  exitButton.setPosition(sf::Vector2f(sidebarX + 35, 330));
  exitButton.setFillColor(sf::Color(220, 20, 60));

  // Main game loop
  while (window.isOpen()) {
    while (auto event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }

      if (const auto *mousePress =
              event->getIf<sf::Event::MouseButtonPressed>()) {
        if (mousePress->button == sf::Mouse::Button::Left) {
          float mouseX = static_cast<float>(mousePress->position.x);
          float mouseY = static_cast<float>(mousePress->position.y);

          // Handle promotion picker clicks first
          if (game.waitingForPromotion) {
            PieceType choice = getPromotionClick(mouseX, mouseY);
            if (choice != PieceType::NONE) {
              game.completePromotion(choice);
            }
            continue; // Block all other clicks during promotion
          }

          // Check if restart button clicked
          if (restartButton.getGlobalBounds().contains(
                  sf::Vector2f(mouseX, mouseY))) {
            game.reset();
            continue;
          }

          // Check if exit button clicked
          if (exitButton.getGlobalBounds().contains(
                  sf::Vector2f(mouseX, mouseY))) {
            window.close();
            continue;
          }

          // Convert to board coordinates
          Position clickedPos = screenToBoard(mouseX, mouseY);

          if (clickedPos.isValid()) {
            // If a piece is already selected
            if (game.selectedPiece.isValid()) {
              // Try to move to clicked position
              if (game.isLegalMove(clickedPos)) {
                game.movePiece(clickedPos);
              } else {
                // Select new piece or deselect
                game.selectPiece(clickedPos);
              }
            } else {
              // Select a piece
              game.selectPiece(clickedPos);
            }
          }
        }
      }
    }

    // Render
    window.clear(sf::Color::White);

    drawBoard(window);
    drawSelection(window, game.selectedPiece);
    drawLegalMoves(window, game.legalMoves);
    drawPieces(window, font);
    drawSidebar(window, font, game, restartButton, exitButton);
    drawPromotionPicker(window, font, game);

    window.display();
  }

  return 0;
}
