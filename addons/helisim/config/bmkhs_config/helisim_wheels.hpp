/////////////////////////////////////////////////////////////////////////////////////////////
// Wheels ///////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Core runs the wheels; friction is the AH-64D's. BW-Mod's model keeps its own gear animation
//(Arma's altSurface) and land contacts, so no compressionSource or animationSource.
//Axles from bwa3_tiger.p3d: the Memory LOD axle swung about its strut pivot by that animation,
//extended[] as in flight and position[] as on the ground; x and radius from the land contacts.

    class Wheels {
        brakeControl   = "parkBrake";
        muRoll         = 0.015;
        muBrake        = 0.8;
        muSide         = 0.7;
        muCastorFree   = 0.1;
        muCastorLocked = 0.8;
        castorTrail    = 0.09;   //m, the AH-64D's - the Tiger's is not sourced
        castorPinAngle = 5.0;    //deg, the AH-64D's - the Tiger's is not sourced

        class Wheel01 {
            name       = "right main";
            position[] = { 1.140,  2.757, -1.494};
            extended[] = { 1.140,  2.849, -1.679};
            radius     = 0.326;
            braked     = 1;
        };
        class Wheel02 {
            name       = "left main";
            position[] = {-1.118,  2.757, -1.494};
            extended[] = {-1.118,  2.849, -1.679};
            radius     = 0.326;
            braked     = 1;
        };
        class Wheel03 {
            name       = "tail";
            position[] = { 0.017, -4.960, -1.745};   //the model's strut strokes 2.6 cm
            extended[] = { 0.017, -4.929, -1.771};
            radius     = 0.228;
            castors    = 1;
            lockControl = "tailWheelLock";
        };
    };
