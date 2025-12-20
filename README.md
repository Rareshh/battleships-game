# Battleships Simulator & Statistics

## Overview
This project implements a simulation of the classic **Battleships** game,
followed by a statistical analysis module secured by the **Hill Cipher**
encryption algorithm. The program simulates matches between two players on
dynamically allocated grids, calculates performance metrics, and processes
encrypted queries regarding game statistics.

## Project Structure
The project is modularized into the following components:

* **`battleships.c`**: The main entry point. It orchestrates the game flow,
    handles input/output, and manages the logic for processing both plain and
    encrypted statistical queries.
* **`game.c / game.h`**: Handles the core game mechanics. This includes:
    * Dynamic allocation of game boards.
    * Validating and placing ships (Albacore, Laffey, Belfast, Yamato, Shinano).
    * Executing attacks and tracking hits/misses.
* **`extension.c / extension.h`**: Implements the statistical logic.
    It calculates player accuracy and solves complex queries (minimum
    hits needed to reach a target accuracy) using sorting and mathematical 
    approximations.
* **`hill_cipher.c / hill_cipher.h`**: Implements the Hill Cipher algorithm.
    It handles matrix multiplication, determinant calculation, modular
    arithmetic (modulo 37), and finding the modular inverse matrix for
    decryption.

## Compilation and Execution
A `Makefile` is provided to compile and clean the project.

#### **Created by Spinu Rares.**
