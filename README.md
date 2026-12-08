# Marc's Magic Adventure

## Build and run

Keep `moves.txt` with the source or executable. Builds use no
machine-specific paths.

From PowerShell in the project folder:

Use this to build,:
```
g++.exe -std=c++17 .\main.cpp .\combat.cpp .\Enemy.cpp .\Moves.cpp .\save.cpp .\shop.cpp .\cave.cpp -o .\game.exe
```powershell
```

```
then use: 
```
.\game.exe
```

The game stores progress in `character.txt` and `quest.txt` in the
folder from which it is launched.

