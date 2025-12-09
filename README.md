# Chess Game - SFML C++

A complete, single-file chess game implementation using SFML with modern mobile-style UI.

## Features

- ♟️ Full chess gameplay with all piece types (King, Queen, Rook, Bishop, Knight, Pawn)
- ✅ Complete chess rules including check, checkmate, and stalemate detection
- 🎨 Modern, clean UI with pastel colors and smooth visuals
- 🖼️ Support for custom piece images (PNG) with automatic fallback to text mode
- 🎯 Click-to-select piece movement with legal move highlights
- 🔄 Restart game and exit options
- 📊 Dynamic status display (turn indicator, check warnings, game over messages)

## Requirements

### System Requirements
- C++ compiler with C++17 support (g++, clang++)
- SFML 3.x library

### Required Libraries

#### On Arch Linux:
```bash
sudo pacman -S sfml
```

#### On Ubuntu/Debian:
```bash
sudo apt-get update
sudo apt-get install libsfml-dev
```

#### On Fedora:
```bash
sudo dnf install SFML-devel
```

#### On macOS (using Homebrew):
```bash
brew install sfml
```

#### On Windows:

**Option 1: Using vcpkg (Recommended)**
```cmd
# Install vcpkg if you haven't already
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
bootstrap-vcpkg.bat

# Install SFML
vcpkg install sfml
vcpkg integrate install
```

**Option 2: Manual Installation**
1. Download SFML from https://www.sfml-dev.org/download.php
2. Choose the version matching your compiler (Visual Studio or MinGW)
3. Extract to a location (e.g., `C:\SFML`)
4. Configure your IDE/compiler to include SFML paths

**Option 3: Using MSYS2 (MinGW)**
```bash
pacman -S mingw-w64-x86_64-sfml
```

### SFML Components Used
- **sfml-graphics**: For rendering the board, pieces, and UI
- **sfml-window**: For window management and event handling
- **sfml-system**: For core functionality

## Compilation

### Linux/macOS:
Compile the game using g++:

```bash
g++ main.cpp -o chess -lsfml-graphics -lsfml-window -lsfml-system
```

### Windows:

**Using MinGW (MSYS2):**
```bash
g++ main.cpp -o chess.exe -lsfml-graphics -lsfml-window -lsfml-system
```

**Using Visual Studio with vcpkg:**
```cmd
cl main.cpp /EHsc /I"[vcpkg-root]\installed\x64-windows\include" /link /LIBPATH:"[vcpkg-root]\installed\x64-windows\lib" sfml-graphics.lib sfml-window.lib sfml-system.lib
```

Or simply open the project in Visual Studio and build (if vcpkg is integrated).

## Running the Game

**Linux/macOS:**
```bash
./chess
```

**Windows:**
```cmd
chess.exe
```

Or simply double-click the `chess.exe` file.

## Optional: Adding Custom Piece Images

The game supports custom PNG images for chess pieces. If images are not found, it automatically falls back to text mode (letters K, Q, R, B, N, P).

### Image Setup

1. Create the assets directory (already included):
   ```
   assets/pieces/
   ```

2. Add PNG images with these exact names:
   - `white_king.png`
   - `white_queen.png`
   - `white_rook.png`
   - `white_bishop.png`
   - `white_knight.png`
   - `white_pawn.png`
   - `black_king.png`
   - `black_queen.png`
   - `black_rook.png`
   - `black_bishop.png`
   - `black_knight.png`
   - `black_pawn.png`

### Where to Get Free Chess Piece Images

- **Wikimedia Commons** (Public Domain): https://commons.wikimedia.org/wiki/Category:PNG_chess_pieces
- **lichess.org** (Open Source): https://github.com/lichess-org/lila/tree/master/public/piece
- **OpenGameArt**: https://opengameart.org/

### Image Requirements
- Format: PNG with transparency
- Recommended size: 128x128 to 512x512 pixels
- Clear, distinguishable designs

## How to Play

1. **Starting the Game**: White moves first
2. **Selecting a Piece**: Click on any piece of your color
3. **Legal Moves**: Green circles show where you can move
4. **Making a Move**: Click on a highlighted square to move
5. **Capturing**: Click on an opponent's piece (if it's a legal move)
6. **Check**: The game warns you when your king is in check
7. **Checkmate/Stalemate**: The game automatically detects when the game ends
8. **Restart**: Click the "Restart Game" button to start over
9. **Exit**: Click the "Exit Game" button to close the application

## Game Rules Implemented

- ✅ Legal move generation for all pieces
- ✅ Turn-based gameplay (White → Black alternating)
- ✅ Check detection
- ✅ Checkmate detection (king in check with no legal moves)
- ✅ Stalemate detection (no legal moves but not in check)
- ✅ Piece movement validation (can't move into check)
- ✅ Proper pawn moves (forward, double move from start, diagonal capture)
- ✅ All piece movement patterns

## Technical Details

- **Language**: C++17
- **Graphics Library**: SFML 3.x
- **Architecture**: Single-file implementation
- **Window Size**: 890x740 pixels
- **Board Size**: 8×8 tiles (640x640 pixels)
- **Tile Size**: 80x80 pixels

## Project Structure

```
yashu/
├── main.cpp              # Complete single-file game implementation
├── chess                 # Compiled executable
├── assets/
│   └── pieces           # Directory for optional chess piece images
└── README.md            # This file
```

## Troubleshooting

### "cannot open source file SFML/Graphics.hpp"
- Make sure SFML is installed on your system
- **Linux**: `sudo pacman -S sfml` (Arch) or `sudo apt-get install libsfml-dev` (Ubuntu)
- **Windows**: Install via vcpkg, download from SFML website, or use MSYS2
- VS Code users: The `.vscode/c_cpp_properties.json` file should configure IntelliSense automatically

### "Failed to load font"
- The game tries multiple font paths automatically
- **Linux/macOS**: Should work out of the box
- **Windows**: Make sure you have fonts in `C:\Windows\Fonts\` or update font paths in the code

### Images not loading
- Verify PNG files are in `assets/pieces/` directory
- Check file names match exactly (case-sensitive)
- The game will show a warning message and use text mode as fallback

## License

This is a demonstration project. Feel free to use, modify, and distribute.

## Credits

- Built with SFML (Simple and Fast Multimedia Library)
- Chess rules implementation based on standard international chess rules
