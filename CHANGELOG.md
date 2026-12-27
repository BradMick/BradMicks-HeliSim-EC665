# Changelog

## Unreleased

**Requires HeliSim Core 1.6.2.0.** Flown 2026-12-27.

- Handles as the AH-64D does: full stick turns it at 44 deg/s in pitch and 78 in roll, the same at every airspeed, the SAS off. Roll is about two thirds of what it was; pitch is a little less.
- A hover at 6,000 kg out of ground effect leaves 20% of the right pedal. At 4,923 kg it takes 0.58 right, and full right turns it at 56 deg/s against the torque. Neutral at 90 kt and a quarter right at 140, where it was three quarters.
- Held keys ask for the AH-64D's: 30 deg/s in pitch, 53 in roll and 34 on the pedals. The SAS, hold and auto pedal gains are resized to match.
- Ground effect goes by the rotor hub's height, as strong on the wheels as before.

## 1.3.1.0

**Requires HeliSim Core 1.6.1.0.** Flown 2026-12-23 on HeliSim Core 1.6.1.0.

- Pedals follow the main rotor's power: about half right pedal in the hover, neutral in level flight
  at 90 kt, then progressively more right. More power than level flight takes needs more right pedal.
- Centered pedals hold the nose straight on the ground with the collective down.
- Full right pedal is set for 60 deg/s in the hover. Full left is on the line through full right and
  center. The tail rotor's `controlMap[]` is out. Fit record: Core's `python/dev/fits/ec665.txt`.

## 1.3.0.0

**Requires HeliSim Core 1.6.1.0.** Flown 2026-12-13 on HeliSim Core 1.6.1.0.

- Flies on Core's rigid body: HeliSim moves the aircraft itself. Inertia is the AH-64A's (NASA
  TM 108863, table 1) scaled to the Tiger's mass and rotor diameter.
- Rolls on Core's wheels: two braked mains and a castoring tail wheel. BW-Mod's model keeps its
  own gear animation and ground contact, so a fast rolling landing can still damage the aircraft
  (Arma's ground contact, not HeliSim's).
- Parking brake and tail wheel lock, from either seat. Keyboard rate command and auto taxi.
- Main rotor mast tilted 3 deg forward and 1 deg right (`rotation[]` -3, 1, the pack author's
  figures). The pivot moves to {-0.012, 1.525, 1.271} so the hub stays at {0, 1.56, 1.93}. The fit
  trims 129 kt at the mast tilt, 3 deg nose low.
