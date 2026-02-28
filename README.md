# Libzork: The Interactive Fiction Engine

## Overview
**Libzork** is a highly modular, interactive fiction engine implemented in C++20. It allows users to write textual adventures (Zork-like games) using intuitive YAML files and provides multiple ways to parse, run, and display the stories.

Whether you want a classic text REPL (Read-Eval-Print Loop), an interactive "smart" runner with synonym recognition, or a graph compiler that exports your adventure to static HTML pages, Libzork has you covered.

## ✨ Features
*   **Data-Driven Stories**: Write your entire story tree, variables, and choices in simple `story.yml` files.
*   **Variable State & Inventory**: Robust variable tracking system. Add, subtract, and assign conditional triggers to block or reveal certain choices in your story conditionally.
*   **Undo/Redo History**: Advanced state management pattern allowing you to `.undo` a bad decision during the game and restore your previous state!
*   **Save & Restore**: Instantly serialize your current gameplay position inside a `.yml` save file and load it back later through `.save` and `.restore`.
*   **Smart Synonym Parser**: Built-in NLP-lite tokenization! Type `grab the key` instead of selecting a number, and the engine evaluates synonyms based on a `synonyms.yml` dataset.
*   **HTML Exporter Mode**: Don't want to play in a console? Run the tool in `--html` mode to turn your story graph into playable, connected HTML web pages via a Breadth-First-Search (BFS) traversal.

## 🚀 Quick Start
### Requirements
- C++20 compatible compiler (GCC 12+, Clang 15+)
- CMake 3.21.2+
- `yaml-cpp` library

### Building the Project
```bash
cmake -B build
cmake --build build
```

### Running a Story
The generated executable is `zorkxplorer`.
```bash
# Run the classic interactive REPL
./build/zorkxplorer --story examples/story.yml

# Run with the Smart NLP Parser
./build/zorkxplorer --story examples/story.yml --smart examples/synonyms.yml

# Export the story to static HTML pages
./build/zorkxplorer --story examples/story.yml --html
```

## 🛠 Architecture
The engine uses modern C++ paradigms, including:
- **Pimpl Idiom (Pointer to Implementation)**: Perfect ABI stability and compilation speed enhancements.
- **Factory Design Pattern**: Strict abstraction allowing dependency injection for all core `Story`, `Node`, `Runner`, and `Store` entities.
- **Virtual Interfaces & Late Binding**: Enforcing loose coupling across the engine's modules.

## 🤝 Contribution
This project implements the specifications of the `Rush C++` academic project. Feel free to fork and add your own runners, web interfaces, or graphical adaptations.
