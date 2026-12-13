#define R recompile = 1

class CfgFunctions
{
    class bmkhs_ec665_helisim_project
    {
        tag = "bmkhs_ec665_helisim";
        //The bridge to HeliSim
        class functions {
            file = "\bmkhs_ec665_helisim\functions";
            class setup    {R;};
            class perFrame {R;};
        };
        //The Tiger's own
        class custom {
            file = "\bmkhs_ec665_helisim\functions\custom";
            class updateTrimBall {R;};
        };
    };
};
