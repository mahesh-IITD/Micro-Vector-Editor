
# Compilation and Execution

build the project using the CMake build system:

1. Create Build Directory:
`mkdir build && cd build`
2. configure:
`cmake ..`
3. Build:
`make`
4. Run:
`./VectorEditor`

# Features Implemented

Shapes: Line, Rectangle, Circle, Rounded Rectangle, Hexagon, Freehand, and Text.
Styling: Stroke and Fill color selection.
File Operations: New, Open, Save, and Save As for SVG files.
Editing: Select, Resize, Delete, and Cut/Copy/Paste.
Undo/Redo: Full state management via undo/redo stacks.

# Code Quality Highlight
File size: every code is under 100 lines as per assignment.
Memory Management: Uses smart pointers (`std::shared_ptr`) throughout.
Header Purity: Headers contain signatures only; no implementation code is present in `.hpp` files.
Custom Parser: self-written SVG/XML parser without third-party XML libraries.
