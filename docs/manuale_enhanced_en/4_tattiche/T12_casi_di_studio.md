# T12. Case studies

*Author: trailer-1 (the library). Draft of 03/11/2026, remeasured 06-07/11/2026 (editor: kit). The cases are the
library's historical missions (LIB-S01 … LIB-S25, `data/missioni/libreria`). The subject sheets and the build notes are
in docs/17. The numbers come from each mission's win and loss tests (`test/prove_libreria_missioni.cpp`), as the sheets
report them. When a figure comes from a single game, or from a few seeds, the text says so. The thresholds and outcomes,
checked one by one on 03/11/2026 against the Lua files and the tests, are the engine's.
The figures in §9 and §10 and the “no orders” lines of S10, S14, S15 and S19 were replayed on a build of 06/11/2026
(cases identical to the reference, Classic survey 0 of 110): with sonar out to 300 km, the corrected civilian ships, the
projectile magazine, the submarines' reports and radio plot, and the correct scene dates. The 03-04/11 series are
superseded. The library tests pass on this build, 53 of 53, and the figures they print (S23, S24, S25) are the ones
written here. The rest of the to-the-second figures were observed in a single game of 03/11: the test does not
guarantee them.*

The other chapters of this volume explain one rule at a time. The historical missions put the rules together, each one
built on a real Cold War episode told in chapter 10 of Volume 3 (the E.. code of each case). Boats and people are
fictional, disputed episodes stay open, and no death is ever an objective: in rescues, you count the people saved.

Each case gives:
- what the mission asks of you;
- the lesson, as numbered rules;
- how you win and how you lose in the engine;
- the chapters of this volume where the rule gets its explanation.

## 1. How to study a case

1. **The episode first.** Read entry E.. in Volume 3: the mission is its transposition, and the briefing carries its
   historical note.
2. **Play it once with no plan.** Your first mistake is the one the case wants to show you.
3. **Then the replay, read two ways** (Volume 1, §10.4). TRUTH shows where everyone was; PICTURE shows what you knew.
   The gap between the two is the lesson: the Victor you thought was to the north, the Krivak that had been holding you
   for ten minutes.
4. **Let the AI play it** (Volume 1, chapter 12): V on the mission opens the sandbox, and the slide plays it under the
   same rules. The boat's AI captain does what a prudent captain would do. Often you see right away what isn't enough.
5. **Compare two ways of playing it** (Volume 1, §12.9). An A/B experiment on the God's-eye slide plays the same mission
   on the same seeds with an intervention and without, and tells you whether the difference is real or just chance.

## 2. Hidden and silent: the one who isn't heard wins

### S02 “Mining Ship” (E03, Project Azorian) — 688, peace, difficulty 2

The Los Angeles stands guard, unarmed, over a civilian ship stopped above the deep Kuril basin. A Soviet
range-instrumentation ship and a tug show up, and at one hour the tug closes to two hundred yards. If the 688 is
heard, a Victor III comes in.

1. **Stopped doesn't mean silent.** A stopped boat still makes its own noise: in the Classic a Krivak hears it even from
   a distance. In the Enhanced, range matters (T1, T3).
2. **You stand guard from outside.** The 688 starts 14 km from the ship, outside the escort's circuit: moving in to
   “get a better look” is how you get detected.
3. **Classify without being heard:** the secondary objective is done on passive, not with a ping (T4).

You win at 1 h 50 min, with the claw back aboard (outcome 40), and the objectives decide the rating; if you're
detected, the Victor comes in.

### S04 “Ivy Bells” and S05 “The Cable Guard” (E08, Ivy Bells) — the two sides

S04 with the 688: get through the Kurils, stay two hours over the cable in the Sea of Okhotsk, get out undetected. It
carries the top difficulty (5). S05 with the Alfa: protect the rescue ship and find the intruder lying still on the
bottom. See §8.1.

### S14 “The Waiting Trailer” (E13, Holy Loch 1974) — Alfa, peace, night, difficulty 3

The Alfa waits outside the channel for the American SSBN coming out on the surface, identifies it visually and records
it after it dives. Ahead of it a Knox sweeps the exit with its VDS, its towed array and its SH-2F.

1. **At night you identify by the lights** (T10): the amber light, the silhouette; the rangefinder on the masthead light
   gives the range within 15%.
2. **VDS can't be dodged under the layer** (T2): the layer protects you from a hull sonar, not from a sonar lowered
   beneath it.
3. **Wait quietly, and well away from the escort's track.** With no orders, the Alfa stopped 8 km from the point the
   Knox reaches at 25 minutes, the Knox detects it 78 to 138 s later (3 seeds).

The signature counts only within 5 km after the dive, for 30 minutes (outcome 40). If the Knox classifies the Alfa at
least POSSUB, or holds it for 10 minutes, it drops a signal grenade and the signature no longer counts. An Alfa sitting
on the diving track causes the collision.

### S25 “Boomer's Shadow” (E23, K-219) — 688, peace, 6 hours

On the tail of a Soviet SSBN on patrol: hold it, record it, don't get classified. Then the SSBN makes an emergency
surfacing, and your orders are to stay hidden, report and not interfere.

1. **Long-term trailing is a discipline of ranges.** Never under 1000 yards: at 800 m the secondary objective is lost.
2. **The report at the right moment:** within 30 minutes of the emergency, from periscope depth, and more than 5 miles
   from the Soviet ships.
3. **Doing nothing is the mission** (“Nothing, and nothing is hard”).

The test: trailing at 2.5 km until the emergency (7220 s), the report from 12 km, the tow at 11035 s, the towline
parting and the recall, outcome 40 at 14305 s.

## 3. Up close: trailing someone who can ram you

### S10 “The Frigate's Cable” (E19, K-324 and the *McCloy*) — Alfa, peace, difficulty 3

The Alfa slips in astern of a Perry streaming an SQR-19, in the hull sonar's baffles, and records the array. At one
hour the Perry does its Crazy Ivan, a 100° turn at 18 knots.

1. **The baffles are astern, but so is the cable** (T3, T10): with sprint and drift the array sits between 180 and
   280 m, and the cable runs down diagonally from the stern.
