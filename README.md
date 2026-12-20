# Roll Club v29

The wheelchair control tab and guide hide when the pause menu or map opens and return during gameplay.

A Windows x64 ViceHook plugin for GTA VI story mode. Ride the wheelchair parked outside the lakehouse, switch between Realistic and Chaotic handling, and customize the paint.

## Install

1. Start with a working [ViceHook installation](https://github.com/0x000NULL/vicehook).
2. Extract the release ZIP and copy only RollClub.asi into the mods folder beside ViceHook.dll. Replace an older RollClub.asi if present.
3. Start the game or press Insert to reload all ViceHook plugins. Reloading resets their runtime state.

To uninstall, close the game and remove RollClub.asi. No separate parking file is required.

## Find the chair

Approach the lakehouse parking spot at X -2336.10645, Y -5555.48779, Z 3.16457. The plugin checks within 40 meters. Leave the spot clear and stand at least a meter away. The plugin tracks the existing chair and checks for a replacement when it disappears. There is no summon key.

## Controls

Hold **/** while seated to see the guide. These keys assume the default keyboard bindings.

| Key | Action |
| --- | --- |
| F | Enter or exit using the game's vehicle control |
| WASD | Drive, reverse and turn |
| Space or X | Brake |
| Shift | Hold while driving to boost |
| Z | Jump |
| B | Wheelie |
| N + A or D | Drift |
| 1 | Toggle Realistic and Chaotic handling |
| 2 | Toggle rider protection |
| 3 | Toggle power assist |
| 4 or Numpad 4 | Cycle 11 paint options |
| 5 | Cycle rim options |
| 6 | Pause or resume chair controls while stopped |

## Known limits

Some interactions require exiting the wheelchair. The plugin respects normal doors and mission restrictions. Rim changes depend on model support. The guide shows the requested paint color. Allow about a second for the automatic retry. Physical paint changes were confirmed in one in-game setup. A complete story playthrough has not been verified.

## Build from source

Use Windows, Visual Studio with the C++ x64 tools, and a ViceHook source checkout. The release was built against ViceHook commit f08ca1ff2276d46d0ee3e2e3700938a856425cbc. Set the VH environment variable to the checkout root containing sdk/inc and menu/spawnlist.h. Run build.cmd. It creates build/RollClub.asi and runs the motion, paint and parking simulations.

ViceHook is a separate dependency. Its MIT notice is included in ViceHook-LICENSE.txt.

## Image Dump
<img width="3440" height="1440" alt="vodka_eaF9O8Sx0B" src="https://github.com/user-attachments/assets/de6ed05d-6c2d-4b83-b294-7980eb48d3d1" />
<img width="3440" height="1440" alt="vodka_f2AleDZFQJ" src="https://github.com/user-attachments/assets/e68199c9-36b7-4710-9447-4cf60145d2aa" />
<img width="3440" height="1440" alt="vodka_DGVk1s1Sdw" src="https://github.com/user-attachments/assets/1c9a32a1-6b3a-49ed-b5fa-2c83276d5c25" />
<img width="3440" height="1440" alt="vodka_lmHXp6XotU" src="https://github.com/user-attachments/assets/e8041af7-0c30-483b-a587-0ad602f2cb31" />
<img width="3440" height="1440" alt="vodka_NykdyDjOpo" src="https://github.com/user-attachments/assets/718e72d7-0987-44e1-9685-9e0589040604" />
<img width="3440" height="1440" alt="vodka_h5CmaEn2Cn" src="https://github.com/user-attachments/assets/dc3905e8-d809-4b17-9bb8-e44577307073" />
<img width="3440" height="1440" alt="vodka_3syKRm9FYS" src="https://github.com/user-attachments/assets/5ed0f53d-0da3-456e-a96a-90cc829f1bfc" />
<img width="3440" height="1440" alt="vodka_W1XxKB1HIr" src="https://github.com/user-attachments/assets/c852d581-53fd-40b5-842f-c33db2474d2b" />
