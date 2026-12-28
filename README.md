# Roll Club v67

Ride the wheelchair outside the lakehouse, customize its paint and rims, or take off with twin rockets. Roll Club is a Windows x64 ViceHook plugin for GTA VI story mode.

[Download the Windows release](https://github.com/KingofKFCJamal/Roll-Club-GTA6/releases/download/v67/RollClub-v67-win64.zip) · [Image dump](#image-dump)

## Install

1. Set up [ViceHook](https://github.com/0x000NULL/vicehook).
2. Extract the ZIP. Copy `RollClub.asi` and the three `RollClub-Radio*.wav` files into the `mods` folder beside `ViceHook.dll`.
3. Start the game or press **Insert** to reload ViceHook plugins. Reloading resets plugin state.

To uninstall, close the game and remove those four files.

## Find the chair

Approach the lakehouse parking spot at X -2336.10645, Y -5555.48779, Z 3.16457. Leave the spot clear and stand at least one meter away. The chair respawns at this spot and has a minimap marker.

## Controls

Hold **/** while seated to see the guide. Press **1** to cycle through Realistic, Chaotic and Gun Mode. Flight works independently in all three modes.

| Key | Action |
| --- | --- |
| F / Shift + F | Enter or interact / exit the chair |
| WASD | Drive and steer, or control thrust and banking in flight |
| Space or X | Brake |
| Shift | Boost |
| Z / B | Jump or wheelie on the ground, climb or pitch down in flight |
| N + A or D | Drift |
| 1 | Cycle ride modes |
| 2 / 3 | Toggle rider protection / power assist |
| 4 or Numpad 4 / 5 | Cycle paint / rims |
| 6 | Pause or resume chair controls while stopped |
| 7 | Start rocket flight or begin landing |
| 8 / 9 | Change helmet / toggle automatic helmet while stopped |
| K | Buckle or release the seatbelt during flight. Starts off each flight |
| G | Toggle fixed aim and camera free aim in Gun Mode |
| Left mouse button or RT | Fire the mounted rifles in Gun Mode |

### Gun Mode

Gun Mode uses Chaotic handling. It switches the rider to unarmed and blocks personal firing while seated. Switch modes before selecting a personal weapon again. Free aim uses the center reticle. If the plugin cannot align the shot, it skips that round and retries while you hold fire.

### Flight

Watch the altimeter for height above ground. At four or more wanted stars, flying at or above 120 m triggers a jet escort. Descend below 80 m before the countdown expires to avoid combat. Dropping below four stars also clears the escort.

## Known limits

Some interactions require leaving the wheelchair. Door and mission restrictions still apply. Rim changes depend on the model. Free aim and personal weapon restrictions need more gameplay testing. A complete story playthrough has not been verified.

## Build from source

Use Visual Studio with the Windows x64 C++ tools. Set **VH** to the [ViceHook checkout](https://github.com/0x000NULL/vicehook/tree/f08ca1ff2276d46d0ee3e2e3700938a856425cbc) and **KEROSENE** to the [Kerosene checkout](https://github.com/ACDevkit/Kerosene/tree/8df19a53bdc6a2dc2708c2bd3fcaea63eed74eed). Run **build.cmd** to compile **build/RollClub.asi** and run the tests. The three radio files are in **audio/**.

See [ViceHook's license](ViceHook-LICENSE.txt) and [Kerosene's license](Kerosene-LICENSE.txt).

## Image Dump
<img width="3440" height="1440" alt="vodka_eaF9O8Sx0B" src="https://github.com/user-attachments/assets/de6ed05d-6c2d-4b83-b294-7980eb48d3d1" />
<img width="3440" height="1440" alt="vodka_f2AleDZFQJ" src="https://github.com/user-attachments/assets/e68199c9-36b7-4710-9447-4cf60145d2aa" />
<img width="3440" height="1440" alt="vodka_DGVk1s1Sdw" src="https://github.com/user-attachments/assets/1c9a32a1-6b3a-49ed-b5fa-2c83276d5c25" />
<img width="3440" height="1440" alt="vodka_lmHXp6XotU" src="https://github.com/user-attachments/assets/e8041af7-0c30-483b-a587-0ad602f2cb31" />
<img width="3440" height="1440" alt="vodka_NykdyDjOpo" src="https://github.com/user-attachments/assets/718e72d7-0987-44e1-9685-9e0589040604" />
<img width="3440" height="1440" alt="vodka_h5CmaEn2Cn" src="https://github.com/user-attachments/assets/dc3905e8-d809-4b17-9bb8-e44577307073" />
<img width="3440" height="1440" alt="vodka_3syKRm9FYS" src="https://github.com/user-attachments/assets/5ed0f53d-0da3-456e-a96a-90cc829f1bfc" />
<img width="3440" height="1440" alt="vodka_W1XxKB1HIr" src="https://github.com/user-attachments/assets/c852d581-53fd-40b5-842f-c33db2474d2b" />

![Rocket flight above the airfield](images/vodka_2sm9xvX9nM.jpg)
![Four-star police pursuit at night](images/vodka_eetFNr6HjE.jpg)
![Early twin rifle prototype over the wetlands](images/vodka_JmikxG2jtD.png)
