/////////////////////////////////////////////////////////////////////////////////////////////
// Engine ////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////
    // Engines - the gas turbine model  /////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////
    //numEngines is declared at the top of bmkhs_ec665_config.hpp, beside useSystems - it is
    //the airframe's count, not an engine's property. No hitpoints here, so it IS the count.
    class Engines {
        class Engine01 {
            name            = "eng01";
            damageRole      = "engines";
            damageRoleIndex = 0;

            //Whole-assembly properties - not owned by any one section.
            engineType  = "turboShaftEngine";   //dispatches to bmkhs_fnc_turboShaftEngine
            designRpm   = 8000;                 //100% Np, the shaft reference
            npFly       = 1.00;                 //governed Np in FLY, as a fraction of designRpm
            maxFuelFlow = 0.033;                //kg/s per unit of fuel - the gauge boundary
            powerKw     = 957;                  //100% torque, 1143 Nm at 8000 rpm - the torque reference, refTq

            //Hard shutdowns - both CUT FUEL rather than restricting it.
            maxNg = 1.10;                       //mechanical fly weights
            maxNp = 1.175;                      //engine overspeed

            //Engine Limits
            oilPsiLimits[] = {0.203, 1.015};
            ngMin          = 0.63;
            ngLimits[]     = {{1.022, 12, 10}, {1.051, 0, 20}};
            npLimits[]     = {{1.057, 30, 10}, {1.121, 0, 20}};
            tqLimits[]     = {{0.94, 300, 5}, {1.006, 0, 10}};
            tgtLimits[]    = {{894, 300, 1000}, {928, 0, 2000}};
            tqLimitsSe[]   = {{0.94, 1800, 10}, {1.006, 150, 2}, {1.085, 30, 2}, {1.339, 0, 4}};
            tgtLimitsSe[]  = {{894, 1800, 1000}, {928, 150, 0}, {962, 30, 0}, {1036, 0, 2000}};

            //Compressor - stations 2 -> 3.
            class Compressor {
                pressureRatio = 13.0;    //at Ng 1.0
                massFlow      = 3.2;     //kg/s at Ng 1.0, standard day
                inletDiameter = 0.396;   //m - for inlet losses, not yet modelled
                ramRecovery   = 1.0;     //share of the ram pressure rise the inlet keeps

                //Spooling down only - an unfired compressor is pure load, and that stops it.
                compDrag      = 3.4;     //as compDrag * ng^2
                compDragFloor = 0.10;    //finishes the stop - ng^2 alone only asymptotes

                //Airflow trim by FAT, {FAT, multiplier} - dials the engine onto its charts.
                airflowTable[] = {
                     {-40, 1.0230}
                    ,{-30, 0.9700}
                    ,{-20, 0.9170}
                    ,{-10, 0.9770}
                    ,{  0, 1.0377}
                    ,{ 10, 1.0126}
                    ,{ 15, 1.0000}
                    ,{ 20, 1.0567}
                    ,{ 30, 1.1028}
                    ,{ 40, 1.1488}
                };

                //Compressor map - the MTR390's own, replacing Core's T700-701C default.
                //Smoothed by compressor_map.py --smooth (Core 1.6.1.0): no step, no kink - a step made the
                //governor cycle the torque at low frame rates.
                compressorMap[] = {
                    {0.0000, 0.0769, 0.0000, 0.544, 0.0000}
                    ,{0.0500, 0.0777, 0.0116, 0.544, 0.0037}
                    ,{0.1000, 0.0804, 0.0329, 0.544, 0.0158}
                    ,{0.1500, 0.0849, 0.0604, 0.544, 0.0348}
                    ,{0.2000, 0.0914, 0.0930, 0.544, 0.0610}
                    ,{0.2500, 0.1003, 0.1300, 0.544, 0.0938}
                    ,{0.3000, 0.1120, 0.1709, 0.544, 0.1326}
                    ,{0.3500, 0.1271, 0.2153, 0.544, 0.1770}
                    ,{0.4000, 0.1460, 0.2631, 0.544, 0.2261}
                    ,{0.4500, 0.1697, 0.3139, 0.544, 0.2792}
                    ,{0.5000, 0.1992, 0.3676, 0.544, 0.3357}
                    ,{0.5500, 0.2357, 0.4241, 0.544, 0.3949}
                    ,{0.6000, 0.2805, 0.4833, 0.544, 0.4564}
                    ,{0.6173, 0.2984, 0.5043, 0.544, 0.4781}
                    ,{0.6768, 0.3694, 0.5891, 0.595, 0.4779}
                    ,{0.7546, 0.4911, 0.7130, 0.642, 0.4882}
                    ,{0.7596, 0.5008, 0.7213, 0.644, 0.4896}
                    ,{0.7646, 0.5108, 0.7293, 0.646, 0.4918}
                    ,{0.7696, 0.5212, 0.7373, 0.647, 0.4944}
                    ,{0.7746, 0.5320, 0.7453, 0.649, 0.4973}
                    ,{0.7796, 0.5432, 0.7533, 0.651, 0.5005}
                    ,{0.7846, 0.5548, 0.7616, 0.652, 0.5037}
                    ,{0.7896, 0.5668, 0.7701, 0.654, 0.5068}
                    ,{0.7946, 0.5792, 0.7790, 0.655, 0.5096}
                    ,{0.7996, 0.5920, 0.7883, 0.656, 0.5119}
                    ,{0.8046, 0.6052, 0.7982, 0.657, 0.5136}
                    ,{0.8096, 0.6189, 0.8087, 0.657, 0.5146}
                    ,{0.8125, 0.6270, 0.8152, 0.657, 0.5148}
                    ,{0.8196, 0.6478, 0.8318, 0.657, 0.5147}
                    ,{0.8246, 0.6634, 0.8441, 0.656, 0.5146}
                    ,{0.8296, 0.6796, 0.8567, 0.656, 0.5144}
                    ,{0.8346, 0.6965, 0.8697, 0.655, 0.5142}
                    ,{0.8396, 0.7139, 0.8829, 0.654, 0.5139}
                    ,{0.8446, 0.7319, 0.8962, 0.654, 0.5137}
                    ,{0.8496, 0.7503, 0.9097, 0.653, 0.5134}
                    ,{0.8546, 0.7691, 0.9233, 0.652, 0.5131}
                    ,{0.8596, 0.7883, 0.9368, 0.651, 0.5129}
                    ,{0.8646, 0.8078, 0.9502, 0.651, 0.5126}
                    ,{0.8696, 0.8275, 0.9635, 0.650, 0.5124}
                    ,{0.8746, 0.8474, 0.9766, 0.650, 0.5123}
                    ,{0.8790, 0.8651, 0.9879, 0.650, 0.5122}
                    ,{0.8846, 0.8888, 1.0019, 0.650, 0.5122}
                    ,{0.8896, 0.9110, 1.0139, 0.651, 0.5122}
                    ,{0.8957, 0.9383, 1.0280, 0.651, 0.5124}
                    ,{0.8996, 0.9554, 1.0365, 0.651, 0.5126}
                    ,{0.9046, 0.9773, 1.0470, 0.652, 0.5130}
                    ,{0.9096, 0.9993, 1.0567, 0.653, 0.5135}
                    ,{0.9133, 1.0155, 1.0635, 0.653, 0.5139}
                    ,{0.9196, 1.0431, 1.0740, 0.654, 0.5148}
                    ,{0.9246, 1.0650, 1.0813, 0.654, 0.5158}
                    ,{0.9296, 1.0870, 1.0878, 0.654, 0.5169}
                    ,{0.9346, 1.1089, 1.0932, 0.655, 0.5181}
                    ,{0.9392, 1.1291, 1.0973, 0.655, 0.5195}
                    ,{0.9446, 1.1528, 1.1015, 0.656, 0.5211}
                    ,{0.9500, 1.1766, 1.1057, 0.656, 0.5228}
                    ,{0.9546, 1.1968, 1.1093, 0.656, 0.5242}
                    ,{0.9596, 1.2188, 1.1132, 0.657, 0.5257}
                    ,{0.9646, 1.2407, 1.1171, 0.657, 0.5273}
                    ,{0.9696, 1.2626, 1.1210, 0.657, 0.5288}
                    ,{0.9746, 1.2845, 1.1249, 0.658, 0.5303}
                    ,{0.9796, 1.3065, 1.1288, 0.658, 0.5319}
                    ,{0.9846, 1.3284, 1.1328, 0.658, 0.5334}
                    ,{0.9896, 1.3503, 1.1367, 0.658, 0.5350}
                    ,{0.9946, 1.3722, 1.1406, 0.659, 0.5365}
                    ,{1.0000, 1.3959, 1.1448, 0.659, 0.5382}
                };

                //Start thresholds - discrete events the model branches on.
                lightOffNg = 0.15;       //fuel introduced
                selfSustNg = 0.52;       //starter cuts out
                //Where the start fuel ramp reaches full and residual heat has faded. Raise it
                //to hold fuel lean longer and peak cooler.
                idleNg     = 0.679;

                //Ng limiter - ngLimitMax min (ngLimitBase + ngLimitSlope * FAT).
                ngLimitMax   = 1.022;
                ngLimitBase  = 1.01436;
                ngLimitSlope = 0.0019091;
            };

            //Combustor - stations 3 -> 4.
            class Combustor {
                fuelLhv             = 43000;    //kJ/kg - JP-8
                combustorEfficiency = 0.99;

                maxTgt      = 1036;      //deg C - TGT limiter, twin engine
                maxTgtSe    = 1036;      //deg C - TGT limiter, single engine
                startTgt    = 750;       //deg C - the transient START limit, not the peak
                startMinTgt = 80;        //deg C - below this before the power lever is moved

                //How violently an un-purged engine runs away, latched from TGT at the lever.
                residualHeatGain = 0.003;
            };

            //Compressor turbine - stations 4 -> 4.5. Drives the compressor, steps Ng; TGT is read here.
            class CompressorTurbine {
                turbineEfficiency = 0.88;
                spoolInertia      = 5.0; //how fast Ng answers a torque change
            };

            //The free turbine - stations 4.5 -> 5. Np is state with its own torque balance.
            class PowerTurbine {
                ptEfficiency  = 0.88;    //isentropic efficiency
                ptInertia     = 0.60;    //the free turbine's own inertia
                ptDrag        = 0.06;    //drag on a released turbine, as ptDrag * np^2
                ptDragFloor   = 0.05;    //finishes the stop - windmilling only
            };

            //The ECU - what it schedules, and the ceilings it will not pass.
            class Governor {
                //Minimum fuel the power lever schedules.
                fuelIdle = 0.542;        //settles Ng at 0.679
                fuelFly  = 3.136;        //WIDE OPEN - the governor cuts back from here

                //Fuel metered at light-off as a fraction of idle fuel. Sets the start PEAK.
                startFuelBase = 0.0;     //keeps the start under startTgt 750 C in every Core environment, lever to IDLE at once (rig worst 721 C, Central Asia Summer; 642 C standard day), 52% at ~27 s

                ffwdGain = 1.00;         //collective anticipation - the load demand spindle

                leverTravelTime = 15.0;   //seconds, idle to fly - the fuel ramp, Np and the lever animation
                loadShareGain   = 8.0;   //how hard an engine below its matched partners trims up to them

                //Np governor, {kp, ki, kd, limit}.
                pid[] = {80.0000, 40.0000, 0.0000, 3.0000};

                gate[] = {};             //nothing gates it - no systems modelled here
            };

            //Air turbine or electric, and what it needs available before the spool turns.
            //No systems are modelled here, so nothing gates it.
            class Starter {
                type   = "pneumatic";
                torque    = 0.45;               //maximum, on the spool, normalised - then power-limited
                motoringNg = 0.25;              //starter alone, no fuel
                gate[] = {};
            };
        };
        class Engine02 : Engine01 {
            name            = "eng02";
            damageRoleIndex = 1;
        };
    };
