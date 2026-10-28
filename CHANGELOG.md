# Changelog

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
