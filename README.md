Server
=========================
This project builds a Qt6-based server application with a fake server (FakeServer) demonstrating basic networking and application logic. It uses C++17 and is built with CMake.

Features

Simple server executable (server)

Implements a fake server using Qt’s networking classes (fakeserver.h/cpp)

Cross-platform (Linux, Windows, macOS)

Automatic Doxygen documentation generation (optional)

Prerequisites

Qt6 (Core, Quick, Gui, Network modules)

CMake ≥ 3.16

C++17 compatible compiler

Optional:

Doxygen for API documentation

Build Instructions

1. Clone or unzip the project and create a build directory:
   mkdir build && cd build

2. Configure CMake:

   cmake .. -DCMAKE_PREFIX_PATH=/path/to/Qt6/lib/cmake/Qt6

3. Build the project:

   make

This will generate the server executable in the build directory.
Run the Server

./server

Generate API Documentation

If Doxygen is installed, you can generate documentation with:
    make doc

    Doxygen configuration is read from Doxyfile.in

    Output will be generated in the build directory

Project Structure

server/
├─ main.cpp           # Entry point
├─ fakeserver.h/.cpp  # Fake server implementation
├─ CMakeLists.txt     # Build configuration
├─ Doxyfile.in        # Doxygen template

