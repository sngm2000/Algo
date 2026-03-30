# AlgoVisualizer

A C++ algorithm visualizer built with SFML + ImGui.

## Project Structure

```
AlgoVisualizer/
├── CMakeLists.txt
├── src/
│   ├── main.cpp              ← game loop + ImGui UI
│   ├── Visualizer.h          ← owns array, steps, playback state
│   ├── Renderer.h            ← all SFML drawing
│   ├── Step.h                ← shared data struct
│   └── algorithms/
│       ├── Algorithm.h       ← abstract base class
│       ├── BubbleSort.h
│       ├── SelectionSort.h
│       ├── InsertionSort.h
│       └── MergeSort.h
└── vendor/                   ← paste ImGui + ImGui-SFML source files here
```

## Setup

### Step 1 — Install SFML

**Windows (vcpkg)**
```bash
vcpkg install sfml
```

**Linux**
```bash
sudo apt install libsfml-dev
```

**Mac**
```bash
brew install sfml
```

---

### Step 2 — Get ImGui + ImGui-SFML (vendored)

Clone ImGui-SFML which includes instructions to get imgui itself:
```bash
git clone https://github.com/SFML/imgui-sfml.git
```

Copy these files into your `vendor/` folder:
- From imgui repo: `imgui.h`, `imgui.cpp`, `imgui_demo.cpp`, `imgui_draw.cpp`, `imgui_tables.cpp`, `imgui_widgets.cpp`, `imgui_internal.h`, `imconfig.h`, `imstb_rectpack.h`, `imstb_textedit.h`, `imstb_truetype.h`
- From imgui-sfml repo: `imgui-SFML.h`, `imgui-SFML.cpp`

---

### Step 3 — Build

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

Run:
```bash
./AlgoVisualizer       # Linux / Mac
AlgoVisualizer.exe     # Windows
```

---

## Keyboard Shortcuts

| Key | Action |
|-----|--------|
| `Space` | Play / Pause |
| `→` | Step forward |
| `←` | Step backward |
| `R` | Reset & shuffle |

---

## Adding a New Algorithm

1. Create `src/algorithms/YourAlgo.h`
2. Inherit from `Algorithm`
3. Implement `name()`, `description()`, `timeComplexity()`, `generateSteps()`
4. Register in `main.cpp`:
   ```cpp
   viz.algorithms.push_back(std::make_unique<YourAlgo>());
   ```

That's it — the UI, renderer, and step replay all work automatically.

---

## Roadmap (future algorithms to add)

- [ ] Quick Sort
- [ ] Heap Sort
- [ ] Linear Search
- [ ] Binary Search
- [ ] BFS / DFS on a graph
- [ ] Dijkstra's pathfinding
- [ ] Binary tree traversals
