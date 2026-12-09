# CMPUT 350 HW 3

## Programming Referances
- https://en.cppreference.com/cpp
- https://www.sfml-dev.org/documentation/3.1.0/
- https://www.internalpointers.com/post/writing-custom-iterators-modern-cpp

## Implementation Notes

- We are using a custom slotmap storage rather than the given storage system, implemented such that it's easy to go from iterating one component to getting it's entity ID.
- Inputs are handled by an Input Manager.
- The game keeps its speed and acceleration units in pixels/second and pixels/second^2. Thus it's nearly able to deal with variable framerate (however, the game is locked at 60fps because of the current drag implementation).
- Dynamic camera screen percentages are slightly different from those listed in spec.
- Rendering is done in batches, and seperated by shader and scene.
- Rendering is ordered first by location in the scene stack, then by depth number within the stack.
- Spawners create 5 flies that do flocking and are attracted to the player. Flocking forces are calculated without a spacial repercentation, so they take O(n^2) time.

## Contributions
### Wren Durbano
#### Project Part 2
- Custom storage system
- MathUtil (copied from Project 1)
- Map loading
- Entity
- Entity Manager
- Window Manager
- Input Manager
- ECS Engine
- Input System
- Sprite System
- Collision System
- Input System
- Jump & Dash
- Player animation
- Camera System & camera initialization
- Screenshake
- Spawner
- General optimization, fixes, & polish
#### Project Part 3
- Update Sprite Manager
- Add shaders & depth sorting
- Create third parallax layer
- Changes to physics and camera
- Add text popups
- Make abilities unlockable
- Add flocking to collectibles

### Liam Latham
#### Project Part 2
- Sound Manager
- Sprite Manager
- CollisionLate System
- Gravity System
- Movement System
- Spawn System
- Score System
- Create/initialize Player
- Collectables
#### Project Part 3
- Scene.h
- Update ECSEngine
- Initialize scenes in main
- Add title scene
- Add pause scene
- Shader Manager
- Design level
