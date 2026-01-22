# Flappy Bird Terminal

A performance-oriented C++ implementation of the Flappy Bird mechanics, engineered specifically for the Windows Console environment. This project demonstrates low-level system programming, manual memory management, and hardware-accelerated terminal rendering.

## Technical Overview

The application is built on a custom-designed engine that bypasses standard I/O streams in favor of direct **Windows Console API** manipulation. This architecture allows for a high-refresh-rate experience without the flickering typical of terminal-based software.

### Key Engineering Features

* **Double-Buffered Rendering:** Utilizes `WriteConsoleOutputCharacter` and `WriteConsoleOutputAttribute` to manage a back-buffer, ensuring atomic frame updates and consistent visual integrity.
* **Kinematic Physics Engine:** Implements a discrete-time integration system for gravity and thrust, resulting in smooth parabolic flight paths rather than coordinate-snapping.
* **AABB Collision Detection:** Employs Axis-Aligned Bounding Box logic modified for character-grid coordinates to handle precise interaction between the player entity and procedurally generated obstacles.
* **Object Pooling:** Obstacle "towers" are managed via a parcel system that recycles memory and coordinate data to maintain a constant memory footprint during long-running sessions.

## System Requirements

* **Operating System:** Windows 10 or Windows 11 (utilizing `Windows.h`).
* **Compiler:** MSVC (Microsoft Visual C++) via Visual Studio 2022.
* **Shell:** Windows Command Prompt (cmd.exe). Note: Terminal emulators like Git Bash or MinTTY do not fully support the Windows Console API calls used for this buffer management.

## Installation and Execution

1.  **Clone the repository:**
    `git clone https://github.com/Braxt-n/FlappyBirdTerminal.git`
2.  **Open the solution:**
    Launch `FlappyBirdTest.sln` in Visual Studio.
3.  **Build:**
    Set the solution configuration to `Release` and the platform to `x64`.
4.  **Run:**
    Execute the compiled binary through the local debugger or directly from the `x64/Release` directory.

## Project Structure

* `Bird.h / .cpp`: Defines player physics, state-based sprite selection, and collision logic.
* `screenBuffer.h / .cpp`: Encapsulates the Windows Console Handle management and buffer manipulation.
* `FlappyBirdTest.cpp`: Orchestrates the main execution loop, frame timing, and menu state machine.
