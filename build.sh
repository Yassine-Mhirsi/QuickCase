#!/bin/bash
export PATH="/c/msys64/ucrt64/bin:/c/msys64/usr/bin:$PATH"
g++ main.cpp -o QuickCase.exe -municode -mwindows -luser32 -lkernel32 -ladvapi32
echo "Build complete: QuickCase.exe"