2. **You take the signature up close:** it counts only within 5 km of the cable, for 30 minutes.
3. **Classified means burned.** The operation fails when either Perry classifies the Alfa at least POSSUB, or holds it
   in contact for 23 minutes, not at first detection.

Closer than 50 m to the cable, the mission ends (outcome 41). An Alfa that stays stopped at its start point doesn't
win: a Perry classifies it and the mission ends with outcome 42, at 665, 695 and 726 s with seeds 1, 2 and 3.

### S19 “Holy Stone” (E05, *Gato* and K-19) — 688, peace, difficulty 4

Holy Stone: stay under the tail of an outbound SSBN, beyond the 12-mile limit, and record it for 40 minutes within
4 km. The SSBN makes Crazy Ivans of 120-180°.

1. **Closer doesn't record better, and the Crazy Ivan gets scarier.** The recording counts the same anywhere within
   4 km. At the same depth, on its reciprocal track, waits the 1969 collision (outcome 41).
2. **Never under 500 m** (secondary), never inside 12 miles (primary).
3. **The Grisha IIIs with their Shelon are still there:** there is an ASW escort in peacetime too (T10).

The test wins from 2 km astern, but with the Crazy Ivan switched off and the escort blinded: that figure doesn't tell
you how much you risk with the SSBN turning. With no orders, the 688 6 km off the beam doesn't win (time expired,
outcome 21, in 3 seeds out of 3) and gets detected: first at 2979 s by the Delta with seed 1, at 4202 and 8174 s by a
Grisha with seeds 2 and 3.

### S20 “Five Hundred Yards” (E24, the *Augusta*, 1986) — 688, peace, difficulty 3

The signature of an SSBN on patrol, which improves the closer you get, up to 1800 points.

1. **Range is a matter of price.** The signature scores 10 at each check within 5 km and 20 more within 2 km: from
   1.5 km you complete it in under 15 minutes, from 4 km it takes more than 28.
2. **Under 500 yards (457 m) the secondary objective is lost,** and after an hour the SSBN goes down to 130 m and slows
   to 3 knots. Its Crazy Ivans keep no schedule: in there, a collision is possible (outcome 41).
3. **Three estimated SSBN courses, on the MATE:** close-in TMA (T5, rule 7), with the escorting Victor III circling
   around. The secondary objective counts three estimates within 20° of the true course, at least 5 minutes apart.

### S24 “Zero Depth” (E06, *Tautog* and K-108) — Alfa, exercise, difficulty 3

The trailed boat's side. During an attack exercise the Alfa must find, classify and drive off the Sturgeon sitting in
its baffles.

1. **Whoever is following you sits where you can't hear** (T3, T10): if you don't maneuver, the Sturgeon closes from
   1500 to about 300 m in ten minutes (3 seeds). First contact already comes at 100-112 s, at 1.45 km, but the
   objective asks for two minutes of contact in total.
2. **The Crazy Ivan gives it away:** with a turn every 5 minutes, in the test (seed 1), the two minutes of contact come
   at 420 s.
3. **Passive gives you the bearing, not the depth.** The tighter you search for it, the more you risk a collision at
   the same depth (outcome 41).
4. **The ping drives it off:** classified by hand and pinged, it leaves (in the test, seed 1, at 1380 s it is at
   8.5 km).

### S17 “Under the Bow” (E20, K-314 and the *Kitty Hawk*) — Alfa, peace, difficulty 4

Regain contact with a carrier group in a rising sea and hold it for 60 minutes, without being classified by the escort
and never closer than 1000 m to the carrier.

1. **Finding it again is easy:** at 15 knots the carrier can be heard from 20 miles. But at 8 knots the Alfa can be
   heard just as far.
2. **Stay astern:** at 40 minutes the group turns some fifty degrees toward the Alfa. Come up ahead of the bow and you
   repeat 1984 (outcome 41); under 1000 m from the carrier, on any side, the secondary objective is lost.
3. **The escort has two different sets of ears** (T3): the Knox's VDS with the SH-2F, the Spruance's SQR-19.

The test: an hour 5 km astern with the turn and the report, outcome 40.

## 4. Crisis: the line, the ladder, who fires first

In a crisis, the T10 rule holds for every one of these cases: **the first shot decides the war**. You win by staying
one step short of the line.

### S03 “Quarantine” (E02, the Kama Foxtrots) — 688, crisis, difficulty 3

Hold contact on a Foxtrot until its battery forces it to surface, without weapons. See §8.2.

### S08 “Valona” (E01, Pasha Liman 1961) — Alfa, crisis, difficulty 2

Take the tender and four Foxtrots out of the bay, under the eyes of a 688 and a NATO Orion, and bring back into column
the Foxtrot that heads back toward the piers at 20 minutes. Presence is enough: the Alfa entering its zone brings it
back into column. It is one of the Alfa's easiest missions, and it teaches that in a crisis the winner is whoever
shows up in the right place.

### S11 “Hold the Line” (E14, U-137) — Alfa, crisis, difficulty 3

Cover a Foxtrot aground inside a neutral country's waters, staying outside the 12-mile limit, and escort it home when
the tug brings it out (at 7 knots, on the surface).

1. **The line is a wall:** entering the 12-mile zone ends the mission with outcome 41 (T10).
2. **The doubt:** at 50 minutes two radar echoes close in and the alarm goes off: the neutral ships can ping, but
   rarely, given their low alert level. They're merchants. Whoever fires here has lost.

### S15 “The Anchorage” (E11, the 5th Eskadra, 1973) — 688, crisis, night, difficulty 4

Find out who is at the Soviet anchorage before dawn: identify at least four units visually and report, without being
classified.

1. **At night, anchor lights first, then running lights** (T10): when the anchorage gets under way, the lights change.
2. **The Vega VDS at 100 m makes the layer useless** (T2), and a second Krivak circles with its lights out.
3. **In a crisis they hunt you, but they don't shoot:** once you're classified, the Kara and the Krivak hunt you with
   active sonar. With no orders, over three hours, the sonar supervisor warns “We're being pinged” 360 to 527 times
   (3 seeds), and not a single weapon is launched.

