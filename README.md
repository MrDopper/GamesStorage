# GamesStorage

Games I wrote while learning SDL3.
Each folder is one game. They are numbered in the order I made them, so
the early ones are short single-file programs and the later ones are
more complicated.

## The games

| Folder     | Game                      | What is it about                                                |
|------------|---------------------------|-----------------------------------------------------------------|
| firstGame  | Moving square             | Move a square around the window with the keyboard               |  
| secondGame | Bouncing ball             | Watch a ball bounce off the edges of the window                 |
| thirdGame  | Square Invader            | Shoot the invader before it marches down to your row            |
| fourthGame | Cascade                   | A diagonal line of squares whose colours shift over time        |
| fifthGame  | Shooting game             | Fly a ship, shoot enemies for points, and keep your three lives |                           
| sixthGame  | Whack-a-Mole (Rhythm game)| A rhythm game where you whack moles on the beat of the music    |

### Controls

- firstGame: W A S D or the arrow keys to move.
- secondGame: nothing to press. Watch the ball bounce.
- thirdGame: A and D or the arrow keys to move, Space to shoot.
- fourthGame: nothing to press. Watch the colours move.
- fifthGame: W A S D to move, Space to shoot, R to restart after a game over.
- sixthGame: see [sixthGame/docs/README.md](sixthGame/docs/README.md).

Esc quits every game.

## What you need

- A C++20 compiler (clang++ or g++)
- SDL3
- pkg-config
- For sixthGame only: CMake and Conan 2

On macOS with Homebrew:

```bash
brew install sdl3 pkg-config cmake conan
```

## Build and run

Games one to four are a single main.cpp. Go into the folder, build, and run:

```bash
cd firstGame
clang++ -std=c++20 main.cpp -o game $(pkg-config --cflags --libs sdl3)
./game
```

Use the same two commands in secondGame, thirdGame and fourthGame.

fifthGame has its headers in `includes` and its code in `src`:

```bash
cd fifthGame
clang++ -std=c++20 -I includes main.cpp src/*.cpp -o game $(pkg-config --cflags --libs sdl3)
./game
```

sixthGame uses Conan to fetch SDL3, SDL3_image and SDL3_mixer, then CMake to build:

```bash
cd sixthGame
./run.sh       # install the libraries and build
./execute.sh   # start the game
./cleanUp.sh   # remove the build folder (add --conan to also clear the Conan cache)
```

## License

MIT. See [LICENSE](LICENSE).
