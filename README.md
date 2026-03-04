## Overview

This project reads multiple text files and computes the **most frequent words** using **parallel processing in C++**.

The program processes files concurrently using **std::thread** to improve performance.

## Features

* Multi-file input
* Parallel word counting
* Displays top N most frequent words
* Implemented in modern **C++**
* Build system using **CMake**

## Project Structure

```
sample/               -> Sample input text files  
main.cpp              -> Entry point of program  
WordFrequency.cpp     -> Word counting logic  
WordFrequency.h       -> Header definitions  
CMakeLists.txt        -> Build configuration
```

## Build Instructions

```
mkdir build
cd build
cmake ..
make
```

## Run

```
./wordfreq
```

## Example Output

```
Top 5 Words:
the : 120
and : 95
data : 42
system : 35
thread : 30
```

## Technologies Used

* C++
* STL
* Multithreading (std::thread)
* CMake
