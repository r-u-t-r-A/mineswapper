# MINESWAPER

Object oriented programming lab final project by Artur Kuc - simple minesweeper like game

# Warning

This game has never been run on Windows nor compiled for it, all development has been done on linux(fedora linux in this case)

# Linux Dependieces

To run SMFL apps in fedora linux required dependieces(libs) are: 
libXrandr-devel libXcursor-devel libXi-devel systemd-devel freetype-devel flac-devel libvorbis-devel mesa-libGL-devel mesa-libEGL-devel harfbuzz-devel mbedtls-devel libssh2-devel

Game is compiled with cmake.

After cloning the repo run these commands in order as provided in the root folder of the repo:

cmake -B build

cmake --build 

To run the game from root of repository run this command:

./build/bin/main

Game is configured using arguments:

     --help - display description of all arguments
     --no-gui - runs the game in cli mode
     --width WIDTH - define a custom width of the grid(range: 5 - 100)
     --height HEIGHT - define a custm height of the grid(range: 5 - 100)
     --easy - sets easy game level
     --medium - sets medium game level
     --hard - sets hard game level
     --level-debug - sets game level to debug
     --debug - enables debug displays

Example:

    ./build/bin/main --width 21 --height 37 --hard - starts the game with 21 by 37 grid at hard level
    ./build/bin/main --no-gui --debug - start the game with no gui - just cli controls and enables debug display

If game is run without any arguments game defaults to 10 by 10 grid at easy level


