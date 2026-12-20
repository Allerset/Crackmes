# C CrackMes Collection

A collection of CrackMe challenges written in C for reverse engineering practice, static/dynamic analysis, keygenning, and binary patching.

## Challenges

| # | Challenge | Difficulty | Goal | Concepts |
| :--- | :--- | :--- | :--- | :--- |
| 01 | **Password** | Easy | Find the hardcoded password (`fsociety`) | String Comparison (`strcmp`), Stack Strings |
| 02 | **KeygenMe** | Medium | Reverse the algorithm and write your own keygen | System ID, Bitwise XOR, WinAPI |
| 03 | **TrialDay** | Medium | Bypass the expired 30-day trial limitation | Windows Registry, Time Check, HWID XOR |

## How to Play
1. Go to the [Releases](../../releases) section and download the compiled `.exe` binaries (`Password.exe`, `KeygenMe.exe`, `TrialDay.exe`).
2. Analyze the binaries using your favorite reverse engineering tools (Ghidra, IDA Pro, x64dbg, Binary Ninja, etc.).
3. Avoid looking at the `.c` source code in the folders until you solve the challenge!

## Compilation
All binaries were compiled on Windows using GCC:
```bash
gcc challenge.c -o challenge.exe
```

