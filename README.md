# SimianViewerMultExpCompPlugin

A ManiVault view plugin for the multi-species expression-comparison panel in Cytosplore Simian Viewer. It presents expression values for a gene across species and receives species, dataset, selection, and comparison context from the surrounding Simian workspace.

## How it fits

The view embeds a web-based chart and exchanges chart data and interaction events with C++ through a Qt WebChannel communication object. Its options select two differential-expression statistics point datasets and include species labels, a gene identifier, neighborhood, and selection color. In the main Simian workflow these values are coordinated through ManiVault public actions; the standalone view does not itself load or compute the full comparative analysis.

## Follow the implementation

- [`src/SimianViewerMultExpCompPlugin.cpp`](src/SimianViewerMultExpCompPlugin.cpp): plugin lifecycle and action wiring.
- [`src/SimianViewerMultExpCompOptionsAction.cpp`](src/SimianViewerMultExpCompOptionsAction.cpp): input filtering and comparison settings.
- [`src/SimianViewerMultExpCompWidget.cpp`](src/SimianViewerMultExpCompWidget.cpp): web-view bridge and data/selection messages.
- [`src/SimianViewerMultExpCompPlugin.json`](src/SimianViewerMultExpCompPlugin.json): plugin metadata.

## Build

Build with CMake 3.22+ in a ManiVault development environment with Qt 6 Widgets and WebEngineWidgets, plus ManiVault Core, PointData, and ClusterData. The target requests C++20.

```powershell
cmake -S . -B build -DManiVault_INSTALL_DIR="C:/Path/To/ManiVault"
cmake --build build --config Release
```

For the complete workflow and linked views, see [`SimianViewerPlugin`](../SimianViewerPlugin/README.md).