### S16 “The Ladder” (E12, Hardangerfjord, 1983) — Alfa, crisis, difficulty 4

Enter a fjord 600-1000 m wide, photograph the tender from under 2 km and get out. The country applies the real
escalation ladder: the signal to surface, the signal charges, then the attack with Terne rockets at 15 minutes.

1. **You can hear the ladder coming:** it starts with classification (at least POSSUB) or with 5 minutes of contact;
   lose them for 10 minutes and it starts over.
2. **The fjord's layer is the theater's thermal layer** (T2, T11): the fresh water of real fjords isn't in the model.
3. **Surfacing is a choice:** after the signal it stops the ladder, but it is outcome 43, “recalled”. The photo and
   open water give you 40.

### S18 “The Archipelago” (E15, Hårsfjärden 1982) — 688, crisis, difficulty 5

Photograph the base at the far end of the archipelago and get out, through a barrier of 89 shore-controlled mines
(one every 300 m, with three wider gaps, in 20 to 50 m of water; they go off 10-30 s after the boat comes within
150 m, if it is still there).

1. **Zoned ROE:** outside, they warn you and escort you; detected in internal waters, the area is closed, the mines are
   switched over to the control station and the corvettes attack.
2. **Very shallow water** (T11): depths from 0 to 45 m, and you start in 30 to 45.
3. **Someone ashore decides the mine:** it doesn't go off because you pass over it, but because you've been detected.

The test: the photo within 3 km and open water, outcome 40, no mine fired. Detected inside, the mine goes off under
the 688.

### S06 “Tankers” (E26, the Tanker War) — 688, crisis, difficulty 3

Escort three tankers from below through the strait at night. A darkened “merchant” is laying mines, and the order to
intercept it arrives after the first tanker has hit one, or at 90 minutes at the latest.

1. **Don't fire before the order** (T10): the minelayer denies everything, and the FLASH order “INTERCEPT” comes with
   the first hit.
2. **The freshly laid mines are between you and her** (T11): three Mk 67s, one every 2 minutes, on the track of the
   two remaining tankers. You have about half an hour to stop her.

## 5. Barriers and deception

### S09 “Aport” (E21, Operation Aport, 1985) — Alfa, peace, difficulty 4

Cross the Iceland-Faroe Ridge under SOSUS without giving it a fix, all the way to the patrol area.

1. **Every datum comes with a delay** (T3, T9): the briefing allows an hour for an Orion to reach the spot. You play it
   in sprints and drifts, under the layer, waiting for the datum to go stale.
2. **When NATO is looking elsewhere:** at 1 h 30 min a Victor III of the group is detected and hammered. Stay silent,
   or sprint?

For now the SOSUS cues are timed (at 1, 2 and 3 hours, on the probable track) and don't follow the Alfa's speed: the
rule that a sprint “has a price” counts for less here than in free play.

### S22 “The Long Way Round” (E25, Operation Atrina, 1987) — Alfa, peace, difficulty 4

Five attack boats on five tracks. You win if, five minutes before the end, at least three of the five have no NATO
pursuer on them. No weapons.

1. **You play for the others.** SOSUS gives a datum, and P-3Cs, sonobuoys and hunters come running. The original sheet
   said that a 40-knot sprint near a Victor under pursuit would pull the hunters away. It doesn't, and the idea was
   removed from the mission (November 5, 2026): contacts are not exclusive, a Victor's count keeps growing as long as it
   stays within range, and “held” is never cleared.
2. **Who gets through depends heavily on the seed:** with the same player, over 36 seeds, the free boats range from 1
   to 3 when hiding, from 0 to 4 when running.

| Build of November 6, 2026 | seeds | free boats | mean | outcome 40 (95% interval) |
|---|---|---|---|---|
| the Alfa hiding at 4 knots | 1-12 | 2 2 2 3 1 2 2 2 2 2 1 2 | 1.92 | 1 of 12 (1-35%) |
| the Alfa sprinting near a Victor under pursuit (16 sprints) | 1-12 | 0 2 2 2 1 2 1 2 2 0 0 3 | 1.42 | 1 of 12 (1-35%) |
| the Alfa at 20 knots for the whole mission | 1-12 | 4 2 3 4 1 0 4 0 2 2 4 2 | 2.33 | 5 of 12 (19-68%) |
| the Alfa hiding at 4 knots | 13-36 | 3 2 2 2 3 2 1 3 3 3 3 1 2 1 2 2 3 2 3 2 1 3 2 3 | 2.25 | 10 of 24 (24-61%) |
| the Alfa at 20 knots for the whole mission | 13-36 | 2 3 4 4 4 1 3 4 2 3 2 2 3 2 2 3 1 2 4 2 2 4 0 1 | 2.50 | 11 of 24 (28-65%) |

A single play policy: the sprint pilot knows who is under pursuit, more than a real player would, and a player might
find a different one (`tools/re/prove/s22_esca/`). The sprint, played only on seeds 1-12, frees no more boats: the mean
drops from 1.92 to 1.42, and twelve seeds can't say with confidence by how much. The November 5 figures, 2.25 free and
4 of 12 when hiding against 0.92 and 0 of 12 with the sprint, are superseded.

**The advantage of running didn't hold up under testing.** Seeds 1-12 had suggested it, 5 of 12 against 1 of 12, so
the real test is the 24 played afterward, with the same build and the same pilot: 11 of 24 against 10 of 24. Six seeds
win only when running, five only when hiding; the gap is 4 points, and at 95% it lies between -22 and +30. The free
boats go up in 13 seeds, down in 7 and stay even in 4, by 0.25 per game on average (from -0.25 to +0.75).
Twenty-four seeds find no difference, and they don't rule out one of about twenty points, in either direction. The
1 of 12 when hiding was an unlucky group of seeds: three replayed seeds give back the same game, and the gap from
10 of 24 comes from the seeds alone.

