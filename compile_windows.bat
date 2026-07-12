@echo off
setlocal enabledelayedexpansion

REM ==============================================================
REM  compile_windows.bat
REM  Library Management System -- Windows Build Script
REM  IN 1111 | Faculty of IT | University of Moratuwa
REM ==============================================================

REM --- Step 1: Move to the folder where THIS .bat file lives ---
cd /d "%~dp0"

echo.
echo  +============================================================+
echo  ^|   Library Management System -- Windows Compiler           ^|
echo  ^|   IN 1111 ^| Faculty of IT ^| University of Moratuwa       ^|
echo  +============================================================+
echo.
echo  Working directory: %CD%
echo.

REM --- Step 2: Check all .c source files exist -----------------
echo  Checking source files...
set MISSING=0

for %%F in (main.c member1_singly_linked_list.c member2_doubly_linked_list.c member3_queue.c member4_stack.c member5_linear_search.c member6_bubble_sort.c member7_selection_sort.c library.h) do (
    if not exist "%%F" (
        echo  [MISSING] %%F
        set MISSING=1
    ) else (
        echo  [OK]      %%F
    )
)

if %MISSING%==1 (
    echo.
    echo  [ERROR] One or more source files are missing.
    echo  Make sure ALL files are in the SAME folder as this .bat file.
    echo.
    pause
    exit /b 1
)
echo  All source files found.
echo.

REM --- Step 3: Find gcc ----------------------------------------
set GCC_PATH=

where gcc >nul 2>&1
if %errorlevel%==0 (
    set GCC_PATH=gcc
    echo  [OK] gcc found on system PATH.
    goto gcc_found
)

if exist "C:\mingw64\bin\gcc.exe"       ( set GCC_PATH=C:\mingw64\bin\gcc.exe       & goto gcc_found )
if exist "C:\mingw32\bin\gcc.exe"       ( set GCC_PATH=C:\mingw32\bin\gcc.exe       & goto gcc_found )
if exist "C:\MinGW\bin\gcc.exe"         ( set GCC_PATH=C:\MinGW\bin\gcc.exe         & goto gcc_found )
if exist "C:\msys64\mingw64\bin\gcc.exe"( set GCC_PATH=C:\msys64\mingw64\bin\gcc.exe& goto gcc_found )
if exist "C:\msys64\usr\bin\gcc.exe"    ( set GCC_PATH=C:\msys64\usr\bin\gcc.exe    & goto gcc_found )
if exist "C:\tools\mingw64\bin\gcc.exe" ( set GCC_PATH=C:\tools\mingw64\bin\gcc.exe & goto gcc_found )

echo  [ERROR] gcc.exe was NOT found on this computer.
echo.
echo  INSTALL STEPS:
echo  1. Go to: https://winlibs.com/
echo  2. Download the latest Win64 release zip
echo  3. Extract it to C:\mingw64
echo  4. Add C:\mingw64\bin to your PATH:
echo       Windows key ^> search "Environment Variables"
echo       System variables ^> Path ^> Edit ^> New
echo       Type:  C:\mingw64\bin  then click OK everywhere
echo  5. Open a NEW Command Prompt and double-click this .bat again
echo.
pause
exit /b 1

:gcc_found
echo.
echo  Compiler info:
"%GCC_PATH%" --version 2>&1 | findstr /i "gcc"
echo.

REM --- Step 4: Compile -----------------------------------------
echo  Compiling all source files...
echo.

"%GCC_PATH%" -Wall -Wextra -std=c99 -pedantic -o library_system.exe main.c member1_singly_linked_list.c member2_doubly_linked_list.c member3_queue.c member4_stack.c member5_linear_search.c member6_bubble_sort.c member7_selection_sort.c

if %errorlevel% neq 0 (
    echo.
    echo  +============================================================+
    echo  ^|  [FAILED] Compilation error. See messages above.          ^|
    echo  +============================================================+
    echo.
    pause
    exit /b 1
)

echo.
echo  +============================================================+
echo  ^|  [SUCCESS] library_system.exe created!                    ^|
echo  +============================================================+
echo.
echo  Launching Library Management System...
echo.

library_system.exe

echo.
echo  Program finished.
pause
endlocal
