/* ----------------------------------------------------------------------------
Function: bmkhs_ec665_helisim_fnc_updateTrimBall

Description:
    The HMD trim ball from HeliSim's bmkhs_aero_beta_g, on each crew member's own machine,
    pilot and gunner alike - the AH-64D's fza_fnc_avionicsSlipIndicator.

Parameters:
    _heli - The helicopter [Object]

Returns:
    Nothing
---------------------------------------------------------------------------- */
params ["_heli"];

if (!(player in _heli)) exitWith {};

//Display sign only - bmkhs_aero_beta_g is + with the specific force to the right.
//On Core's rigid body the ball is a pendulum at every speed: it sits to the low side.
//On Arma's physics it is a pendulum below 10 kt and a correction cue above 30 kt.
private _spdKt = (vectorMagnitude velocity _heli) * 1.94384;
private _w     = ((_spdKt - 10.0) / 20.0) min 1.0 max 0.0;
private _rigidBody = _heli getVariable "bmkhs_useCoreRigidBody";
//Not until Core has configured this machine's copy - a guess turns the ball about at speed
if (isNil "_rigidBody") exitWith {};
if (_rigidBody) then { _w = 0.0 };
private _beta_g = _heli getVariable "bmkhs_aero_beta_g";
private _beta_g_display = _beta_g * (-1.0 + (2.0 * _w));

//Full deflection at +-0.15 g lateral: -1 the left end, +1 the right (config\custom\hmdTrimBall.hpp)
private _fullScaleG = 0.15;
_heli setUserMFDValue [0, [_beta_g_display / _fullScaleG, -1.0, 1.0] call BIS_fnc_clamp];
