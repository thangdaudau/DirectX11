# TODO

- Editor
  - Menu Bar
  - Panel
    - Scene view (world editor) - Game view (game world) gọi chung là Viewport
    - ~~Inspector~~
      - ~~Mouse picking~~
      - ~~Gizmo~~
    - Hierarchy
    - Project browser
    - Console
  - Profiling
  - ~~Picking object (GPU picking) [1](https://www.youtube.com/watch?v=wYVaIOUhz6s&list=PLlrATfBNZ98dC-V-N3m0Go4deliWHPFwT&index=96) [2](https://www.rastertek.com/dx11win10tut47.html) [3](https://www.youtube.com/watch?v=71G-PVpaVk8)~~

- Tích hợp [DirectXMesh](https://github.com/microsoft/DirectXMesh)
- Physics
  - Abitrary collider shape
  - Triến khai PhysicsSystem::Poll để đồng bộ transform từ Physics lên Scene bằng gPhysicsScene->getActiveActors và actor->userData (map về Entity)
- [Materials](https://www.barradeau.com/nicoptere/dump/materials.html)

- Debug
  - Cho phép vẽ point/line (mặc định của Direct3D đần vl, một point vẽ đúng một pixel ạ lạy bố)

- CMake build variant: RelWithDebInfo
  - Cách làm:
    - Bước 1: `ctrl + shift + p`
    - Bước 2: gõ `CMake: Select Variant`
    - Bước 3: chọn `RelWithDebInfo` `Optimize for speed - include debug information.`
