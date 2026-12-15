# Algorithms - Assignment 1

## Team Members

- Ameer Edghim
- Rayan Nsrawe

## Project Files

| File | Description |
|---|---|
| Course.h | Defines the Course structure. |
| Algorithms.h | Declares the algorithm functions. |
| Algorithms.cpp | Implements Merge Sort, COUNT, ROOMS, ENROLLMENTS and exhaustive algorithms. |
| main.cpp | Reads input, executes the algorithms and prints the results. |
| tests.cpp | Contains automated tests. |
| doctest.h | Automated testing library. |
| testdata/ | Contains input files and expected output files. |

## Compiler and Library Versions

- Compiler: GCC (g++) 16.2.0 - MSYS2 UCRT64
- Testing library: doctest 2.5.0

## Build and Run the Main Program

Compile:

```powershell
g++ -Wall -Wextra main.cpp Algorithms.cpp -o main.exe
```

Run:

```powershell
.\main.exe
```

## Input and Output Redirection

```powershell
cmd /c "main.exe < testdata\sample.in > actual.out"
```

Compare the actual output with the expected output:

```powershell
Compare-Object (Get-Content testdata/sample.out) (Get-Content actual.out) -SyncWindow 0 -CaseSensitive
```

If no differences are displayed, the outputs match.

## Build and Run Automated Tests

Compile:

```powershell
g++ -Wall -Wextra tests.cpp Algorithms.cpp -o tests.exe
```

Run:

```powershell
.\tests.exe
```

## External Dependencies

The project uses doctest 2.5.0.
The doctest.h file is included in the repository.