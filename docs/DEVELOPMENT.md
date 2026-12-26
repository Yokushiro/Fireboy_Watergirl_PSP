# Development status

Implemented: PSP GU 480×272 rendering; two-player control; gravity and jumping; static platforms; elemental hazards; collectible diamonds; pressure plate, gate and exit; basic menu/result overlays; CI EBOOT packaging.

Next: validate rendering in PPSSPP and on hardware; improve collision response; move level data to modules; add sprite animation/audio; reconstruct level progression from legally usable source data; add save data and settings.

SWF_ANALYSIS.txt identifies symbols including FireBoy, WaterGirl, LevelArray, deadWater, deadFire, DiamondSound and CreateMainMenu. The original SWF and extracted level tables are not currently in this repository. Current room is independently implemented and does not claim exact original level fidelity.
