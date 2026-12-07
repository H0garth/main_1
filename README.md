# Marc's Magic Adventure

## Build and run

Keep `moves.txt` with the source or executable. Builds use no
machine-specific paths.

From PowerShell in the project folder:

```powershell
g++ -std=c++17 main.cpp Moves.cpp Enemy.cpp combat.cpp save.cpp -o game.exe
.\game.exe
```

On Linux or macOS, use `g++` and remove the `.exe` suffix:

```sh
g++ -std=c++17 main.cpp Moves.cpp Enemy.cpp combat.cpp save.cpp -o game
./game
```

The game stores progress in `character.txt` and `quest.txt` in the
folder from which it is launched.