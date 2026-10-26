/////////////////////////////////////////////////////////////////////////////////////////////
// Flight Controls //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
    inputLagValue     = 0.95;
    //Casual mode auto pitch target
    autoAttLevelPitch = -5.0;     //deg
    autoAttRollLimit  = 30.0;     //deg, bank commanded by the roll key

/////////////////////////////////////////////////////////////////////////////////////////////
// FMC              /////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Field reference: \bmkhs_helisim\fmc.hpp. PID gains {kp, ki, kd, limit}. These are the
//tuning that defines how the aircraft handles - one set does not carry across airframes.
//No systems (useSystems = 0), so nothing gates them.
    class FMC {
        class Sas {
            gate[]      = {};
            pitch[]     = {0.0013, 0.0000, 0.0000175, 0.00};
            roll[]      = {0.00085, 0.0000, 0.0000175, 0.00};
            yaw[]       = {0.0052, 0.00087, 0.00044, 0.002523};
        };
        class AttitudeHold {
            gate[]      = {};
            subModes[]  = {"pos", "vel", "att"};
            posPitch[]  = {0.01925, 0.0009, 0.0155, 0.1};     //position / velocity hold
            posRoll[]   = {0.014, 0.0018, 0.023, 0.1};
            attPitch[]  = {0.04625, 0.00125, 0.0225, 0.1};
            attRoll[]   = {0.02, 0.00075, 0.009, 0.1};
        };
        class AltitudeHold {
            gate[]      = {};
            rad[]       = {0.015, 0.00003, 0.0015, 0.05};
            bar[]       = {0.015, 0.00003, 0.0015, 0.05};
        };
        class HeadingHold {
            gate[]      = {};
            subModes[]  = {"hdg", "yaw", "trn"};
            hdg[]       = {0.0750, 0.0200, 0.0050, 0.1};
            //Turn coordination. Error is lateral g and the output is clamped to the hold's
            //authority (0.1), so size these against that rather than the +-1 gauge.
            trn[]       = {0.2500, 0.0600, 0.3000, 0.1};
        };
    };

    //Auto-pedal
    pidAutoAttPitch[]   = {0.0925, 0.0025, 0.0220, 0.1};
    pidAutoAttRoll[]    = {0.0400, 0.0015, 0.0250, 0.1};
    pidAutoPedalHdg[]   = {0.0500, 0.0025, 0.0250, 0.15};   //half the AH-64D's - yaw/roll swung in the hover
    pidAutoPedalNtt[]   = {0.0150, 0.0080, 0.0100, 0.15};   //kp half the AH-64D's - swung into NTT
    pidAutoPedalAero[]  = {0.6000, 0.5000, 0.4000, 0.1};
