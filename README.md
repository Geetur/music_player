# Music Player

A console music player built with doubly linked lists in C++.

## Files
- `music_player.h` - Song struct and the Liked, Queue, and Player classes
- `liked.cpp`      - Liked songs list
- `queue.cpp`      - Play queue (with Fisher-Yates shuffle)
- `player.cpp`     - Player logic (play, next, repeat, status)
- `main.cpp`       - Menu / user interface
- `Makefile`       - Build script

## Build and run
    make
    ./music_player

Clean up build files with `make clean`.
Without make:

    g++ -std=c++11 -o music_player main.cpp liked.cpp queue.cpp player.cpp

## Menu
1. Like song    2. Unlike song
3. Queue song   4. Unqueue song
5. Play         6. Next
7. Toggle repeat   8. Shuffle queue
9. Show status  0. Quit

Repeat: when on, Next replays the current song.
Song length is entered in minutes (e.g. 3.5).

Vivian owned liked.cpp and queue.cpp: both linked lists (add, remove, find, dequeue, display) and the Fisher-Yates shuffle.

Jeter owned player.cpp: the Player logic, including play, next, repeat, status, and managing the current song.

Forgot his name owned main.cpp, the Makefile, and the README: the menu, input validation, build setup, and final testing.