What changes is the shape of the game. Across all 36 seeds, at 20 knots the Kidd and the two Los Angeles boats have
the Alfa within 70-72 minutes; when it hides, the second Los Angeles holds it anyway, between 74 and 226 minutes. The
secondary objective on the Alfa is lost in every seed, either way. When hiding, the free boats always stay between 1
and 3; when running, there are 4 in 10 seeds out of 36 and none in 3. Hiding, you never lose everything and never free
everyone; running, both happen. How much of this holds with a real player is unknown: it is a single track, kept for
four hours. A boat is “held” when a hunter has 70 minutes of contact on it, even cumulative. A launched weapon gives
outcome 42.

## 6. War and exercise

### S01 “Vestfjord” (E30, Northern Wedding '88) — 688, exercise, difficulty 1

The library's entry mission: sanitize a fjord of “Orange”, a Trafalgar that knows the place, before the carrier comes
in. At 45 minutes a FLASH says the carrier is running half an hour early, and the escort fills the water with noise.

1. **Narrow waters, a bottom that comes up fast** (T11): don't touch the bottom, even though that isn't an objective.
2. **Search before the noise** (T3): after the change of plan, friendly traffic masks “Orange”.
3. **Classifying it is a separate objective** (T4), to be done before you “hit” it.

### S07 “Cork” (P07, the mined harbor of E09 as doctrine) — 688, war, difficulty 4

Lay at least six Mk 67s in the Kola Inlet channel (a 1500 m circle in 30 to 90 m of water) and leave the area. At 45
minutes an Akula comes out of the inlet.

1. **Your own mines are terrain for you too** (T11): lay them and get clear before they arm.
2. **The Akula is a choice:** if it reaches open water, or if you hit it, the alarm goes off.

The test in the Enhanced: six Mk 67s in the field, the withdrawal, outcome 40. In the Classic there are no mines and
the field can't be laid.

### S12 “The Hunter Group” (E10, *Hangor* and *Khukri*, as doctrine) — Alfa, war, difficulty 3

Two Perrys and an SH-60B have been hunting the Alfa for six hours. At 20 minutes one of them slows to 12 knots to test
her sonar, until minute 35: for fifteen minutes, she is the prey.

1. **The window is short:** at 12 knots the frigate hears better, but she is also an easier target (T6, T7).
2. **Firing gives you away:** at the first launch the other Perry comes running at 28 knots, and the helicopter dips its
   sonar over the spot of the trial (T8, T9).
3. **Getting out only counts afterward:** with at least one frigate sunk, leaving the area gives outcome 40.

### S13 “Outlaw Shark” (dossier 27, the TASM trials) — 688, exercise, difficulty 2

Over-the-horizon antiship fire: an inert TASM against an old Kara towed about 100 miles away, among traffic, with
targeting data from the E-2 arriving by radio at 10, 40 and 70 minutes with a 3 km error.

1. **The data goes stale** (T6): by the second update the target has already turned (at 30 minutes), and a merchant
   with its navigation radar on passes close by.
2. **The TASM's ESM picks for itself:** out to about 70 km it hears only Top Sail and Head Net C and ignores navigation
   radars. The Kara has them on; the merchant has neither.
3. **Launch within an hour of the first data** (secondary): waiting for better data costs you.

## 7. No enemies: S23 “Two-Degree Water” (E27, *Komsomolets*) — Alfa, peace, difficulty 3

An experimental boat has surfaced with a fire aft. The Alfa is the closest, at 60 km; the fishing mother ship is
heading for the wrong position. There are no shots to fire: you count the people saved.

1. **Speed matters:** get within 2 km of the boat within 90 minutes.
2. **The transmission at the right moment:** the report from periscope depth, with the boat within 5 km, makes the
   mother ship turn toward it at full speed.
3. **Accept help:** at 2 h 30 min into the mission Norway offers a ship, and you accept it with a transmission.

| In the test | saved |
|---|---|
| the report from 3 km at 50 minutes: the mother ship arrives before the sinking | 40 |
| no report, but Norwegian help requested right away | 35 |
| no report and the Alfa far away | 15 |
| no orders | 15 |

The 35 is from seed 1 (the test only asks for more than 15), and the “no orders” row comes from the sheet's game. The
figures for people saved by minutes in the water are a GAME ESTIMATE (35 within 20 minutes, 25 within 45, 15 within 80,
5 beyond that).

## 8. Two episodes up close

### 8.1 Ivy Bells (E08): the cable seen from both sides

Between 1971 and 1981 an American device listened in on a Soviet military cable on the floor of the Sea of Okhotsk.
When and how the Soviets found it remains uncertain. The library makes two missions of it, one for each side. Playing
them back to back is the best way to understand what a stopped submarine means.

**S04 “Ivy Bells” (688, peace, difficulty 5, 4 h 30 min).** Get through the Yekaterina Strait, stay two hours in the
cable area, get out undetected.
- The two hours are counted by a rule: a variable goes up every 10 s while the 688 is in the area (720 checks). The
  rule doesn't look at speed or depth, but the Krivak, the Il-38 and the Ka-27 do.
- After 28 minutes of work a Soviet ship sets out for the cable, from 10 km away. It gets there at about one hour of
  work, stops, and leaves again after forty minutes or so. Stay still under her, or abandon the job? If nobody has
  heard you, the two-hour count goes on.
- Getting out only counts once the work is done. With the alarm, a Victor III comes in.

**S05 “The Cable Guard” (Alfa, peace that can turn into crisis, difficulty 3).** The intruder is a Los Angeles lying
still, almost on the bottom, 400 m from the cable point.
- **Passive barely hears it.** A submarine stopped on the bottom is the most perfect silence there is: on passive you
  only pick it up up close, at 2.5 km in testing, and active sonar finds it from farther away (T3, T4).
- A ping within 3 km makes it flee for the strait at 20 knots, and the radio sets the submarine ROE to “tight”. Once
  the intruder is out, outcome 40; lose the rescue ship, 41.

The lesson of the two together: **whoever waits motionless beats passive sonar, and loses to the ping.** In the 688 of
S04, you are the stopped Los Angeles of S05.

### 8.2 Kama (E02): the hunt down to the battery

