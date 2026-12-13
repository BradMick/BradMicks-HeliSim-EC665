/////////////////////////////////////////////////////////////////////////////////////////////
// Rotors - Simple //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//A rotor is a hub at a position turning blades of a given size, so its geometry, its blade
//and what it does with the controls are defined together here. Core reads numSimpleRotors
//and loops; nothing downstream indexes by rotor NUMBER.
//
//The simple model works four fixed blade positions and scales by blade count, so the lift
//and drag tables carry what the rotor does rather than deriving it per blade element.
//
//  type         - "main" or "tail". What the rotor IS, so Core never assumes rotor 0 is
//                 the main one.
//  direction    - "ccw" or "cw", seen from above.
//  numBlades    - the four modelled positions are scaled to this.
//  pivot[]      - hub position, {lateral, longitudinal, vertical} in m,
//                 right-positive / nose-positive / up-positive
//  rotation[]   - disc orientation, {pitch, roll, yaw} in deg
//  mastLength   - m along the disc's own up axis, from pivot to hub
//  gearRatio    - rotor to engine shaft; shared with the transmission model
//  torqueTau    - s, torque filter time constant
//  damageRole   - the hitpoint role that destroys this rotor. A rotor that declares none
//                 cannot be destroyed.
//
//  BLADE
//  bladeRadius  - m
//  bladeChord   - m
//  bladeMass    - kg, one blade
//
//  DISC TILT - min / mid / max in deg, interpolated from the centred stick. A rotor whose
//  disc does not tilt declares zeroes.
//
//  coneAngle    - deg at full collective. Coning lifts the tips, so the thrust position
//                 moves inboard and the disc carries a vertical arm.
//  rollLiftCoef / pitchLiftCoef - the cyclic lift coefficient, independent of the
//                 collective's. This is what makes the fore/aft and left/right blades carry
//                 different lift, so the pitch and roll moments come out of real forces at
//                 real positions rather than being applied as a torque.
//  gndEffValue  - thrust multiplier on the deck, fading to 1.0 by one rotor diameter up.
//                 A rotor that does not sit in ground effect declares 1.0.
//  reacTqScalar - scales the tangential blade drag that produces the yaw reaction. The same
//                 drag drives the transmission, which this does not touch.
//
//  liftCoefTable / dragCoefTable - rows are the control axis that loads this rotor
//  (collective for a main, pedal for a tail), columns are the airspeeds in the header row,
//  kt. The drag table carries induced and profile together, and its airspeed columns carry
//  how they vary with speed - that is what the transmission feels.

    numSimpleRotors = 2;
    //Rotor limits, Nr - {normal low, normal high, high rotor, maximum}; below and above normal is transient.
    nrLimits[] = {0.937, 1.060, 1.079, 1.102};
    cyclicFade[] = {0.5, 0.20, 0.30};    //the AH-64D's: half authority at or below 0.20 collective
    fitGrossMass = 4923;                 //kg, the rotor tables' fit weight
    class SimpleRotors {
        class SimpleRotor01 {
            type             = "main";
            direction        = "cw";
            damageRole       = "mainRotor";
            numBlades        = 4;
            pivot[]          = {-0.012, 1.525, 1.271}; //hub kept at {0, 1.56, 1.93} with the mast tilted
            rotation[]       = {-3.00, 1.00, 0.00};   //mast 3 deg forward and 1 deg right, the pack author's figures
            mastLength       = 0.66;      //m
            gearRatio        = 25.397;
            torqueTau        = 0.10;      //s

            bladeRadius      = 6.500;     //m
            bladeChord       = 0.520;     //m, Eurocopter paper p. 67-2
            bladeMass        = 72.108;    //kg

            pitchFlapMin     = -10.0;     //deg
            pitchFlapMid     =   0.0;
            pitchFlapMax     =  20.0;
            rollFlapMin      = -10.5;
            rollFlapMid      =   0.0;
            rollFlapMax      =   7.0;

            coneAngle        = 6.74;  //deg at full collective, from the blade's Lock number
            rollLiftCoef     = 0.0865;
            pitchLiftCoef    = 0.0840;
            gndEffValue      = 1.225;
            reacTqScalar     = 1.00;
            autoTorque       = 0.4064;  //per fpm of descent

            //Core's python/dev/sidefit.py: the target sideslip and hover bank
            sideForceCorrection[] = {
                {  0,  0.0193},
                {41.2,  0.0400},
                { 70,  0.0482},
                { 88,  0.0490},
                {120.8,  0.0462},
                {138.2,  0.0495}
            };
            //Airfoil-style collective shape: lift rises in a straight line to its peak at 0.85, then
            //falls off; drag bends up through the hover points and climbs past the peak. Sea level,
            //15 C, OGE: 4,923 kg 0.600 / 66.9%, 6,000 kg 0.754 / 86.6%, 6,650 kg 0.848 / 99.2%. Each
            //airspeed column scales that shape so 4,923 kg flies the standard power curve (max
            //endurance 70 kt 43.3%, max range 129 kt). Generated by Core's python/dev/rotortables.py
            //--bc 0 0 0 --cg 0 1.625 0.224 --hover 4923:66.9 6000:86.6 6650:99.2 --me 70:43.3 --mr 129,
            //on the front drag its --cruise-pitch -3 run solved (the mast tilt). Fit record: python/dev/fits/ec665.txt.
            liftCoefTable[] = {
                        {"A/S", 0, 10.3, 20.59, 30.89, 41.17, 51.47, 61.76, 70, 71.63, 79.83, 88.04, 96.22, 104.42, 112.61, 120.81, 128.99, 138.21, 147.42, 180}
                        ,{0.000, 0.0325, 0.0347, 0.0383, 0.0425, 0.0464, 0.0482, 0.0504, 0.0515, 0.0518, 0.0538, 0.0545, 0.0543, 0.0536, 0.0513, 0.0487, 0.0446, 0.0392, 0.0356, 0.0227}
                        ,{0.850, 0.3069, 0.3275, 0.3617, 0.4010, 0.4378, 0.4543, 0.4755, 0.4860, 0.4890, 0.5077, 0.5141, 0.5119, 0.5053, 0.4841, 0.4596, 0.4203, 0.3699, 0.3357, 0.2145}
                        ,{0.900, 0.2937, 0.3134, 0.3461, 0.3838, 0.4190, 0.4347, 0.4550, 0.4651, 0.4679, 0.4859, 0.4919, 0.4899, 0.4836, 0.4632, 0.4398, 0.4022, 0.3540, 0.3212, 0.2052}
                        ,{0.950, 0.2710, 0.2892, 0.3194, 0.3541, 0.3866, 0.4011, 0.4199, 0.4291, 0.4318, 0.4483, 0.4539, 0.4520, 0.4462, 0.4274, 0.4058, 0.3711, 0.3267, 0.2964, 0.1894}
                        ,{1.000, 0.2351, 0.2509, 0.2770, 0.3072, 0.3353, 0.3480, 0.3642, 0.3722, 0.3745, 0.3889, 0.3938, 0.3921, 0.3871, 0.3708, 0.3520, 0.3220, 0.2834, 0.2571, 0.1643}
                        };
            dragCoefTable[] = {
                        {"A/S", 0, 10.3, 20.59, 30.89, 41.17, 51.47, 61.76, 70, 71.63, 79.83, 88.04, 96.22, 104.42, 112.61, 120.81, 128.99, 138.21, 147.42, 180}
                        ,{0.000, 0.0067, 0.0033, 0.0016, 0.0011, 0.0005, 0.0003, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002}
                        ,{0.600, 0.0350, 0.0346, 0.0339, 0.0334, 0.0332, 0.0332, 0.0332, 0.0332, 0.0332, 0.0332, 0.0332, 0.0332, 0.0332, 0.0332, 0.0332, 0.0332, 0.0341, 0.0350, 0.0350}
                        ,{0.754, 0.0459, 0.0454, 0.0445, 0.0439, 0.0436, 0.0436, 0.0436, 0.0436, 0.0436, 0.0436, 0.0436, 0.0436, 0.0436, 0.0436, 0.0436, 0.0436, 0.0447, 0.0459, 0.0459}
                        ,{0.850, 0.0531, 0.0525, 0.0515, 0.0507, 0.0504, 0.0504, 0.0504, 0.0504, 0.0504, 0.0504, 0.0504, 0.0504, 0.0504, 0.0504, 0.0504, 0.0504, 0.0517, 0.0531, 0.0531}
                        ,{0.900, 0.0690, 0.0682, 0.0670, 0.0659, 0.0655, 0.0655, 0.0655, 0.0655, 0.0655, 0.0655, 0.0655, 0.0655, 0.0655, 0.0655, 0.0655, 0.0655, 0.0673, 0.0690, 0.0690}
                        ,{0.950, 0.0955, 0.0944, 0.0927, 0.0913, 0.0908, 0.0908, 0.0908, 0.0908, 0.0908, 0.0908, 0.0908, 0.0908, 0.0908, 0.0908, 0.0908, 0.0908, 0.0931, 0.0955, 0.0955}
                        ,{1.000, 0.1380, 0.1364, 0.1339, 0.1319, 0.1311, 0.1311, 0.1311, 0.1311, 0.1311, 0.1311, 0.1311, 0.1311, 0.1311, 0.1311, 0.1311, 0.1311, 0.1345, 0.1380, 0.1380}
                        };
        };

        class SimpleRotor02 {
            type             = "tail";
            direction        = "cw";
            damageRole       = "tailRotor";
            numBlades        = 3;
            pivot[]          = {0.002, -6.528, 1.225}; //hub kept at {0.56, -6.577, 1.225} with the disc canted
            rotation[]       = {-5.00, -90.00,  0.000}; //canted 5 deg, thrust leaning forward: the pack author's figure
            mastLength       = -0.56;     //m
            gearRatio        = 5.277;
            torqueTau        = 0.10;      //s

            bladeRadius      = 1.350;     //m
            bladeChord       = 0.180;     //m
            bladeMass        = 5.131;     //kg

            //The tail disc does not tilt - pedal changes its pitch, not its plane.
            pitchFlapMin     = 0.0;
            pitchFlapMid     = 0.0;
            pitchFlapMax     = 0.0;
            rollFlapMin      = 0.0;
            rollFlapMid      = 0.0;
            rollFlapMax      = 0.0;

            coneAngle        = 0.0;
            rollLiftCoef     = 0.0;
            pitchLiftCoef    = 0.0;
            gndEffValue      = 1.0;
            reacTqScalar     = 1.00;
            autoTorque       = 0.0;

            //Pedal through controlMap is the table key: the map is the feel (the H-60's), the
            //three rows are left / mid / right. Rows from Core's python/dev/tailfit.py: each column
            //keeps the thrust its trim needs at the target pedal, with 59 kNm of yaw per inch about
            //it. The main rotor turns clockwise, so right pedal carries the torque.
            controlMap[] = {
                {-1.00, -1.0000},
                {-0.75, -0.8875},
                {-0.50, -0.6250},
                {-0.25, -0.2700},
                { 0.00,  0.0000},
                { 0.25,  0.3900},
                { 0.50,  0.7000},
                { 0.75,  0.8900},
                { 1.00,  1.0000}
            };
            liftCoefTable[] = {
                         {"A/S",      0,   20.6,   41.2,     70,     88,   96.2,  120.8,    129,  138.2}
                        ,{-1.00,-0.3684,-0.2256,-0.3293,-0.4078,-0.3184,-0.3461,-0.4996,-0.6589,-0.5327}
                        ,{ 0.00, 0.1394, 0.1956, 0.3938, 0.3165, 0.2909, 0.3462, 0.5350, 0.6582, 0.9748}
                        ,{ 1.00, 0.6472, 0.6167, 1.1168, 1.0409, 0.9001, 1.0386, 1.5696, 1.9754, 2.4824}
                        };
            dragCoefTable[] = {
                         {"A/S",      0,   20.6,   41.2,     70,     88,   96.2,  120.8,    129,  138.2}
                        ,{-1.00, 0.0240, 0.0248, 0.0235, 0.0244, 0.0257, 0.0251, 0.0245, 0.0217, 0.0233}
                        ,{ 0.00, 0.0414, 0.0449, 0.0599, 0.0512, 0.0482, 0.0518, 0.0634, 0.0706, 0.0897}
                        ,{ 1.00, 0.0897, 0.0812, 0.1174, 0.1043, 0.0907, 0.0991, 0.1302, 0.1548, 0.1838}
                        };
        };
    };
