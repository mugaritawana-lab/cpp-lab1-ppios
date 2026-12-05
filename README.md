\# C++ Programming Labs



This repository contains C++ laboratory assignments.



\## Lab 1



Lab 1 contains two C++ console applications:



\### 1. Fifteen Puzzle

A console-based sliding puzzle game.



Features:

\- Display the puzzle board

\- Move tiles using W, A, S, D

\- Restart with a random game

\- Check whether the puzzle is solved



\### 2. Post Machine

A simulation of a Post Machine.



Features:

\- Load a program from a file

\- Execute one instruction

\- Execute the entire program

\- Display the machine state



\## Technologies



\- C++

\- CMake

\- GoogleTest

\- Doxygen

\- GitHub Actions



\## Build



```bash

cmake -S lab1 -B build

cmake --build build

```



\## Run tests



```bash

ctest --test-dir build --output-on-failure

```



\## Run Fifteen Puzzle



```powershell

.\\build\\fifteen\_game.exe

```



\## Run Post Machine



```powershell

.\\build\\post\_machine\_cli.exe .\\lab1\\post\_machine\\examples\\program.txt

```



\## Documentation



Doxygen-generated documentation is located in `lab1/docs/html/`.



Open `lab1/docs/html/index.html` in a browser.



\## Project structure



```text

cpp-lab1-ppios/

├── .github/

│   └── workflows/

│       └── cmake.yml

├── lab1/

│   ├── fifteen\_puzzle/

│   ├── post\_machine/

│   ├── docs/

│   ├── CMakeLists.txt

│   └── Doxyfile

├── .gitignore

└── README.md



