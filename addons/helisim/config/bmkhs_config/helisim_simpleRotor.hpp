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
            pivot[]          = {0.00, 1.525, 1.271};  //hub kept at {0, 1.56, 1.93} with the mast tilted
            rotation[]       = {-3.00, 0.00, 0.00};   //mast 3 deg forward, the pack author's figure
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
            rollLiftCoef     = 0.0869;
            pitchLiftCoef    = 0.0846;
            gndEffValue      = 1.225;
            reacTqScalar     = 1.00;
            autoTorque       = 0.4064;  //per fpm of descent

            //Core's python/dev/sidefit.py: the target sideslip and hover bank
            sideForceCorrection[] = {
                {  0,  0.0314},
                {41.2,  0.0540},
                { 70,  0.0653},
                { 88,  0.0680},
                {120.8,  0.0711},
                {138.2,  0.0796}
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
                        ,{0.000, 0.0325, 0.0347, 0.0384, 0.0427, 0.0469, 0.0490, 0.0517, 0.0531, 0.0535, 0.0556, 0.0561, 0.0553, 0.0540, 0.0510, 0.0478, 0.0436, 0.0380, 0.0345, 0.0221}
                        ,{0.850, 0.3068, 0.3275, 0.3622, 0.4025, 0.4421, 0.4620, 0.4874, 0.5011, 0.5045, 0.5243, 0.5292, 0.5220, 0.5094, 0.4815, 0.4507, 0.4114, 0.3582, 0.3251, 0.2083}
                        ,{0.900, 0.2936, 0.3134, 0.3467, 0.3852, 0.4231, 0.4421, 0.4665, 0.4796, 0.4828, 0.5018, 0.5065, 0.4996, 0.4875, 0.4608, 0.4313, 0.3937, 0.3428, 0.3111, 0.1994}
                        ,{0.950, 0.2709, 0.2892, 0.3199, 0.3554, 0.3904, 0.4079, 0.4304, 0.4425, 0.4455, 0.4630, 0.4673, 0.4610, 0.4498, 0.4251, 0.3980, 0.3633, 0.3163, 0.2871, 0.1839}
                        ,{1.000, 0.2350, 0.2509, 0.2775, 0.3083, 0.3386, 0.3539, 0.3734, 0.3839, 0.3865, 0.4016, 0.4054, 0.3999, 0.3902, 0.3688, 0.3452, 0.3151, 0.2743, 0.2490, 0.1596}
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
            pivot[]          = {0.00, -6.577, 1.225};
            rotation[]       = {0.00, -90.00,  0.000};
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
                        ,{-1.00,-0.3647,-0.2170,-0.3085,-0.4007,-0.3352,-0.3408,-0.5397,-0.5683,-0.5044}
                        ,{ 0.00, 0.1382, 0.1827, 0.3314, 0.2090, 0.1307, 0.1299, 0.1730, 0.1942, 0.3113}
                        ,{ 1.00, 0.6410, 0.5824, 0.9714, 0.8186, 0.5967, 0.6007, 0.8856, 0.9567, 1.1271}
                        };
            dragCoefTable[] = {
                         {"A/S",      0,   20.6,   41.2,     70,     88,   96.2,  120.8,    129,  138.2}
                        ,{-1.00, 0.0241, 0.0252, 0.0245, 0.0246, 0.0253, 0.0254, 0.0241, 0.0241, 0.0245}
                        ,{ 0.00, 0.0413, 0.0438, 0.0548, 0.0432, 0.0369, 0.0367, 0.0390, 0.0399, 0.0476}
                        ,{ 1.00, 0.0891, 0.0782, 0.1058, 0.0880, 0.0695, 0.0690, 0.0855, 0.0891, 0.0988}
                        };
        };
    };
