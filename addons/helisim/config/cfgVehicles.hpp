#include "\bmkhs_helisim\fmOverride.hpp"

class CfgVehicles {
    class Helicopter;
    class Helicopter_Base_F : Helicopter {
        class Turrets;
    };
    //The base Tiger, reopened with its own parent so its config is extended, not replaced.
    //Everything else about the aircraft - model, crew, weapons, fuel capacity - stays as it is.
    class BWA3_Tiger_base : Helicopter_Base_F {
        //Core owns the force coefficients - packs cannot tune them
        BMKHS_FM_OVERRIDE

        #include "bmkhs_ec665_config.hpp"

        class Turrets : Turrets {
            class MainTurret;
        };
        //The pilot's HMD
        class MFD {
            #include "custom\hmdTrimBall.hpp"
        };
    };
    //BW-Mod gives these their own HMDs: the gunner's in both, the RMK's pilot's too
    class BWA3_Tiger : BWA3_Tiger_base {
        class Turrets : Turrets {
            class MainTurret : MainTurret {
                class MFD {
                    #include "custom\hmdTrimBall.hpp"
                };
            };
        };
    };
    class BWA3_Tiger_RMK_base : BWA3_Tiger_base {
        class Turrets : Turrets {
            class MainTurret;
        };
    };
    class BWA3_Tiger_RMK : BWA3_Tiger_RMK_base {
        class MFD {
            #include "custom\hmdTrimBall.hpp"
        };
        class Turrets : Turrets {
            class MainTurret : MainTurret {
                class MFD {
                    #include "custom\hmdTrimBall.hpp"
                };
            };
        };
    };
};
