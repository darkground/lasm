<div align="center">

# LASM

*A Learning Assembly interpreter that is designed to lower the entry bar to Assembly language*  
*Disclaimer: This project is a modification of my more complete language interpeter.*  
</div>

LASM is a language that tries to match the feel of assembly.  
Previously made in Python, now remade in C++ so it could run even faster.  
**Warning:** while some aspects do match with ASM, some are simplified and some were implemented by me.

## Manual

Reference manual is in the works

## Differences from BASS

- Cell type is always 4 bytes
- Debugger is always included
- Profiler is not available
- Silent mode option (`-s`) is not available
- Read-only secure mode (`-r`) is not available
- Stack depth modification option (`--depth`) is not available
- Random number generator and it's instructions are not available
- `MAJOR`, `MINOR`, `PATCH`, `MEMSZ`, `CELSZ`, `PROGC` expressions are not available
- `Readfile`, `Writefile`, `Movefile`, `Delfile`, `Isfile`, `Isdir` interrupts are not available
- `Sleep` interrupt has a code of `11u` instead of `17u`