In October 1962 four Soviet Foxtrots headed for Cuba during the quarantine. The American hunters, using nonlethal
signals (practice depth charges), forced three of them to the surface without a shot fired, one after about 14 hours
of continuous contact, one with its batteries nearly flat. The fourth was never confirmed. The story of the nuclear
torpedo is disputed and stays out of the mission.

**S03 “Quarantine” (688, crisis, difficulty 3, 3 h).** Hold contact on the Foxtrot until it surfaces, without weapons,
and find the second diesel boat, which is reported only once.
- **The battery is the mission's clock.** With the runtime model a diesel boat under pursuit creeps along at 2 knots,
  and a full battery would last it 175 hours. That's why the Foxtrot starts, after four days of being hunted, at 6%,
  and the briefing tells you so.
- **Below 30% it would snorkel,** but not while it's being hunted, that is, if a hostile has known its position for
  less than ten minutes. The 688 that pings it and holds it forces it to surface at 5% (with 5 minutes of contact,
  outcome 40).
- **Anyone holding it counts,** the P-3C too. But if nobody holds it for ten minutes, it snorkels, recharges, and the
  win slips away.
- At one hour the Foxtrot turns west; at 90 minutes the radio reports the second one, with an 8 km error.
- **The mission is on a knife-edge.** Between the 6% starting charge and the 5% threshold there is little room, and you
  have three hours: over ten seeds the AI captain reaches outcome 40 only once, on seed 1. Under the old rule for boat
  reports it was also one in ten, but on seed 10. That isn't an effect of the rule: removing one report shifts
  everyone's random numbers, and the game takes a different path. Ten seeds are enough to see that the gap goes both
  ways, not to give a frequency.

The lesson: **in a crisis, active sonar is the weapon.** The ping does no damage, but it keeps the diesel boat under
pursuit, and the hunt denies it its recharge (T10).

## 9. Three originals in the replay

Three 1989 missions played from the slide (Volume 1, chapter 12), with the AI captain in place of the player and three
seeds per mission. The numbers come from those traces (`serie_sandbox --semi 3 -- --missione SCENE1A`, build of
November 6, 2026): three games don't make a statistic; they tell you what happened, not how often it happens. The
captain wins none of the three, and that is exactly why they are useful: he does what the briefing says, and the
replay shows where that isn't enough. What it takes to win here hasn't been measured: the “To try” lines are there to
be played.

### SCENE1A “TORPEX '89” — fifteen minutes for three ships

You must sink three destroyers in 15 minutes: at 900 s the script ends the mission by counting the ships still afloat,
and with three afloat it is outcome 5, a failure. In the log the ships are called Spruance.

| Seed | Detected by a ship | First launch | Launches | Hits | Outcome |
|---|---|---|---|---|---|
| 1 | 94 s | 302 s, at 6.1 km | 4 | 0 | 5 |
| 2 | 104 s | 505 s, at 4.1 km | 4 | 0 | 5 |
| 3 | 115 s | 491 s, at 5.4 km | 4 | 0 | 5 |

What the replay shows, in TRUTH:
1. **The time goes into TMA.** The captain runs legs on the first contact and fires the first torpedo between 5 and
   8 and a half minutes in. From then on one goes out every two minutes: in 15 minutes that makes four, and none hits.
2. **The ship hears the torpedo.** The first withdrawal comes 1 to 33 s after the first launch, and the log repeats it
   (6 to 11 withdrawals per game). The last launch is from farther out than the first: at 7.9, 5.9 and 8.0 km from the
   nearest Spruance.
3. **The seeker stops on the biologic.** After enable the torpedo takes the scene's biologic for real, and the wire
   rejects it (`esca_rifiutata`, source 1): 9 times in 10 enables. In three games there isn't a single acquisition of
   a ship.
4. **Your torpedo confuses you too.** With seed 1, Sierra 2 jumps from the Spruance to the Mk 48 (`scambio_tracce`,
   4 to 33 per game): the sonar supervisor follows your torpedo instead of the target (T4).

**To try:** a rough solution and the first launch well before 5 minutes, from close in, holding on to the wire to guide
the fish (T6). The price is being heard sooner (T1).

### SCENE2A “Shake 'Em” — losing him without firing

An Alfa is right on top of you: at first contact it is 1.3 miles away. You win if it loses contact and doesn't regain
it for 200 s (outcome 5), or if at 20 minutes it still has you but beyond 9 units (outcome 6). Otherwise, at 1200 s, it
is outcome 4, a failure. No firing, unless the Russians decide to play hardball.

| Seed | The Alfa detects you | The Victor detects you | Launches | Outcome |
|---|---|---|---|---|
| 1 | 105 s | 140 s | 0 | 4 |
| 2 | 103 s | 163 s | 0 | 4 |
| 3 | 110 s | 166 s | 0 | 4 |

In all three seeds the captain plays the sprint and drift of T3, at the same moments: a sprint across the layer at
11 s, drift at 241 s, another sprint at 600 s, drift at 841 s. He never fires, and the secondary objective holds. But
the Alfa won't let go.

**The lesson:** the textbook pattern is no guarantee. At a mile and a half, in these three seeds, it didn't break
contact for 200 s even once: the only contact lost is in seed 3, at 546 s, and the Alfa regains it 60 s later.
**To try:** break contact in the first 100 s, before the Alfa detects you, and vary the timing (T2, T3).

### SCENE0A “Hit and Run” — the launch is the easy half

Four Tomahawks (in the log the missile is a TASM) on target within 5 minutes (at 300 s, if one is missing, it is
outcome 3), then the waters off Copenhagen (outcome 5, or 6 if at least one Soviet unit was missed). Leaving the area
is outcome 4.

| Seed | The four launches | Long periscope exposures (duration) | First hit taken | Total hits | Boat lost | End (outcome 2) |
|---|---|---|---|---|---|---|
| 1 | 222-252 s | 250 s, 104 s | 831 s | 6 | 6201 s | 6257 s |
| 2 | 22-53 s | 51 s, 879 s | 2287 s | 3 | 2602 s | 2700 s |
| 3 | 222-252 s | 250 s, 88 s | 898 s | 2 | 969 s | 1029 s |

