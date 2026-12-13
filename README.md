# EC665 Tiger - HeliSim

## Requires

| mod | why |
|---|---|
| BradMick's HeliSim 1.6.1.0 or later | the flight model this pack drives; 1.6.1.0 is what flies this pack on Core's rigid body and wheels |
| BW-Mod | the Tiger itself (`bwa3_tiger`) |
| CBA_A3 | HeliSim's dependency |

Load all three in game. This pack loads after HeliSim and after BW-Mod's Tiger.

## Trim ball

BW-Mod's helmet display ball shows HeliSim's ball (`bmkhs_aero_beta_g`) in both seats, full scale
at 0.15 g, on the low side. `config\custom\hmdTrimBall.hpp` puts the ball's bone on user MFD value
0, and every frame, on each crew member's own machine, `functions\custom\fn_updateTrimBall.sqf` sets
that value from HeliSim's ball, as the AH-64D does.
