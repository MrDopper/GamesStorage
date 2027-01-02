# Whack-a-rhythm

A normal whack-a-mole game, but you need to follow the rhythm to win the . Are you ready to whack? Or be whacked?

<!-- Add a screenshot or GIF here -->

## How to Play
1. Hit the normal moles to receive 10 points
2. Miss a mole will reduce 10 points
3. The point is your health in later game.
4. When the round ends, entering Boss's zone.
5. Circles appear on each based on the beat.
6. There are 3 stages depends on the stage of the music.
7. Stage 1 the Boss deals 45, stage 2: 60, stage 3: 75.
8. Bad hi grands 0 point, good: 20 point, excellent: 30 points. 
9. You win when you kill the boss before the music ends. 

## Controls
| Input | Action |
|---|---|
| Left click | Swing the mallet |
| R | Restart after the game ends |
| Esc | Quit |


### 1. Install the tools

C++20 and above compiler, CMake, Python 3 and Conan 2.

On macOS:

```
xcode-select --install
brew install cmake python
pip3 install conan
```

On Ubuntu:

```
sudo apt install build-essential cmake python3-pip
pip3 install conan
```

If this is the first time you use Conan on this computer, run this once:

```
conan profile detect
```


## Build and run (Linux & Mac)
```
./run.sh
```

This downloads SDL3, SDL3_image and SDL3_mixer through Conan, then builds the game into the `build` folder. The first build takes a few minutes. Later builds are faster.

### 4. Play

```
./execute.sh
```
### 5. Clean up (optional)

To delete the build folder and clean all the cache:

```
./cleanUp.sh
```

To also delete the libraries that Conan downloaded:

```
./cleanUp.sh --conan
```

## Credits
See [docs/CREDITS.md](docs/CREDITS.md).

## Research
About rythmn in game: 
see[docs/Research_Paper](docs/Research_Paper).