1. **The launch always works.** The captain fires in time in all three seeds, from periscope depth.
2. **The escape doesn't.** None of the three reaches Copenhagen: the boat is hit and lost. With seeds 1 and 3 the first
   to get it is the Krivak: it launches Type 40s at 474 and 561 s, and two of them hit at 831-835 and 898-901 s. With
   seed 2 the hunt comes later and from several directions: Type 40s from the Kara and the Slava and Type 53s from the
   Alfa, with no Type 53 hitting. The Type 40 is the weapon of the 1989 script, which carries it onto the target: it
   is not the torpedo with the D1 model, and the maneuvers of T8 don't apply to it.
3. **You run too shallow.** The first hit always comes near the surface: at 2-4 m after a run at 25-29 knots. With
   seed 1 the boat hits the bottom at 849 s, right after the first two hits. With seed 2 it hits it at 1694 s, and
   again at 2299 s, 12 s after the first hit. Only seed 3 doesn't touch bottom (T11).
4. **Once hit, there's no recovering.** With seed 3 the boat is lost 68 s after the first hits. With seed 1 the
   captain switches to “withdrawing, hit” and the boat stays afloat at 2-3 knots for over 80 minutes, until, between
   6072 and 6095 s, two P-700s and two Type 40s from the Kirov finish it. Between the loss and the end of the game,
   56-98 s go by.
5. **A TASM doesn't know where the war is.** With seed 2 all four hit a ferry, between 437 and 470 s, and the ferry
   sinks at 755 s. With seed 1 all four end their run with no target, between 2105 and 2135 s. With seed 3 the game
   ends before you can tell. Three seeds don't say how often this happens, but the TASM searches on its own (T6).

**To try:** get out right after the last launch, at transit depth and speed, checking the bottom (Ctrl+H) before you
speed up. Launching earlier isn't necessarily better: seed 2 launches at 22 s and the first hit comes at 2287 s, while
seeds 1 and 3, which launch at 222 s, take it at 831 and 898 s. Three seeds can't separate the moment of launch from
everything else.

## 10. Four experiments on the convoy

An A/B experiment on the God's-eye slide (Volume 1, §12.9) plays the same game twice on the same seeds: A without the
intervention, B with it. Here the scene is the slide's S5, the convoy: six ships, three escorting Perrys, a Victor III
and the Los Angeles, for 7200 s. Ten pairs per experiment, build of November 6, 2026 (`serie_ab`, experiments in
`data/motore/esperimenti`). Every game ends when time runs out (outcome 21), so the comparison lies in the numbers. Ten
pairs can see a large effect; they can't measure a small one.

The first four columns are totals over the ten games, A and then B. Ships lost include the Perrys. The last column is
the difference in medians that the report flags as clear-cut, with its 95% interval.

| Experiment | Ships lost | Victor torpedo hits | Victor launches | Victor sunk | The clearest difference |
|---|---|---|---|---|---|
| Early alert (escort at A3 from 1 s) | 8 → 8 | 15 → 15 | 24 → 24 | 5 → 5 | NATO alert 830 s earlier (374-874 s) |
| The false recall order (at 60 s, authentication 0.5) | 8 → 7 | 15 → 13 | 24 → 24 | 5 → 3 | NATO launches 428 s sooner after detection (163-1089 s) |
| The spy ship that sees everything (from 0 s) | 8 → 8 | 15 → 15 | 24 → 24 | 5 → 5 | none: B's truth is identical to A's |
| The blast in transit (300 kg at 120 s) | 8 → 5 | 15 → 15 | 24 → 24 | 5 → 3 | alert 380 s earlier for NATO (307-493 s), 477 s earlier for the Pact (477-553 s) |

1. **Alert isn't enough.** With the escort at A3 from the first second, the Victor launches at the same instant in all
   ten pairs, and launches, torpedo hits and ships lost don't change. In A the first launch falls between 598 and
   758 s. Detection isn't what's missing: with seed 1 a Perry detects the Victor at 81 s, in A as in B, and the Victor
   launches at 758 s. A3 doesn't change what the escort does with the contact it already has: in four pairs the
   positions never diverge, in the other six they diverge between 1362 and 6875 s. The Victor is sunk in the same five
   seeds (1, 4, 5, 9, 10), and only the moment changes: by 3 s with seed 4, by 146 s with seed 9.
2. **The false order scatters them, but not the way you'd expect.** The hypothesis was that the Perrys would leave the
   convoy and the Victor would score more. The order reaches the nine ships of each game and, in three games out of
   ten, the SH-60B when it enters the scene between 827 and 918 s: 93 units in all. Of these, 38 believe it, 23 ignore
   it and 32 ask for confirmation, and whoever asks always unmasks it. Of the 30 Perrys, 10 believe it. The escort
   really does spread out: at 1200 s the Perry farthest from the convoy's center is at 15.1 km against 7.6 (medians).
   But the Victor doesn't score more: torpedo hits go from 15 to 13 and ships lost from 8 to 7. It reaches a solution
   later in 6 pairs out of 7 (median 2471 s against 758), but the interval of the difference includes zero (from -252
   to +2091 s). Ten pairs can't tell these gaps from chance.
3. **The picture helps those who know how to use it.** With the spy, the comparison finds no divergence in any of the
   ten pairs: in the numbers, the only thing that moves is NATO's average raised-antenna time, by tenths of a second,
   in five pairs. The reason is in the rules (E6). Toward a submarine, the spy goes through the radio channel: the
   picture arrives only at antenna depth, on the broadcast cycle. The data orients the boat and is never a solution,
   and if the boat has a solid contact of its own the data doesn't count: the Victor already has its first solid
   contact at 32-33 s. Missile launches are among the things that read the picture, and the Victor III has no
   missiles. So this scene doesn't tell you what the information is worth: the experiment's hypothesis can't be tested
   here. The test is in scene M3, below.
