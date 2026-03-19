# Producer-Consumer System (C, Unix)

## Overview
This project implements the producer-consumer problem using POSIX shared memory in C. It also includes interprocess communication using UNIX pipes.

## Features
- Collatz sequence generation using shared memory
- Producer-consumer architecture
- Interprocess communication with UNIX pipes
- Process management using fork() and wait()

## Technologies
- C
- Unix/Linux
- POSIX shared memory
- Pipes and system calls

## How to Run

### Run
./producer 35  
./consumer  
./pipes  

### Compile
```bash
gcc Collatz-Producer.c -o producer
gcc Collatz-Consumer.c -o consumer
gcc Two-Pipes.c -o pipes
