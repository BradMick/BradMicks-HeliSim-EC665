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
//0.0869); then, for the new tail, pitch x1.0071 (0.0846 -> 0.0840) and roll x1.0046 (0.0869 -> 0.0865).
//then, 2026-12-26, for the AH-64D's rates, pitch x1.095, roll x1.360, yaw x1.283, the rows below them too: old full-deflection rate over new. NOT FLOWN.
//The limits are the aircraft's and unchanged.
    class FMC {
        class Sas {
            gate[]      = {};
            pitch[]     = {0.01137, 0.0000, 0.0001532, 0.00};
            roll[]      = {0.004025, 0.0000, 0.0000829, 0.00};
            yaw[]       = {0.02872, 0.004808, 0.002432, 0.002523};
        };
        class AttitudeHold {
            gate[]      = {};
            subModes[]  = {"pos", "vel", "att"};
            posPitch[]  = {0.1685, 0.007879, 0.1356, 0.1};     //position / velocity hold
            posRoll[]   = {0.06627, 0.008521, 0.1089, 0.1};
            attPitch[]  = {0.4048, 0.01094, 0.197, 0.1};
            attRoll[]   = {0.09474, 0.003551, 0.04261, 0.1};
        };
        class AltitudeHold {
            gate[]      = {};
            rad[]       = {0.015, 0.00003, 0.0015, 0.05};
            bar[]       = {0.015, 0.00003, 0.0015, 0.05};
        };
        class HeadingHold {
            gate[]      = {};
            subModes[]  = {"hdg", "yaw", "trn"};
            hdg[]       = {0.4145, 0.1105, 0.02762, 0.1};
            //Turn coordination. Error is lateral g and the output is clamped to the hold's
            //authority (0.1), so size these against that rather than the +-1 gauge.
            trn[]       = {1.382, 0.3315, 1.658, 0.1};
        };
    };

    //Rate command, auto pedal and auto taxi: the AH-64D's rows scaled by its hover control power over
    //the Tiger's (deg/s2 per unit, Core's rig): pitch x1.44, roll x0.96, yaw x0.57; then roll x0.9954
    //(rollLiftCoef 0.0860 -> 0.0864), for the 120 deg/s pitch rate pitch x0.6690 and roll x0.9942, and
    //for the new tail pitch x1.0071 and roll x1.0046, as the SAS above.
    //What the keys and the mouse ask, {tap, held} deg/s: the AH-64D's, in line with it on every axis, the
    //author's, 2026-12-26. The pedals' is under the 60 the stop gives in the hover. NOT FLOWN
    rateCommandPitch[]    = {15, 30};
    rateCommandRoll[]     = {15, 53};
    rateCommandYaw[]      = {15, 34};
    autoPedalTaxiRate     = 20;       //deg/s a held pedal asks on the wheels
    //Keyboard rate command: control per deg/s of rate error
    pidRateCommandPitch[] = {0.03187, 0.1594, 0.0003187, 1.0};
    pidRateCommandRoll[]  = {0.01947, 0.09737, 0.0001947, 1.0};
    pidRateCommandYaw[]   = {0.0585, 0.1462, 0.000585, 1.0};
    //Auto-pedal - the pilot's feet: the hover and nose-to-tail limit is the whole pedal (the hover
    //alone takes 0.53 right). Forward flight's limit is 0.50, as the AH-64D's (line 52) and UH-60's
    //(line 167) helisim_flightControls.hpp. Aero's third value is pedal per deg/s of yaw rate on the rigid body.
    pidAutoPedalHdg[]   = {0.02926, 0.00585, 0.02926, 1.00};
    pidAutoPedalNtt[]   = {0.08776, 0.0234, 0.02926, 1.00};
    pidAutoPedalAero[]  = {1.755, 5.85, 0.02193, 0.50};
    //Keyboard auto taxi: cyclic per kt of taxi speed error
    pidAutoTaxi[]       = {0.05465, 0.01093, 0.0000, 0.15};
    //Its roll, rolling on the wheels: cyclic per deg/s of roll rate, the limit the most cyclic
    pidAutoTaxiRoll[]   = {0.0000, 0.1298, 0.0000, 0.30};