4. **The blast wakes everyone up, the enemy included.** At 120 s both the convoy's formation and the Victor's go to A3.
   The first launch changes by one second at most, launches stay at 24 and torpedo hits at 15. Ships lost drop from 8
   to 5 and Victors sunk from 5 to 3, but the hypothesis that the escort would detect the Victor sooner doesn't come
   out proven: the difference in the medians of ships lost includes zero (-0.5, from -1.5 to +1.0). These are games
   that take a different path: with seeds 3 and 8, two torpedo hits and no ship lost, against two ships in A; with
   seed 9, a tanker lost and the Victor getting away, against no ships lost and the Victor sunk in A.

**The gun and the magazine.** If the damaged Victor comes up and stays on the surface, the Perrys engage it with the
Mk 75, within 8 km. In A this happens in 2 seeds out of 10. With seed 4, a Mk 48 from the Los Angeles at 1168 s, then
561 rounds in the log, 196 of them hits, between 1287 and 4018 s, and at 5117 s a Harpoon from a Perry sinks it. With
seed 9, a Mk 48 at 1490 s, then 922 rounds, 445 hits, between 2802 and 5920 s, when integrity reaches zero (the rule is
in Volume 2, E4). The log counts rounds, ricochets included, and the magazine counts projectiles, of which there are
450 per gun against a submarine: with seed 9 the first Perry stops at 4035 s with 538 lines, and the other one fires
the rest. That her magazine ran dry is shown by the timing: projectiles fired aren't in the log. With the
interventions the gunfire shifts: with the false order they fire in seeds 4 and 10, and no longer in 9; with the
blast, only in 4. With seeds 1, 5 and 10 of A, the Victor sinks from the Mk 48 alone, 58 to 352 s after the hit.

Without an intervention, S5 always gives the same count: the A games are identical in all four experiments. NATO
launches 153.3 times per game on average, but the median is 4, from 2 to 926: the mean comes almost entirely from the
2 gun seeds, and doesn't describe a typical game. NATO's counter-detections average 3.7 (0 2 0 9 1 3 10 4 7 1). They
count the times a unit is detected while exposing itself, after at least 30 s of silence for that pair: not how many
enemies detected it.

### The spy over the horizon

The spy in S5 measured nothing, so the experiment was rerun where the picture matters to whoever is launching: scene
M3, “Over the Horizon” (`spia_oltre_orizzonte.m688v`). At war, south of the Faroes, a Slava with a Krivak and, 120 km
away, two Perrys and a Los Angeles, for 3600 s. On the 300 km grid the fast units can be heard: a solid contact with no
known position. The Pact doesn't launch; the AI captain's Los Angeles does, from long range (§12). Outcome 21 in 10 of
10, and no script orders the shooting. The Perrys have solid contact on the Slava between 83 and 135 s. Ten pairs,
build of November 6, 2026.

| | Without the spy (A) | With the spy (B) |
|---|---|---|
| P-500s launched by the Slava, total | 0 | 90 |
| First launch | never | 62 s, in all ten |
| P-500 hits, total | 0 | 56 |
| Shot down by the Perrys, total | 0 | 17 |
| Failed in flight, total | 0 | 10 |
| Reached end of run, total | 0 | 4 |
| Perrys sunk | 0 of 20 | 20 of 20 |

This time the effect is large and ten pairs are enough: all ten B games change in the same direction, and the
comparison separates them from A at 62 s, when the first P-500 appears. The first launch falls at 62 s because the
first picture arrives after the first step and the Slava takes its 60 s of targeting (ESTIMATE). The first Perry sinks
between 343 and 756 s, the second between 825 and 1335 s. Three P-500s have no end line. Without the spy the Slava keeps
all its missiles aboard: it hears, but over the horizon it doesn't know where to shoot. So what information is worth
depends on who receives it: nothing for the Victor of S5, everything for the Slava of M3. It is a purpose-built scene,
and its result doesn't carry over to the library missions.

### The Victor and the picture: M4

M4 puts a Victor III on patrol 40 km from a convoy with one Perry, at war, for 7200 s. There are two experiments, ten
pairs each (`quadro_m4_spia.m688v`, `quadro_m4_krivak.m688v`). In one the spy gives the picture to the Victor; in the
other an extra Krivak sees the convoy and reports it to the theater.

| | No intervention (A) | With the spy | With the Krivak |
|---|---|---|---|
| Outcome 21 | 10 of 10 | 10 of 10 | 10 of 10 |
| Seeds in which the Victor launches | 3 | 3, the same ones | 3, different ones (1, 2, 5) |
| Victor launches, total | 12 | 12 | 12 |
| Hits, total | 3 | 3 | 5 |
| Seeds in which the Perry sinks (the only ship lost) | 3 | 3 | 2 |
| Victor's first solid contact on the merchant | 113-235 s | same | 101-275 s |

With the spy, the game doesn't change in any pair. With the Krivak everything changes from the start, because it is
one more unit streaming its VDS and transmitting (a median of 81.5 transmissions per game), and ten pairs can't say
whether the Victor does better: the seeds in which it launches are different ones, and the gaps of 3 against 5 and
3 against 2 should be read as chance. In both series the Victor hears the convoy on its own before the data could be
of use. In M4 with the spy, in M4 with the Krivak and in S5 with the spy, in the seeds replayed after the reporting
rule (November 6), the radio data was never used.

**Where the picture helps a boat.** The 18 radio-plot check games (I02, I05, I06, I07, S03, S07, S08, S11 and S15, two
seeds each, November 6, 2026, with the scene dates) give 51 trips up to listen, 27 copy groups, a single piece of data
used and no launch on the data alone. There are 22 boat reports, all from antenna depth; from 3 Soviet transmissions
and 13 American or third-party ones not a single fix comes out, and the player receives no contacts from fixes. The
player is sunk once. Of these 18, only S03 and I07, seed 1, were replayed here, with the same outcome: the rest is the
November 6 measurement, not this build's.

## 11. Summary

