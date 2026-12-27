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
            //The cyclic's lift, stick by airspeed: full stick turns it 44 deg/s in pitch and 78 in roll, SAS off, the same at every speed, the AH-64D's - ratefit.py. NOT FLOWN
            pitchLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.0715, 0.0724, 0.0707, 0.0663, 0.0688, 0.0726, 0.0793, 0.0815, 0.0815}
            ,{ 0.00, 0.0715, 0.0724, 0.0707, 0.0663, 0.0688, 0.0726, 0.0793, 0.0815, 0.0815}
            ,{ 1.00, 0.0715, 0.0724, 0.0707, 0.0663, 0.0688, 0.0726, 0.0793, 0.0815, 0.0815}
            };
            rollLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.0435, 0.0444, 0.0463, 0.0539, 0.0613, 0.0654, 0.0730, 0.0761, 0.0761}
            ,{ 0.00, 0.0435, 0.0444, 0.0463, 0.0539, 0.0613, 0.0654, 0.0730, 0.0761, 0.0761}
            ,{ 1.00, 0.0435, 0.0444, 0.0463, 0.0539, 0.0613, 0.0654, 0.0730, 0.0761, 0.0761}
            };
            gndEffValue      = 1.316;   //1.225 on the wheels, the hub 3.75 m up
            reacTqScalar     = 1.00;
            autoTorque       = 0.4064;  //per fpm of descent

            //Core's python/dev/sidefit.py: the target sideslip and hover bank
            sideForceCorrection[] =
            {
             {    0, 0.01464}
            ,{ 41.2, 0.04065}
            ,{   70, 0.04859}
            ,{   88, 0.04997}
            ,{120.8, 0.04715}
            ,{138.2, 0.04985}
            };
            //Airfoil-style collective shape: lift rises in a straight line to its peak at 0.85, then
            //falls off; drag bends up through the hover points and climbs past the peak. Sea level,
            //15 C, OGE: 4,923 kg 0.599 / 66.9%, 6,000 kg 0.753 / 86.6%, 6,650 kg at the peak / 99.2%. Each
            //airspeed column scales that shape so 4,923 kg flies the standard power curve (max
            //endurance 70 kt 43.3%, max range 129 kt). Core's python/dev/rotortables.py from fits/ec665_targets.txt, to 138 kt; past it extrapolated, not fitted.
            //NOT FLOWN. Fit record: python/dev/fits/ec665.txt.
            liftCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    129,  138.2,    150,    160,    180}
            ,{0.000, 0.0325, 0.0345, 0.0377, 0.0412, 0.0447, 0.0464, 0.0481, 0.0491, 0.0507, 0.0508, 0.0503, 0.0489, 0.0467, 0.0444, 0.0400, 0.0344, 0.0297, 0.0202}
            ,{0.850, 0.3069, 0.3258, 0.3556, 0.3883, 0.4218, 0.4380, 0.4538, 0.4630, 0.4781, 0.4789, 0.4747, 0.4614, 0.4406, 0.4189, 0.3777, 0.3248, 0.2800, 0.1903}
            ,{0.900, 0.2937, 0.3118, 0.3403, 0.3716, 0.4037, 0.4191, 0.4343, 0.4431, 0.4576, 0.4583, 0.4542, 0.4416, 0.4217, 0.4009, 0.3614, 0.3108, 0.2679, 0.1822}
            ,{0.950, 0.2710, 0.2877, 0.3140, 0.3429, 0.3725, 0.3867, 0.4007, 0.4089, 0.4222, 0.4228, 0.4191, 0.4075, 0.3891, 0.3699, 0.3335, 0.2868, 0.2472, 0.1681}
            ,{1.000, 0.2351, 0.2495, 0.2724, 0.2975, 0.3231, 0.3355, 0.3476, 0.3547, 0.3663, 0.3668, 0.3636, 0.3535, 0.3375, 0.3209, 0.2893, 0.2488, 0.2145, 0.1458}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    129,  138.2,    150,    160,    180}
            ,{0.000, 0.0067, 0.0034, 0.0017, 0.0011, 0.0006, 0.0004, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002, 0.0002}
            ,{0.599, 0.0337, 0.0333, 0.0327, 0.0322, 0.0320, 0.0320, 0.0320, 0.0320, 0.0320, 0.0320, 0.0320, 0.0320, 0.0320, 0.0320, 0.0337, 0.0337, 0.0337, 0.0337}
            ,{0.753, 0.0441, 0.0436, 0.0428, 0.0422, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0418, 0.0441, 0.0441, 0.0441, 0.0441}
            ,{0.850, 0.0510, 0.0504, 0.0495, 0.0488, 0.0484, 0.0484, 0.0484, 0.0484, 0.0484, 0.0484, 0.0484, 0.0484, 0.0484, 0.0484, 0.0510, 0.0510, 0.0510, 0.0510}
            ,{0.900, 0.0663, 0.0655, 0.0644, 0.0634, 0.0629, 0.0629, 0.0629, 0.0629, 0.0629, 0.0629, 0.0629, 0.0629, 0.0629, 0.0629, 0.0663, 0.0663, 0.0663, 0.0663}
            ,{0.950, 0.0917, 0.0907, 0.0891, 0.0878, 0.0871, 0.0871, 0.0871, 0.0871, 0.0871, 0.0871, 0.0871, 0.0871, 0.0871, 0.0871, 0.0917, 0.0917, 0.0917, 0.0917}
            ,{1.000, 0.1325, 0.1310, 0.1287, 0.1268, 0.1259, 0.1259, 0.1259, 0.1259, 0.1259, 0.1259, 0.1259, 0.1259, 0.1259, 0.1259, 0.1325, 0.1325, 0.1325, 0.1325}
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
            gndEffValue      = 1.0;
            reacTqScalar     = 1.00;
            autoTorque       = 0.0;

            //Core's python/dev/tailfit.py, 4,923 kg, sea level, 15 C: an OGE hover at 6,000 kg sits on 0.80 right, 20% remaining, the author's. At 4,923 kg 0.58 right holds it, and the stop turns it 56 deg/s against the torque, SAS off. Level flight, ball centered:
            //0 at 90 kt, 0.25 right at 140. Zero pedal cancels the main rotor's torque on the ground, the
            //collective full down. The main rotor turns clockwise, so full right is the anchor and full left is on the line. NOT FLOWN.
            liftCoefTable[] =
            {
             {"A/S",       0,      10,      20,      30,      40,      50,      60,      70,      80,      90,     100,     110,     120,     130,     140}
            ,{-1.00, -0.4434, -0.4120, -0.4036, -0.4190, -0.4714, -0.4651, -0.5122, -0.5866, -0.6967, -0.8508, -1.0513, -1.3213, -1.6927, -2.1945, -3.1674}
            ,{ 0.00,  0.0746,  0.1049,  0.1126,  0.1100,  0.1920,  0.1739,  0.1610,  0.1561,  0.1531,  0.1663,  0.1828,  0.1829,  0.1604,  0.0853,  0.1182}
            ,{ 1.00,  0.5926,  0.6219,  0.6288,  0.6391,  0.8554,  0.8129,  0.8342,  0.8989,  1.0028,  1.1834,  1.4170,  1.6872,  2.0135,  2.3651,  3.4038}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140}
            ,{-1.00, 0.0319, 0.0367, 0.0333, 0.0339, 0.0347, 0.0346, 0.0330, 0.0312, 0.0287, 0.0293, 0.0298, 0.0320, 0.0325, 0.0356, 0.0360}
            ,{ 0.00, 0.0392, 0.0452, 0.0433, 0.0465, 0.0533, 0.0516, 0.0492, 0.0467, 0.0447, 0.0453, 0.0501, 0.0551, 0.0582, 0.0779, 0.0815}
            ,{ 1.00, 0.0855, 0.0841, 0.0816, 0.0805, 0.0975, 0.0932, 0.0932, 0.0957, 0.1003, 0.1095, 0.1231, 0.1385, 0.1570, 0.1791, 0.2255}
            };
        };
    };
