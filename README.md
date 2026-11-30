# Project_3_COP3530

## Introduction
A C++ program that compares **A* search** vs. **Dijkstra's algorithm**, demonstrating how A* improves upon Dijkstra's approach using heuristics to find shortest paths more efficiently.

## Prerequisites
* **CMake** (version 3.10 or higher)
* A **C++ compiler** supporting C++17 (e.g., GCC, Clang, or MSVC)

## Simplest Method Using CLion

### Step 1: Download the Files
Click the **Code** button in the primary repository and select **Download ZIP** to download the source code and datasets.

### Step 2: Extraction
Extract the ZIP file in your Downloads folder, then open the extracted folder in **CLion** as a project.

### Step 3: Build the Executable
Open `CMakeLists.txt`. When prompted to select a build file, choose `CMakeLists.txt`. Once loaded, select and build the **Routebench** executable from the top toolbar.

### Step 4: Run Routebench and Choose Dataset Using CLion
After the executable builds, run it and choose one of the prebuilt datasets (`data` file, synthetic city, or synthetic region). Highlight the desired file in the CLion Project tool window, press `Ctrl + Shift + C` (or `Cmd + Shift + C` on macOS) to copy its absolute path, and paste it when prompted.region. 

## Command-Line Method Using CMake

### Step 1: Clone or Download the Repository
Clone the repository via terminal or download and extract the ZIP file, then navigate into the project root directory:
```bash
git clone <repository-url>
cd Project_3_COP3530
```

### Step 2: Configure and Build with CMake
Create a `build` directory, generate the build files, and compile the **Routebench** executable:
```bash
mkdir build
cd build
cmake ..
cmake --build .
```
*(Optional: Add `--config Release` to `cmake --build .` on Windows/MSVC for faster pathfinding execution.)*

### Step 3: Run Routebench
Run the compiled executable from the `build` directory:
* **Linux / macOS:**
  ```bash
  ./Routebench
  ```
* **Windows (PowerShell / Command Prompt):**
  ```powershell
  .\Routebench.exe
  ```
  *(Note: If built using Visual Studio/MSVC, the executable may be located at `.\Debug\Routebench.exe` or `.\Release\Routebench.exe`.)*

### Step 4: Provide the Dataset Path
When prompted by the program, enter the relative or absolute path to your chosen dataset from the `build` directory (for example, `../data/<dataset_filename>`).

## Navigating the Menu
### Option 1 & 2: Inputing Vertices
Option 3 will not function unless you select both a valid start and ending vertex. Valid starting vertices are listed when the option is chosen, assuming that every vertex follows the rule of being between 1 and the total number of nodes. Custom datasets that do not follow this rule may have issues.

### Option 3: Running a Comparison
If the start and end vertices are valid, will show the results of trying to find the shortest path between the two nodes, specifically how many nodes each algorithm needed to search to find their solution, the time each took, and the speedup of A* Search compared to Dijkstra's algorithm. It also stores the search into the history, allowing for it to be looked back using option 4.

### Option 4: Displaying the History
Displays a history of comparisons made and their results. This does not retain data from the Benchmarks created using option 5.

### Option 5: Benchmarking
Asks for another input of how many random pairs to test. It then runs through that many comparisons and returns the average number of nodes searched and the average amount of time to complete each search. Will not show up on the history, as each query and data about it will instead be written to another file named `results.csv`.

### Option 6: Exit
Allows the main function to resolve, terminating the program.