- Tail rotor canted 5 deg, thrust leaning forward (`rotation[]` -5, the pack author's figure). The
  pivot moves to {0.002, -6.528, 1.225} so the hub stays at {0.56, -6.577, 1.225}.
- Whole aircraft refit in Core's wind tunnel at 4,923 kg, sea level, 15 C, on the centre of mass
  and bounding centre read in game: main rotor tables, tail rotor rows, side force, cyclic
  coefficients for the full-stick rates, cone angle 6.74 deg, main blade chord 0.52 m, front
  fuselage drag at sea level (the rows above are stand-ins rising from it as the AH-64D's do:
  there is no Tiger altitude chart),
  torque reaction 1.00 on both rotors. Fit record: Core's `python/dev/fits/ec665.txt`.
- Tail fins toed trailing edge right, 7 deg on the left and 6 on the right, the stabilizer's ends
  turned with them (the pack author's figures, from a three-view drawing). The fin names now match
  their sides. fm.p3d changed to match, and its 31 animation frames (each an unmoved copy of the
  points, which Object Builder drew instead of them) removed.
- Both end fins on a flat-plate section of their own, `"Laminar Flat Plate"`: they are plates (the
  pack author). Lift to 8 deg from thin-airfoil theory and at 15 and 30 deg from NACA TN 3221's
  wall-corrected plate pressures, drag from the plate's normal force plus a laminar-start flat-plate
  skin friction. The stabilizer stays NACA 4418 at its 5 deg, the pack author's choice on the fit
  record's measurement: on the plate it trimmed 129 kt 4.7 deg nose low and was unstable in pitch at
  138 kt. The centre fin stays NACA 4418. Not in fm.p3d: the generator writes its own sections, so
  regenerating the wings puts them back. How it is made: Core's AIRCRAFT_GUIDE.md, "A section of
  your own".
- Stabilizer facing down, so its camber pushes the tail down at speed, and the centre fin facing
  left, as the config had them. fm.p3d drew both the other way; its faces reversed to match.
- Horizontal stabilizer in 0.4 of the free stream's dynamic pressure (`dynPressureRatio`), the pack
  author's choice, where it gave the AH-64D's pitch stiffness at speed. At full dynamic pressure the
  4418 took the pitch authority away in forward flight. No Tiger source. Not in fm.p3d: the
  generator does not write it, so regenerating the wings drops it.
- The 1 deg mast tilt, the tail rotor cant, the fin toe, the stabilizer's dynamic pressure and the
  plate end fins came after the first refit. The whole aircraft is refit on them from step 1, and
  the figures below are from it.
- Stability augmentation and holds rescaled for the new control power; auto pedal reworked for
  the rigid body.
- Core 1.6 config: rotor table airspeeds in kt, `autoTorque` per fpm; the auto attitude rows and
  `casualModeCom` removed (Core no longer reads them).
- HMD trim ball, pilot and gunner: BW-Mod's helmet display ball showed bank; it now shows
  HeliSim's ball (`bmkhs_aero_beta_g`), full scale at 0.15 g as the AH-64D's and UH-60's, set on
  each crew member's own machine as on the AH-64D. BW-Mod's display drew it on the high side, so
  the override swaps its ends. Flown 2026-12-13: in the pilot's seat "ball reads correct now", in the
  gunner's "fine".
- Engine compressor map smoothed, with Core 1.6.1.0's `compressor_map.py --smooth`. Four rows the
  1.2.1.0 rebuild kept, which Core's generator drops, made a step just below MCP: torque jumped
  about 25% for 0.4% Ng, collective 0.64-0.84 held Ng on it, and below 25 fps the governor cycled
  the torque at 2 Hz - the hitch at some collective positions (in Core's rig 0.10-0.83 peak to
  peak at 22-15 fps). Smoothed, a held collective's torque holds still at 20 and 15 fps. On the
  airflow trim the map was fitted on, the ratings land within 1 point of N1 and 9 C of T45 of the
  book. Max torque at sea level moves -7.7 to +1.5 points (cold days and 45 C lower), the pack
  author's choice. At 15 C the TGT tape crosses 894 C at about 92% torque (94% before). Flown
  2026-12-13: "everything checks out".
- Against the targets, in Core's rig at 4,923 kg, sea level:
  - Torque, points above the power curve: +2.3 / +0.8 / -0.5 / -0.3 / -0.3 / -0.3 / -0.4 / -0.3 /
    -0.2 at 0 / 21 / 41 / 70 / 88 / 96 / 121 / 129 / 138 kt (the hover 69.2% against 66.9%).
  - 129 kt trims 3.13 deg nose low against the mast's 3.
  - Full stick in the hover: pitch -151.7 / +88.3 deg/s (target 120, the user's choice after the
    first flight, the UH-60's starting figure with no source; 94, the AH-64D's, before), roll
    -114.1 / +119.9 (target 117).
  - Pedal per inch about the hover trim: left 62.0 kNm, right 59.0 (target 59).
  - Forward stick at 138 kt: 0.517 of full.
  - Not fitted: the front drag above sea level (stand-ins rising as the AH-64D's do; no Tiger
    altitude chart).
  - Forward-flight auto pedal limit 0.50, as the AH-64D's and UH-60's (the user's choice).

## 1.2.2.0

**Requires HeliSim Core 1.4.4.0.**

- Start fuel lowered so a start stays under the 750 C start limit in every environment, even
  with the power lever brought to IDLE straight after START - about 642 C on a standard day,
  721 C in Central Asia summer. Self-sustaining in about 26-28 s.

## 1.2.1.0

**Requires HeliSim Core 1.4.2.0.**

- Engine starts on Core 1.4.2.0: the starter's `runawayNg` is now `motoringNg` (dry crank 25%).
- The compressor map's rows below the fitted ratings rebuilt, so the rotor turns as Ng rises;
  idle fuel re-solved, idle unchanged.
- Start fuel set so the start runs like the AH-64D's: lever to IDLE, self-sustaining in about
  20-25 s, peak TGT about 620-660 C.

## 1.2.0.0

**Requires HeliSim Core 1.4.0.**

- Flies on HeliSim's new physics rotor: the disc tilts as one, flap back comes from the
  rotor itself, and per-blade inflow asks for forward cyclic as speed builds. Rotor tables
  and fuselage drag refit to the Tiger's torque and attitude data.
- Stability augmentation, attitude hold and position hold gains reduced for the Tiger's
  weight - no more pitch or roll oscillation in the holds, including position hold in a
  high-power climb.
- Barometric altitude hold now has the same authority as radar altitude hold.
- Auto pedal swings less into nose-to-tail flight and in the hover.
- Getting out leaves the aircraft running; Engine off from the action menu shuts it down
  (Core 1.4.0).

## 1.1.3.2

- Cyclic authority raised and evened out: roll and pitch now rate the same per unit stick.

## 1.1.3.1

- Power-on autorotations work: full-down collective unloads the engines in forward flight.
- Horizontal stabilizer carries downforce in cruise; pitch stays stable at every speed.
