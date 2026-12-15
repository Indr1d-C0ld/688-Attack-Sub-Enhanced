# T11. Hard waters

*Author: disassembler. Review of 31/10/2026. Status: draft (editor: kit). The numbers come from the game's models
(the BQS-15 constants and the distribution of ice keels); the data tables remain generated in Volume 2.*

Shallow bottoms, mines, a position you no longer know, and ice overhead. In these waters the sea is an enemy too: you
go slow, you measure, and you choose where to pass.

## 1. The bottom and running aground

**The rules:**
1. **Look at the bottom page (Ctrl+H) before you speed up.** The bottom display is what the boat has measured, not
   the chart: ahead of the bow there is only what the fathometer and the BQS-15 have seen.
2. **Keep your clearance.** The AI's pilot keeps the keel 7.6 m (25 feet) above the bottom, along the heading; do the
   same, and more if you are navigating by dead reckoning (§3): an error in position is also an error in the bottom.
3. **A shallow bottom hides you and betrays you.** Sitting on the bottom, your radiated noise drops by 10 dB and your
   echo blends into the bottom; but every fathometer ping can be intercepted (emission `fathometer`).
4. **You get off a shoal toward deeper water.** Running aground stops the boat and damages it; the way off is always
   toward the deeper bottom, 50 m from the spot.

**The why:** Volume 2, chapter C12 §2.3 and §2.11-2.12.

## 2. Mines

**The rules:**
1. **Turn on the mine-avoidance sonar before the field, and go slow.** The range of the BQS-15 (or of the MG-70 and
   MG-24 on the Alfa) depends on your speed. Against a moored mine:

| Speed | Range |
|---|---|
| 10 knots | 935 m |
| 15 knots | 770 m |
| 25 knots | 440 m |

   A bottom mine is seen at less than half that (450 m base range against 1,100).
2. **Every sweep gives you away to anyone with an intercept receiver.** It is a 205 dB pulse at 25 kHz every 8 s: the
   WLR-9 and the Enisej hear it, at full level ahead, 25 dB down on the beams. In peacetime, with an intercept receiver
   nearby, sweep only where you need to.
3. **Rising mines sit high.** The PMR-1 and PMR-2 are moored up to 300 m and hit submarines deeper than 30 m that pass
   over them. Over a 200-1,000 m bottom, staying shallow is not enough: you have to go around them.
4. **Give them a wide berth.** The AI's pilot steers around mines it has seen at 300 m; do at least as much. The
   “Steered clear” achievement asks for 200 m.

**The why:** chapter C7 §2.9 (the BQS-15) and D4 (mines).

## 3. Uncertain navigation and fixes

**The rules:**
1. **The error grows on its own.** Without fixes the 688 Flight I loses 1.5 miles a day at 1σ, the Flight II half a
   mile, the Victor III 1.75, the Alfa 3. A Kilo on dead reckoning accumulates all the unknown current.
2. **Choose the fix by what it costs you** (the full table, generated from the data, is in C12 §2):
   - **GPS** (from 1990, if the option is on) and **Transit** are the most accurate, but they want the mast up within
     18 m, and Transit two minutes under 8 knots;
   - **Loran-C** wants three minutes with the mast up, and exists only in some theaters;
   - **Omega** is taken with the floating wire within 60 m, no mast: less exposure, and it is good to a few miles;
   - the **bathymetric** fix needs no antennas, but a quarter of an hour of fathometer, which emits;
   - the **celestial** fix at the periscope wants night or twilight and a clear sky.
3. **The position ellipse is your truth.** On the chart the ellipse says where you might be; a shoal shown inside the
   ellipse is a shoal you might be on.

**The why:** chapter C12 §2 (the systems and the fixes).

## 4. Under the ice

**The rules:**
1. **Stay below the keels, with margin.** The top of the 688's sail is 15.8 m above its keel (10.1 m of hull and
   5.7 of sail). First-year ice keels have an average draft of 3.8 m; how often they exceed a given depth:

| Keel draft over | How many, first-year ice |
|---|---|
| 5 m | 20% |
| 8 m | 2.6% |
| 10 m | 0.7% |
| 15 m | 0.03% |
| 20 m | never (it is the maximum) |

   With 4 ridges per kilometer of track, in 100 km you cross about 400: 3 deeper than 10 m. To touch none of them,
   keep the 688's keel below 36 m (20 m of ice keel plus the sail); the AI keeps the top of its sail 25 m below the
   keels it has measured. In multiyear pack, beyond 80°, the ridges reach 50 m.
2. **Keep the BQS-15 on and watch the canopy.** The bottom page becomes the canopy page: the keels ahead, the canopy
   coming down (486, 487). Go at the speed the display says is safe: above it, warning 484.
3. **Come up only where you can.** No periscope and no masts under the ice pack (489); you surface in open water (488)
   or in nilas, the thin new ice the 688 breaks through. The polynyas on the display have an age: the pack drifts at up
   to a knot, and a polynya from an hour ago is no longer there.
4. **Pinging under the pack lies.** Every ridge deeper than 6 m is a stationary echo out to 8 km; the sonar cannot
   tell it from a stopped target. Torpedo seekers near the canopy get fooled too: shoot deeper.
5. **Under the pack things sound different.** Ridges make noise around 100 Hz (3-4 dB above open sea at 100-200 Hz);
   above 500 Hz the pack is quieter than open sea, by up to 15 dB above 10 kHz. In the cold, below −10 °C, cracking
   raises 2 kHz by about ten dB. The high frequencies work better, the low end is dirtier.
6. **Radio gets through only on ELF,** and a fix that needs an antenna is not available: the bathymetric fix is what
   is left. The position error grows for as long as you stay under the ice pack.

**The why:** chapter E11.

## 5. Try it

- **Library I03 “Shallow Water, Taut Nerves”** (the shallow Baltic), **S06 “Tankers”** (mines), **I16 “The White
  Bastion”** and **I17 “The Yekaterina Sill”** (the Okhotsk ice; in I17 also the PMR-2s on the sill, and the American
  Sturgeon that cannot see them: it gets out by the deep channel, through the gap).
- **Sandbox in the pack:** one 688 at 30 m and one at 50 m on the same 50 km track, in the Okhotsk in March. Count the
  sail strikes of the first and the warnings of the second.
