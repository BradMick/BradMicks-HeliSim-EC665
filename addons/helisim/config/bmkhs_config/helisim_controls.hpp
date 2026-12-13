//EC665 Tiger cockpit controls. No systems (useSystems = 0): only the two the wheels name.
//Field reference: \bmkhs_helisim\controls.hpp. crew[]: both seats - BW-Mod marks the gunner
//isCopilot; which seat reaches the brake on the real aircraft is not sourced.

class Controls {
    //Parking brake, set at rest. Named by Wheels brakeControl.
    class ParkBrake {
        variableName = "parkBrake";
        rest         = 1;
        wraps        = 1;
        networked    = 1;
        crew[]       = {"pilot", "copilot"};
        class Positions {
            class Off { displayName = "Parking Brake - Release"; value = 0; };
            class On  { displayName = "Parking Brake - Set";     value = 1; };
        };
    };

    //Tail wheel lock, locked at rest. Named by the tail wheel's lockControl.
    class TailWheelLock {
        variableName = "tailWheelLock";
        rest         = 1;
        wraps        = 1;
        networked    = 1;
        crew[]       = {"pilot", "copilot"};
        class Positions {
            class Unlock { displayName = "Tail Wheel - Unlock"; value = 0; };
            class Lock   { displayName = "Tail Wheel - Lock";   value = 1; };
        };
    };
};
