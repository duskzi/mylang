## Prerequisites

1. You must have ```gcc``` (GNU C Compiler) installed on your machine. You can install ```gcc``` on windows by:

Open the **cmd**.
Type: 
```cmd
winget install BrechtSanders.WinLibs.POSIX.UCRT
```
This will install **WinLibs** that comes with a ready-to-use ```gcc``` compiler and other tools.

## Building

To build Cacto Compiler (cactoc, ctc or just cacto) follow the steps bellow:

**Windows**: Open **cmd** and type:
```cmd
mkdir build
gcc src/main.c src/compiler/*.c src/utils/*.c src/libs/*.h -o build/cacto
```

**Unix like OS that supports shell**: Open terminal and type:
```bash
./build.sh
```
Note: Please check if you gave ```build.sh``` execute permission. (```chmod +x build.sh```)

The executable (cacto) shall be in ```build/```.

## Running

Execute the program by calling:

```bash
<cacto> <source.cacto>
```

Where ```cacto``` is the compiled program path and ```source.cacto``` is the file to be compiled and runned.

To see the avaliable commands type:

```bash
cacto --help
```

