//EC665 Tiger HeliSim configuration. Core reads this class.

class BMKHS_HeliSim {
    //No systems modelled: no electrical, APU, hydraulics or drivetrain components. The only
    //cockpit controls are the parking brake and tail wheel lock the wheels name. The aircraft
    //starts cold and wakes on the first collective input.
    useSystems = 0;

    //Core's rigid body flies the aircraft: inertia in helisim_mass.hpp, wheels in helisim_wheels.hpp.
    useCoreRigidBody = 1;

    //How many engines. No hitpoints are declared, so this is where the count comes from.
    numEngines = 2;

    #include "bmkhs_config\helisim_airfoils.hpp"
    #include "bmkhs_config\helisim_controls.hpp"
    #include "bmkhs_config\helisim_engine.hpp"
    #include "bmkhs_config\helisim_flightControls.hpp"
    #include "bmkhs_config\helisim_fuel.hpp"
    #include "bmkhs_config\helisim_fuselage.hpp"
    #include "bmkhs_config\helisim_mass.hpp"
    #include "bmkhs_config\helisim_misc.hpp"
    #include "bmkhs_config\helisim_rotor.hpp"
    #include "bmkhs_config\helisim_simpleRotor.hpp"
    #include "bmkhs_config\helisim_wheels.hpp"
    #include "bmkhs_config\helisim_wings.hpp"
};