| Case | Episode | Boat | Situation | The lesson | Chapters |
|---|---|---|---|---|---|
| S01 Vestfjord | E30 | 688 | exercise | search narrow waters before the noise | T3, T4, T11 |
| S02 Mining Ship | E03 | 688 | peace | stand guard from outside | T1, T3 |
| S03 Quarantine | E02 | 688 | crisis | the ping keeps the diesel down | T10, §8.2 |
| S04 Ivy Bells | E08 | 688 | peace | get in, stay still, get out | T2, T11, §8.1 |
| S05 The Cable Guard | E08 | Alfa | peace, crisis | you find a stopped boat with the ping | T3, T4, §8.1 |
| S06 Tankers | E26 | 688 | crisis | no shots before the order; fresh mines | T10, T11 |
| S07 Cork | P07, E09 | 688 | war | lay and leave | T11 |
| S08 Valona | E01 | Alfa | crisis | in a crisis, being there is what counts | T10 |
| S09 Aport | E21 | Alfa | peace | the datum goes stale | T3, T9 |
| S10 The Frigate's Cable | E19 | Alfa | peace | the baffles and the cable | T3, T10 |
| S11 Hold the Line | E14 | Alfa | crisis | the line is a wall | T10 |
| S12 The Hunter Group | E10 | Alfa | war | the short window; firing gives you away | T6, T7, T8 |
| S13 Outlaw Shark | dossier 27 | 688 | exercise | the data that goes stale, the TASM's ESM | T6 |
| S14 The Waiting Trailer | E13 | Alfa | peace | the lights, the VDS under the layer | T2, T10 |
| S15 The Anchorage | E11 | 688 | crisis | looking at night; hunted without a shot | T2, T10 |
| S16 The Ladder | E12 | Alfa | crisis | stepped ROE; surfacing as a choice | T10, T11 |
| S17 Under the Bow | E20 | Alfa | peace | never ahead of the bow | T3, T10 |
| S18 The Archipelago | E15 | 688 | crisis | zoned ROE, mines fired from ashore | T10, T11 |
| S19 Holy Stone | E05 | 688 | peace | up close, and the Crazy Ivan | T3, T10 |
| S20 Five Hundred Yards | E24 | 688 | peace | range has a price | T3, T5 |
| S22 The Long Way Round | E25 | Alfa | peace | you play for the others; the sprint frees no one | T3, T7 |
| S23 Two-Degree Water | E27 | Alfa | peace | you count the people saved | — |
| S24 Zero Depth | E06 | Alfa | exercise | whoever follows you is in your baffles | T3, T10 |
| S25 Boomer's Shadow | E23 | 688 | peace | long-term trailing, and not interfering | T10 |

S21 “The Baseline” (E28, *Baton Rouge* and *Kostroma*) is a proposed sheet that was not approved: it won't be built.
The case would be the hunt from the home side, with the ping driving off a 688 lying still in its baffles.

## 12. Status

- **Done:** the cases of the 24 historical missions built (S01-S20, S22-S25), with the numbers from their tests; the
  two episodes up close (E08 and E02); §9 and §10 replayed on 06/11/2026; the S22 sprint over twelve seeds, the run
  over thirty-six (§5).
- **To do:**
  - the “To try” items of §9: play them, and say what it takes to win the three originals;
  - figures over more seeds with a real player: S19 with the Crazy Ivan on, S14, S15, S16. The idle-player games of
    06/11, three seeds each, only say what happens to someone who does nothing.
- **Fixed in the missions on 03/11/2026 and not yet seen in play** (trailer-1):
  - S04: the ship that reaches the cable at about one hour of work is a calculation (10 km at 10 knots);
  - S11: the neutral ships' pings at the alarm are measured on a single seed: none before the alarm, one in the 400 s
    after, across all three ships (at 3180 s);
  - S20: the estimate on the MATE is measured on a similar geometry, without a game, and the path from the interface
    to the mission has no test. What happens at the SSBN's turns isn't tested. The AI captain doesn't log estimates,
    so the slide can't achieve that secondary objective.
- **Not verified:** S10, the Crazy Ivan Perry is ordered to 18 knots, with the classic model at 15.
- **Limits of the measurements, to keep in mind when reading §9 and §10:**
  - **The AI captain's long-range Mk 48** (known defect, not fixed): in M3 without the spy, the Los Angeles fires at a
    Krivak that is actually 103-109 km away, in 5 seeds out of 10, between 546 and 2433 s: 12 launches, 0 hits. It
    fires on the solution from its own TMA, and doesn't check the range against the contact. In M4 it happens in one
    seed, at 100-101 km, 0 of 2. It affects only the slide.
  - **The AI captain's TMA on the Los Angeles is not verified.** Over 40 seeds of SCENE5B, 99 estimates out of 103 are
    on nearby biologics and 4 on the Los Angeles, 3 of them off by more than 20°. The sample is small.
  - **Wire and ELF:** the AI has neither, not the boats and not the captain. It is a choice, and an asymmetry with the
    player (E6).
  - **The ASW aircraft on a fix:** in the 30 games measured, no fix sent out an aircraft; how often one goes out, and
    what it achieves, hasn't been measured.
  - **A Perry hears too much at 60 km:** a Victor at 3 knots, over 1817 m of water, is solid in 4 cases out of 5. That
    is generous, and it was already there before the 300 km grid.
  - **Civilian traffic beyond 30 km** stays at propagation level A, without the field. LOFAR, and therefore the
    analyzer, stays at level A for all sources, not only for that traffic.
  - **The magazine:** S07 changes in one seed out of three, without touching the figures in this chapter; S12, SCENE0A
    and S5 in none out of three. S15 and S19 with an idle player have no bursts; S11 and S13 weren't replayed: little
    change is expected, but it isn't proven.
  - **Scene M1 isn't what was expected** after the 300 km sonar. It isn't part of this chapter, but anyone comparing
    it should know: outcome 2 in 5 seeds and 21 in 5 (before, 6 and 4), NATO launches 0.7 on average (before, 0.1),
    the Pact's 2.5 (before, 3.5). The probable cause, fewer units taken for neutrals, which frees up the Harpoon, isn't
    proven.
  - **In M4** the Victor reaches solid contact on the merchant at 113-235 s: the expected range was 110-180 s, and two
    seeds fall outside it.
- The numbers follow the mission: if a mission changes, its row here must be reread together with its sheet in
  docs/17.
