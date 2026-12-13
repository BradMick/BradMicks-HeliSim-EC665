/////////////////////////////////////////////////////////////////////////////////////////////
// Flight Controls //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
    inputLagValue     = 0.95;
    //Auto taxi pitch floor
    autoTaxiPitchFloor = -5.0;    //deg

/////////////////////////////////////////////////////////////////////////////////////////////
// FMC              /////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Field reference: \bmkhs_helisim\fmc.hpp. PID gains {kp, ki, kd, limit}. These are the
//tuning that defines how the aircraft handles - one set does not carry across airframes.
//No systems (useSystems = 0), so nothing gates them.
//The SAS and holds are the Arma-physics rows scaled for Core's rigid body by old over new control
//power (guide, step 9): pitch x11.86 and roll x3.50 (cyclic coefficient x chord), yaw x4.31 (pedal
//yaw power, 267 -> 62 kNm); then roll x0.9954 (rollLiftCoef 0.0860 -> 0.0864); then, for the
//120 deg/s pitch rate, pitch x0.6690 (pitchLiftCoef 0.0566 -> 0.0846) and roll x0.9942 (0.0864 ->
//0.0869). The limits are the aircraft's and unchanged.
    class FMC {
        class Sas {
            gate[]      = {};
            pitch[]     = {0.01032, 0.0000, 0.0001389, 0.00};
            roll[]      = {0.002946, 0.0000, 0.00006065, 0.00};
            yaw[]       = {0.02239, 0.003747, 0.001895, 0.002523};
        };
        class AttitudeHold {
            gate[]      = {};
            subModes[]  = {"pos", "vel", "att"};
            posPitch[]  = {0.1528, 0.007145, 0.1230, 0.1};     //position / velocity hold
            posRoll[]   = {0.04852, 0.006238, 0.07971, 0.1};
            attPitch[]  = {0.3671, 0.009922, 0.1786, 0.1};
            attRoll[]   = {0.06932, 0.002599, 0.03119, 0.1};
        };
        class AltitudeHold {
            gate[]      = {};
            rad[]       = {0.015, 0.00003, 0.0015, 0.05};
            bar[]       = {0.015, 0.00003, 0.0015, 0.05};
        };
        class HeadingHold {
            gate[]      = {};
            subModes[]  = {"hdg", "yaw", "trn"};
            hdg[]       = {0.323, 0.08613, 0.02153, 0.1};
            //Turn coordination. Error is lateral g and the output is clamped to the hold's
            //authority (0.1), so size these against that rather than the +-1 gauge.
            trn[]       = {1.077, 0.2584, 1.292, 0.1};
        };
    };

    //Rate command, auto pedal and auto taxi: the AH-64D's rows scaled by its hover control power over
    //the Tiger's (deg/s2 per unit, Core's rig): pitch x1.44, roll x0.96, yaw x0.57; then roll x0.9954
    //(rollLiftCoef 0.0860 -> 0.0864), and for the 120 deg/s pitch rate pitch x0.6690 and roll x0.9942,
    //as the SAS above.
    //Keyboard rate command: control per deg/s of rate error
    pidRateCommandPitch[] = {0.02890, 0.1445, 0.0002890, 1.0};
    pidRateCommandRoll[]  = {0.01425, 0.07126, 0.0001425, 1.0};
    pidRateCommandYaw[]   = {0.0456, 0.114, 0.000456, 1.0};
    //Auto-pedal - the pilot's feet: the hover and nose-to-tail limit is the whole pedal (the hover
    //alone takes 0.33 right). Forward flight's limit is 0.50, as the AH-64D's (line 52) and UH-60's
    //(line 167) helisim_flightControls.hpp. Aero's third value is pedal per deg/s of yaw rate on the rigid body.
    pidAutoPedalHdg[]   = {0.0228, 0.00456, 0.0228, 1.00};
    pidAutoPedalNtt[]   = {0.0684, 0.01824, 0.0228, 1.00};
    pidAutoPedalAero[]  = {1.368, 4.56, 0.0171, 0.50};
    //Keyboard auto taxi: cyclic per kt of taxi speed error
    pidAutoTaxi[]       = {0.04956, 0.009915, 0.0000, 0.15};
    //Its roll, rolling on the wheels: cyclic per deg/s of roll rate, the limit the most cyclic
    pidAutoTaxiRoll[]   = {0.0000, 0.09501, 0.0000, 0.30};
