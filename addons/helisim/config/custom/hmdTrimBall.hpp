//BW-Mod's HMD ball, on the trim ball: user MFD value 0, -1 the left end, +1 the right.
//Its ends swapped: on BW-Mod's own, +0.21 drew left of centre (in game, 2026-12-13).
//Set by bmkhs_ec665_helisim_fnc_updateTrimBall.
class AirplaneHUD_Tiger {
    class Bones {
        class HorizonBankRot {
            source = "user";
            sourceIndex = 0;
            sourceScale = 1;
            min = -1;
            max = 1;
            minPos[] = {0.59,0.84};
            maxPos[] = {0.41,0.84};
        };
    };
};
