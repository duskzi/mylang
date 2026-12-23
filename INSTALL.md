## Prerequisites

1. You must have ```gcc``` (GNU C Compiler) installed on your machine. You can install ```gcc``` on windows by:

Open the **cmd**.
Type: 
```cmd
winget install BrechtSanders.WinLibs.POSIX.UCRT
```
This will install **WinLibs** that comes with a ready-to-use ```gcc``` compiler and other tools.

2. You will also need ```cmake```:

Open the **cmd**.
Type: 
```cmd
winget install BrechtSanders.WinLibs.POSIX.UCRT
```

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

