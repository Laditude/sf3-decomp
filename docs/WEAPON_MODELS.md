# Weapon models: a character with weapons it has no animations for

A combat model holds one weapon's animations: a character's class row lists up to four weapon types (its weapon
slots), each with its own sub-model of the character's body, that weapon, its attacks and its three specials. To give
a character a weapon none of its models has, its body goes onto a model that has the weapon (a **rig**): the rig's
skeleton, animations and specials, the character's own parts. The weapon models page does this per character
(started 13 Nov 2026, the owner's design).

- `tools/randomizer/rigs.py` (+ `rigsurvey_core.py`): **the rig survey**, every combat model's skeleton, the roles of
  its parts and its proportions -> `Work/rigs/rigs.json` and review pictures.
- `tools/randomizer/weaponmodel.py`: **the fitting** (plan, build) and **the module** (a character's weapon grid,
  candidates ranked, a pack written).
- `tools/randomizer/weapontest.py`: **the test**, a pack's attack filmed in Beetle (a GIF). `--ranged ITEM` (16 Dec
  2026): Attack at range filmed: the slot wears ITEM, the item's row in RAM reaches from 2 squares only, the slot's
  specials are cleared (a SYNTHETIC test image; run it without `python -I`: PIL is in the user site-packages).
- `tools/editor/weapons_api.py`, `static/weapons.html`, `weapons.js`: **the page**, `/weapons` in the editor server.
- `makepack.py`: the pieces underneath (part transplants, folding parts, compacting textures, the limits).

## The page

Pick a character and a stage (U, P1, P2: the character's model at that tier). Every weapon type is a row:

- **its own** weapons (its class row's slots) filled in, ticked;
- every other weapon offers the **rigs** that hold it, of the same family, checked rigs first,
  then fully measured ones, then the closest in proportions ("fit": 0 the same; each measure against the height);
- picking a rig lists **its specials for that weapon** (the rig character's class row, that slot) and its animations:
  the rig's specials are the base the new model plays (a model holds the animations it has);
- **Preview** builds the model and shows it beside the rig and the character, with its polygons, texture bytes and mesh
  bytes against the limits (green within, red past), and any parts folded to fit;
- **rig** shows the rig's review picture (parts coloured by role, joints marked, measures); tick it once the roles
  and joints look right (`Work/rigs/verified.json`);
- **Build the pack** writes `Work/weaponpacks/<name>` with the ticked weapons (four at most: the weapon slots) in
  order, the character's own sprites; **Test in Beetle** films a weapon's attack (`Work/weapon_tests/<name>_<n>`).

The limits shown up front: 4 weapons; a model at most **512 polygons** (the defender limit: past it the scene crashes
when the character is attacked, `RANDOMIZER.md` "The combat polygon limits, measured"), **0x1C000 bytes of textures**
(a combat side's room: past it the last textures draw with other texels), **a 0x8000-byte mesh**.

**Families**: rigs are offered within a family, the body (humanoid, centaur; "other" none) and whether it flies,
from its class's movement type (Flying: a class row's +0x6A, a monster record's +0x41): **flyers** are their own
family as centaurs are (the owner, 14 Nov): Zero, Eldar, Fynnding, Primula, Thousand; Honesty a **flying centaur**
(the only one in the cast: nothing offered). Monster flyers: Birdman, Harpy, Wing Knight, the dragons and others;
flying centaurs: the pegasi, the Chimera.

## The survey (rigs.py)

The skeleton is the hierarchy stream: 0xFD opens a bone, 0xFE closes it, each part hangs on the bone open when it
comes, the weapon on the bone holding the weapon mount (marker 0x30, the first). At rest the parts lie assembled
(x across, +x the model's left, drawn on the viewer's right; y down, the floor about 0; z from the front, -z, back).
Bones without parts are common (a shoulder joint, the root holding pelvis and chest side by side).

- **Feet**: the lowest parts at the end of a chain of two or more parts. Of those, the legs are the **mirrored pair**
  (one each side, hung as deep, the same front-to-back place); a second pair a fifth of the height or more in front
  of or behind the first makes a centaur, if its legs part from the first pair's where the first pair's own legs
  part or above (a horse's four legs meet at the horse; a talon's spur behind its toe, Zero's, Eldar's, Fynnding's,
  parts from the toe at the ankle: two feet), and each is a leg of two pieces or more of its own (Primula's wing tips,
  one piece each, reach the floor behind her as mirrored as her legs; a pair of legs is taken before such a pair).
  Front to hind feet on the disc's centaurs: 0.27 of the height (the pegasi) to 0.72 (the Chimera). A robe's hem, a
  staff, a bow string, a stray part at the root reach the floor too (Grace, Hayward, Kate's arrow): they don't pair.
- **Floor**: the feet's bottom (the lowest mirrored pair), not the lowest part (Hayward's hangs 13 below his feet).
- **Legs**: from each foot up the bones with parts until a bone another foot or the head also hangs from (thigh, shin,
  foot; a centaur's hind legs have two shins). The first bone with a part above where the legs meet is the **pelvis**
  (a centaur's **horse**).
- **Spine**: from the common root of the feet and the head down to the head; its bones with parts are named once the
  arms are found: the **chest** is the one the arms hang from, above it the **neck**, below it the **waist** (on
  Masqurin the bone between chest and head is her collar).
- **Arms**: the heaviest chain hanging off the spine each side (by x), neither the head's nor a foot's, all of it,
  the last piece the hand. Of four pieces or more the **elbow** is the joint (a piece's top) nearest the middle of
  shoulder to wrist: above it a shoulder cap and the upper arm, below it the forearm and a second forearm piece
  (Hayward: cap 2.1, upper arm 2.5, forearm 3.2; named by order alone his upper arm was taken for a forearm and
  his rigs had no upper arms, 14 Nov. Hagane: upper arm, forearm, a second forearm piece). A one-part arm (Irene's
  staff arm) stays one. Legs: thigh, shin, a second shin (a centaur's hind legs, Zero's talons), foot.
- **An arm whose forearm is the weapon** (27 Nov): Kahn's, Irene's, Hera's, Frank's and Cyclops' fist-weapon slots
  (weapon types 50-52: cestus, glove and one more) hang the weapon from the elbow on a bone of its own: their forearm and fist are the
  weapon. Such an arm (two pieces or fewer, fewer than the other arm, the weapon's bone below it with no pieces of its
  own) is an upper arm; its **elbow** is the weapon's mount and its **wrist** a seam of the weapon nearest its middle
  (where a piece of its own starts: Kahn's glove fist at 3.8 of 7.4; or a ring of eight points or more: his cestus,
  forearm meeting fist at 4.25 of 8.65), the rig's `weapon_forearm` {side, cut, axis}. The fitting
  (jointfit.joints) moves that elbow to the mount bone's turning point from its keys (15 Dec 2026): the mount is at
  the elbow on Hera's and Kahn's (0.12, 0.25 off) but 3.84 down Frank's forearm, his glove reaching up past it to the
  elbow; fitted at the mount, a character's upper arm ran down to it and the weapon swung 1.6-1.8 clear of the upper
  arm in the attack (0.55 at the turning point; Frank's own glove 0.73). When the heaviest chains find
  fewer than two arms, each arm's side is taken by its top piece instead of its whole box, if the two mirror each
  other; there an arm stops at a piece lying apart and across the body. Kahn's left hand carries two pieces lying by
  his right shoulder at rest: by the box his left arm read as his right and his striking arm was lost (David and
  Produn on Kahn were blocked). The Hill Giant gains its second arm the same way; no other rig changed.
- **Extras**: every other part, by the main bone it hangs from: hair (head, neck), back (chest, waist: capes,
  quivers), hips (pelvis: skirts, belts), tail (horse), arm and leg extras; a part hanging from no main bone (Kate's
  skirt pieces under a bone of their own) by its height.
- **A two-piece hand** (15 Dec 2026): an arm's last two pieces are SF3's usual hand when the second starts inside the
  first and the first is at most half the forearm's length (from top to top): the back of the hand from the wrist
  ("hand") and the fist ("hand 2"), the wrist at the top of the first. Synbios', Julian's, Hagane's, Murasame's,
  Hazuki's, Spiriel's, Unoma's, Obright's left, 13 monsters'; Gracia's, Pappets' and Thousand's second forearm
  pieces are no hand. Read as a second forearm piece, a character's forearm ended at the fist while the rig's wrist
  bent above it: 1.6-1.8 apart over the attacks. The fist moves 0.4-0.8 against the back of the hand at most.
- **Shield**: a plate the size of a forearm or more (thin one way, broad the other two) of 12 polygons or more, on the
  forearm's bone or a branch of it: Synbios's, the only one on the S3 disc (15 Dec 2026; until his fists were known
  as his, the arm's chain ran into it and it was read as his left hand). The plates of 3-9 polygons on forearms are
  bow limbs (the Bow Knight's), sleeves or a book (the Sorcerer's, the High Priest's), Cerberus' paw: arm extras.
- **Points** (x, y, z at rest): head top, centre and bottom (neck); chest top, centre, bottom; waist; pelvis;
  shoulders, elbows, second elbows, wrists (each arm piece's top end); hips, knees, second knees, ankles per leg (a
  centaur's four: "hip front left"; a leg's top is its hip whatever its piece is called); a centaur's horse halves'
  centres.
- **Measures**: height, head height, shoulder and hip widths and heights, neck above shoulders, each arm and leg
  segment, whole arms, torso length, and the alignments the fitting needs: **chest over hips z** (Kate's +1.2: her legs
  stand forward), chest over hips x, chest off x, head off x, head over chest z, shoulders over hips z.
- **Complete**: the points fitting needs are all there (head, neck, chest, shoulders; a humanoid's hips, knees and
  ankles). Incomplete rigs say what's missing and come last in the lists.

Survey of the S3 disc (GS-9203, 14 Nov 2026): 564 models. The cast's 384 sub-models: 308 humanoid (245 complete), 61
centaur (all complete), 15 other; 180 monster models (132 humanoid, 108 complete; 13 centaur; 35 other). The cast's
characters: humanoid at some tier 48, centaur 9 (Arthur, Campbell, Cybel, Dantares, Donhort, Honesty, Justin, Waltz;
Hazuki's first tier's third slot). Primula is winged, not a centaur (to 14 Nov she read as one). Not humanoid or centaur (roles by hand when wanted): Penn, Penko and Pendolf's round forms, Ratchet, Turk,
Rollie (a beast), one of Gracia's and Spiriel's tiers. Partly measured on purpose: seated models (Jade, Harold tier
1: no arms on the body), one-part staff arms (Irene, Hera), Kahn's unarmed arm (a separate model).

## The fitting (weaponmodel.py)

**Weapon gear** (both models): the parts missing from any of the character's other weapon slots that hang on the arm
or from no body bone (Kate's bow limbs, which her crossbow slot lacks; her flying arrow; Justin's and Waltz's bows).
What changes on the back or hips is the body's (Kate's quiver), except on a model that holds nothing and has no
weapon part: its weapon is its back (Zero's, Eldar's, Fynnding's Wing slot: the wings). Found from a first survey
whose arms stop at three pieces, so a bow in the hand isn't read as more arm; a model whose first survey places
nothing, or whose "gear" would be most of it (Rogan's third slot), has none. **A part reshaped, not missing**, is the
body's (`rigs.reshaped`, 15 Dec 2026): where every other slot has a part at the same place and of the same size
(centres within 0.03 of the height, each side within 30%), it is the body cut again per weapon, mostly a fist shaped
to each grip. As gear those were left out of the body: Synbios fitted to another rig had no fists and his shield was
taken for his left hand, and an arm short of its fist ended a piece early, every joint read one up (Hayward's right
arm: his shoulder cap, upper arm and forearm read as upper arm, forearm and hand; Edmund's, Honesty's, Masqurin's,
Syntesis' P2 arms both sides). Changed with it (`Work/rigs/rigs.json`, the one before kept as
`rigs_2026-12-15_before_hands.json`): Synbios 12 sub-models, Julian 12, Grace 9 (her robe's pieces), Obright 9 (his
left fist), Edmund 6, Honesty 6, Masqurin 6, Hayward 3, Syntesis 3, Cybel 2, Robby 2; none of them was ticked as
checked. The wings stay Zero's, Eldar's and Fynnding's Wing slot weapon (the back rule above).
**A whip in the arm's chain** is weapon gear (`rigs.whip_tail`, `rigs.body_survey`, 15 Dec 2026): Pappets' whip
hangs from his right hand on bones of its own (the handle and 11 segments, 40 units ahead of him). He has one weapon
slot, so nothing told it apart, and the survey read his right arm along the whip (an "upper arm", "forearm 2-6", the
"hand" at z -41): every rig placed his arm there and scaled his body to it (the owner saw him "severely wrong" in the
552 films). The rule: on an arm chain, 6 or more pieces past the last one the other arm mirrors are a whip (no other
cast member or monster has over 4: a fist or a two-piece hand). The second survey, the whip left out, takes nothing
centred on the middle for an arm (his hair outweighed his right arm). Changed with it (`Work/rigs/rigs.json`, the one
before kept as `rigs_2026-12-15_before_whip.json`): Pappets P1 and P2 only; his builds lost the whip's 70 polygons
(the best-ranked rigs: P1 sword Julian 466, spear David 454, axe Leon 467, bow Kate 494; P2 sword Julian 477, spear
Produn 466, axe Leon 478, bow Bernard 518). **A lone piece on the middle is no arm** (`centred_arms`, the default
since the review of 15 Dec 2026, `Work/runs/agents/2026-12-15_centred_arms_review.md`): for every rig it changed 37 more.
Gracia's P1 hair had been her right arm (her builds put her hair on the rig's right forearm and her right arm in its
chest), Robby's back plates his (on the rig's right arm, his own right arm in the chest), monster 0's hat, monster 17's
head, the gunners' top bar (53 Metal Gunner, 102 Dark Gunner, 205), the arms of 57 (Skull Mage), 60 (Sorcerer) and 132
(High Wizard) ended across the body; Harold's
and Jade's rear piece was their only "hand", hair or a beak the only "hand" of Gracia's P2, Penko, monsters 13, 118, 201.
Kept as before (`rigs.CENTRED_ARMS_KEPT`): monster 52 (Mega Loader: its arms reach in to the middle), 192 (Tiamat) and
198 (Baby Dragon: small front arms), where it was worse; Harold until the owner answers his question.

**Plan**: each rig part with a main role gets the character's part of the same role and side; the character's main
pieces the rig lacks merge into the nearest it has (no waist: into the chest; a second forearm or shin into the
first; a centaur's hind thigh and shins into a one-part hind leg, Primula's); the character's extras merge into the
rig part their region's piece went to (hair into the head, pauldrons into the upper arm, a skirt into the pelvis,
even when the character's own waist went elsewhere: Kate on Zero). The rig's weapon and weapon gear stay, the
character's own weapon gear is left out (14 Nov: Justin and Waltz kept their bows beside the new weapon), and so
are one or two parts lying mostly below its feet at rest, which its own animation lifts into place (Hayward's and
Bernard's quiver: on another rig it would hang through the floor; more than two is a hem, Gracia's robe, and
stays). The rig's other parts fold to one point and one flat polygon, the point nearest the body's upright middle
(a wing's root, a bow's grip), hidden in the body, except **a ranged rig's store** (the survey's `ammo`,
`rigs.ammo`, 15 Dec 2026): the back or hip pieces only its ranged slot has, kept because its shot draws from them:
the four archers' quivers (Garosh's, Hayward's, Bernard's lie below their feet until their animation lifts them to
the back; Kate's on her back), Jubei's shuriken pouch. Only ranged slots: elsewhere such pieces are clothing cut per
slot (Rogan's skirt strips) or a flyer's folded wings. **Two-piece hands**: the character's fist goes with its hand onto a rig's one-piece hand; a one-piece hand onto a
rig's two-piece hand goes on the fist where the fist's bone carries the weapon (the grip stays in it), else on the
back of the hand, which turns at the wrist (on the fist of Synbios' shield arm Hayward's left wrist stood 1.34 open,
on the back of the hand 0.22), its top at the rig's wrist either way. **The character's shield is left out** (the owner approved
Synbios without it on the archer and Cestus rigs, 14 Dec 2026; whether a shield goes along to other weapons is open).

**A rig with no pelvis part** (`prepare_rig`, before the plan; Kate's tiers 1-2 and Pappets', the only ones) gets one:
one point at the hips' middle and one polygon on the bone its legs hang from, filled by the character's pelvis, every
part after it in the hierarchy numbered one higher. Kate's legs hang from bone 19, which carries no part (her skirt
panels hang on bones of their own below it, each swinging): the character's pelvis went into her waist, which turns
with her chest, and stood up to 2.2 off its thighs over her animations (Synbios, 14 Dec 2026); on bone 19, 0.06.
`generate()` and weaponanim's rig recipes call it.

**Placing** (humanoids; Medion on Kate's rig taught each rule, 13 Nov):

| Parts | Placed | Why |
|---|---|---|
| chest, waist, neck, head, their extras | on the rig's shoulder line, centred (x 0), scaled by the heights' ratio | by one shoulder the head stood off the middle; by its waist or by the rig's head it stood high or sank |
| each arm and leg piece | its top end on the rig's joint (shoulder, elbow, wrist, hip, knee, ankle), turned from the character's segment direction onto the rig's, stretched along the bone to the rig's segment (between half and twice the body's scale), across it the body's scale; hands and shoulder caps turned, not stretched; feet stay flat | the rig's animation bends at the rig's joints; unturned, a limb that hung differently at rest came apart from the next when animated (Brigit, 14 Nov); scaled whole, a long rig segment made a thick limb (Hedva's forearms on Hagane's) |
| each limb, across | moved across (x) to where the character's own chest or hips put its shoulder or hip; the rig's weapon and gear on that arm with it | on the rig's shoulders Hedva's arms (shoulders 3.8 apart on Hagane's 6.2) hung off her chest and Hayward's (9.2 on Synbios' 6.7) sank into his. Across only: a swing forward or back turns about that axis, so the joint holds |
| arm and leg extras | with the limb piece they lie nearest | |
| pelvis, legs | moved front to back so the hips stand under the chest as on the character's own model | Kate's legs stand 1.5 forward of her chest: Medion's top half looked behind his legs |
| a piece whose joint the rig lacks (a second forearm, a one-part hind leg, no elbow) | with the piece above it, or the body at the top of the limb | |
| the forearm on a rig's weapon-forearm side | put in the rig's weapon above its fist (each weapon part list cut at the wrist, the polygons beyond it kept), fitted from the rig's elbow to its wrist; the hand there and their extras left out. On Hera's rig (`WHOLE_FOREARM`, plan `forearm='whole'`) the weapon stays whole and the forearm and hand there are left out | the owner's way for David and Produn on Kahn (27 Nov): Kahn's fist in place of their right hand. Hera's Cestus whole (the owner, 15 Dec: cut, Synbios' forearm and her 3.1-long glove read as two forearms); with `weapon_from` her Cestus replaces the built weapon list, so it is whole on any rig |
| centaur on centaur, one skeleton | as they lie | the knights' horse (Arthur, Campbell, Cybel, Dantares, Donhort, Justin, Waltz, the Bow Knight and most horse monsters: joints within 0.10 of the height of each other's) |
| centaur on centaur, another skeleton | like a humanoid: the upper body on the shoulder line, the horse by its halves' middle, each leg piece on the rig's joint, turned | as they lay, legs came apart when the other skeleton's animation bent them (Campbell on Primula, 14 Nov, before she read as winged); Honesty's, the Chimera's, Cerberus', the Durahan's are 0.13 and more off |

**Build**: the replaced and folded parts are folded first (the mesh stays small on the way), then each rig part
replaced by the character's parts merged into one, textures compacted (unused out, identical ones once). If the mesh
would pass 0x8000, the kept gear farthest from the weapon folds too, one part at a time, and the report says which
(Kate's quiver for Medion: 502 polygons, mesh 0x7D88).

### Joints (jointfit.py, 14 Dec 2026)

The owner on Synbios fitted to the archer and Cestus rigs: "Synbios's limbs are somewhat disjointed from his body in
the archery poses, and in the claw poses they're very detatched", then "I can still see some empty space between
Synbios shoulders and arms". Every key of a bone turns it about one point j (T = j - R S j: a bone's parts lie in the
bind's model space), and the survey's joint points are not those points. Three causes, measured:

| Cause | Measured | Seen as |
|---|---|---|
| the rig survey's joints off the rig's turning points | 0.3-1.7 (Hera's hips 1.72, Garosh's shoulders 0.6-1.3) | each piece turned about a point beside its top and swung off the piece above: 1-2.5 at his joints over an attack |
| the character's survey joints off its own turning points | Synbios's shoulders at the top of his pauldrons (y -20.8); his keys turn his arms about (2.5, -19.2): 1.6 lower, 0.9 in | his arms hung from the pauldrons' tops and swung out from his chest like a door on a top hinge |
| the fitting's moves (each limb across to the character's width, pelvis and legs front to back) | dx up to 1.1, dz up to 1.5 | the rig's turns about its own joints pulled the moved limbs away |

`weaponmodel.build(..., joints=True)` (the default; humanoid on humanoid: centaurs as before) then:

1. **Joints from the keys** (`jointfit.joints`), both models: shoulder, elbow, wrist, hip, knee (not the ankles: a
   foot's keys carry moves of their own, the feet stay flat by the survey) = the point the bone of the piece below
   turns about, least squares over every key of every timeline, held toward the survey's point by 0.05 per key (a
   key weighs (2 sin(turn / 2))^2, 0.1-0.5 for 20-40 degree turns: a hold of 0.3 at first pulled every solve 20-40%
   back to the survey's point). Along a direction no key turns about the keys can't place it: for the character,
   whose left and right pieces mirror each other (boxes within 0.5), the two sides are solved together, held toward
   each other mirrored (0.1), so that direction comes from the other side before the survey (Synbios's sword arm
   swings mostly about x; his survey's left wrist lay at his shield, y -7.48). A solved point further than 1.5
   outside its piece's box is distrusted and the survey's kept. `test_jointfit.py` checks the solves on made-up
   keys (no disc).
2. **The moved limbs turned about their moved joints** (`conjugate`): every bone of a limb the fitting moved by D
   (an arm (dx, 0, 0), a leg (dx, 0, dz), the pelvis (0, 0, dz)) gets T' = T + (I - R S) D in every timeline: the
   rig's motion, about the character's shoulder or hip.
3. **The trunk held** (`pin`): the waist (chest piece on the pelvis piece), neck (head on chest) and shoulders (upper
   arm on chest: a rig's own shoulder bone, Garosh's pauldrons, slid the upper arm off the chest) meet at every key
   frame of the bones involved; the bone keeps its turn, its position follows the piece it hangs from. Closing the
   waist lowers the upper body where the fitting stood it above the pelvis (up to 1.8 on Hera's rig). World
   transforms are full matrices: Kahn's root stretches to (1, 1.25, 1.4) in a squash, and a (position, quaternion,
   scale) per bone was off by 2-4.5 there.

The report's `joints` lists both models' moved joints, how many bones were turned and the pins. `jointfit.gaps()`
measures the largest gap at each joint over every key frame (a check; the build doesn't run it). Over every
timeline, before -> after:

| Model | Shoulders | Elbows | Hips | Knees |
|---|---|---|---|---|
| Synbios on Garosh:1:1 (bow) | 2.44 -> 0.06 | 1.55 -> 0.36 | 0.71 -> 0.45 | 1.11 -> 0.44 |
| Synbios on Kate:1:1 (bow) | 2.11 -> 0.00 | 1.44 -> 0.48 | 1.69 -> 0.06 (*) | 3.38 -> 0.27 |
| Synbios on Hera:1:3 (Cestus) | 1.79 -> 0.06 | 0.79 -> 0.34 | 2.86 -> 0.07 | 0.40 -> 0.06 |
| Synbios on Frank:1:3 (Cestus) | 2.03 -> 0.06 | 0.85 -> 0.29 | 0.83 -> 0.58 | 2.32 -> 0.54 |
| recipes.json: Leon Katana on monster 120 | 3.90 -> held | 1.28 -> 0.18 | -> 0.33 | 2.09 -> 0.43 |
| recipes.json: Produn Glove on Kahn:2:2 | 3.08 -> held | 0.75 -> 0.11 | 0.58 -> 0.06 | 0.83 -> 0.08 |
| recipes.json: David Cestus on Kahn:1:3 | 3.45 -> 0.07 | 1.46 -> 0.38 | 1.35 -> 1.38 | 2.11 -> 1.17 |
| recipes.json: Garosh Halberd on monster 66 | 4.06 -> held | -> 0.56 | -> 0.51 | 4.18 -> 1.73 |

(*) with her rig's pelvis part added (`prepare_rig`, above); before it, 2.11 -> 2.25. Across, the body's middle is
the survey's (its geometry, alike both sides), not the solved joints' middle: those can lie unevenly (a sword arm
that turns about one axis only), and Medion's head on Kate's rig stood 0.44 off the middle by them (15 Dec 2026).
Ankles are left out of the table: their gap is the rig's own foot keys' (Frank's 4.2-4.4; inside the boot shaft).
The batch (batch.json) is unchanged: its humanoid recipes start from the character's own model, its centaurs are
not fitted by joints.

### Pieces on bones of their own: placed as at rest (`rest_places`, 15 Dec 2026)

A model's points are stored in their own bone's frame (drawn at o_b + M_b p). The plan merges some of the
character's pieces into a rig piece while each keeps a bone of its own in the character's model (hair, capes, a
tail, a back plate, fingers). `put_parts` then drew such a piece in the main piece's bone frame, as if the two bones
were one. Gracia's P1 hair strand floated 7 units off her head, Frank's tail lay full-size on the floor beside him,
and Kahn's big fist was a flat block in front of his chest.

`rest_places(donor, drig, pl)` reads the character's Idle (first frame; a loadable Idle from its own chunk) and gives
each such piece p -> A p + t, with A = M_m^-1 M_b and t = M_m^-1 (o_b - o_m): the piece where it sits at the
character's rest, in the main piece's frame. The bone's scale is kept: Frank's tail is drawn at 0.6 at rest
(determinant 0.216), and Kahn's fist is small. Normals turn by A with its columns made unit length, then by the fit's R.
Left as they were:
- pieces hidden at rest (determinant under 0.01; none were found in the cast);
- pieces that would move less than 0.25 units.

`build(..., rest=True)` uses it for humanoid characters (`jointfit.humanoid`); `rest=False` builds as before.

| | |
|---|---|
| The owner's answer | "A)", the look for every humanoid build (Modelling tab, 15 Dec; Work/incoming/open_questions_2026-11-14/answers_111.md) |
| Evidence | Pictures of 34 characters (own model, before, after) in Work/runs/agents/2026-12-15_strand_fix/pictures; report 2026-12-15_strand_fix.md |
| How many builds change | 82 of the 90 buildable character tiers change; 76 move by 3 % of their height or more |
| Polygons | No count changes |
| Byte check | The code gives the pictures' builds byte for byte, all 90 tiers |

## Specials

The new model plays the rig's animations, so its specials are the rig's for that weapon: the page lists them along
the row (Kate's bow: Ice Arrow, Hypno Arrow, Drain Arrow). Giving the character those specials (its class row's
specials for the slot) belongs with its stats, not the model; the pack's character.json names the rig for each model.
Still open: whether the character should keep its own specials for a new weapon (only possible between rigs of one
skeleton) or take the rig's by kind.

## Recipes (weaponanim.py)

A character's model for a weapon is kept as a **recipe** (`data/weapon_models/recipes.json`), built from the discs when
a pack or a build needs it, never as model bytes: `python tools/randomizer/weaponanim.py OUT [--names] [--tiers]`
writes a pack per character and stage (`OUT/<name>_<stage>/<name>`, the model in weapon slot 1) and `report.json`.
The first eleven are the owner's list of 26 Nov 2026 (each recipe holds the owner's note as `spec`, then `status`
complete (the owner confirmed it) / ready / draft / blocked and `notes`). On 26 Nov the owner confirmed Marky,
Campbell, Robby and Uryudo complete; the others need more work (low priority, modelling questions in chat). A recipe:

- **base**: `{"own": slot}`, the character's own sub-model of that slot (skeleton, animations, specials), or `{"rig":
  key, "gear": [parts]}`, its body fitted onto another model (the fitting above). A monster has no weapon part list:
  its weapon is body parts, named in `gear` (the Destonia Soldier's halberd is part 10, the Rin Ninja's katana part
  17), and the rig is surveyed without them, so its arm reads right.
- **weapon_from**: the sub-model whose weapon part list replaces the base's (`"Medion:{t}:3"`, `{t}` the stage, the
  nearest the donor has). The weapon's geometry lies in the mount's frame (the grip at the origin, the blade along
  -z), so it fits the host's hand (its mount, 0x30) as it fitted the donor's; the tip (0x11) and grip (0x10) markers
  move with it; the donor's textures are appended and the old weapon's dropped. `weapon_align: "tip"` puts the
  donor's tip at the host's mount: Kahn's cestus and glove are his forearm and fist, mounted at his elbow with the tip
  at the fist (Rock's hammer-fist). `weapon_align: "elbow"` (forearm weapon onto forearm weapon): each mount bone's
  turning point to the other's, the host's mount moved there (Hera's Cestus on Frank: at his mount it began 3.2 below
  his elbow; the survey then cuts it at her wrist, 3.25, as on her own).
- **anims**: `{"Special 1": "Special 2"}`, that animation plays the other's definition (frames, distance, commands:
  hits, freezes, sounds); one the model lacks is added (a monster rig's specials, Item, Magic). Definitions loaded on
  demand share their chunk: `x8view.fix_loadable` pairs the records and the directory's entries again.
- **distance**: a definition's distance.
- **new_anims**: a motion made new, written as an on-demand chunk of its own (`add_motion`): every bone held in a pose
  (Idle by default) but one, whose position (an offset from its rest place) follows a path of keys; hits and dust at
  frames. Harold's charge: his hull (bone 1, the parent of all his parts but the projectile's bone 0) forward 60 and
  back. Packed with x8model.pack, it decodes (X014's scheme) to the keys written.
- **weapon_flat** `"fit"` (`flatten_textures`, 16 Dec 2026, the owner's 1A for Harold): when the textures are over a
  side's 0x1C000, the weapon's most even textures (none a body part draws; the least colour variance first) are drawn
  as flat colour, their average over the texels that are not transparent, one at a time until the textures fit; the
  texture is then left out (`compact_textures`). A flat polygon keeps its sort bits, loses option bit 2 (texture),
  takes the model's own flat VDP1 mode (Harold's 0x4C4) and direction 4. Harold's P1 Anchor: one 16x11 texture
  (variance 0.2) as colour 0xB020, textures 0x1C160 -> 0x1C000; the pictures show no change; P2 needs none.
- **flight** (`add_bone`, `add_flight`, 16 Dec 2026, the owner's 1A for Unoma): a thrown weapon. `add_bone` puts a
  bone under the mount bone that carries the mount, grip and tip markers (so the weapon part list, drawn at the
  mount, rides on it), its keys the identity in every timeline (resident and on demand): the weapon is drawn where it
  was in every animation (0 units moved). The bone is the mount bone's last child, numbered by its place in the
  hierarchy, and the bones after it move up one with their key tracks. `add_flight` makes the animation as a new
  on-demand chunk: the motion's keys copied to `hold_from`, held while the weapon is away, played on from
  `hold_to` after the catch; the added bone's keys every frame. `carry` is the bone that throws: the weapon passes
  to it at frame 0 with the grip it had then, leaves it at `release` with its turn and keeps that turn, its tip up in a
  parabola `arc` units above the straight line to `to` (its tip at the hit, `out` frames on), then straight back to
  that hand (`back` frames), and passes back to the mount bone over the last `blend` frames. The hit (command 6) at
  the arrival, the definition's `distance` given. Unoma: in his Item motion it is his other hand (bone 6) that rises
  above his head (his weapon hand stays at his waist), and his hands are together at frames 0 and 55, so the anchor
  passes to bone 6, leaves it at frame 28 while it rises, goes up 45 to Robby's hit point (his tip -180.5 forward
  at -17.8 high, distance 187: Robby's own) at frame 44 and is caught at 64; 75 frames; 28 bones, 512 polygons.
  Robby's own anchor flies out level and comes back in an arc (52.9 high); the owner asked for the reverse.
  The look approved 16 Dec 2026 (answers 116: "Rising hand, keep one turn"): the anchor keeps the turn it left
  his hand with (Robby's turns end over end).
  In the game (weapontest `--ranged 0xD8`, Work/weapon_tests/2026-12-16_unoma_throw): Attack at range plays, the
  anchor arcs onto the target (the hit as the anchor lands) and comes back into his hand; complete.

What the first round found:
- Marky's Stun Palm (Special 2) is her rod attack's window (frames 70-175) with a freeze; Special 3 already played it.
- Harold's projectile is his weapon part, flying on bone 0, a bone of its own (Robby's anchor shot too): a weapon swap
  changes the projectile. Unoma's weapon is mounted on his hand bone, which carries the hand: a thrown anchor needs a
  bone of its own added under the hand and a track for it in all of his animations (built 16 Dec: `flight` above).
- Kahn's striking arm is not body parts (his weapon list is his forearm and fist; lists 2-3 his unarmed arm): the
  survey finds one arm, so nothing can be fitted onto him yet (David, Produn blocked).
- Robby's mesh has three part lists; the swap works on the lists (x8model), not on makepack's two-list rebuild.

### Converted animations (animconvert.py, 15 Dec 2026; named retarget.py until 16 Dec: tools/port has a retarget.py of its own)

`animconvert.convert(host, src, aid, pairs, pivots, attach, scale)` puts the source skeleton's animation on the host's
(the owner's A for Turk: the Minotaur's swing, monster 30, on his own model, rider and other animations).

- **Pairing:** bones are paired by survey role and side (`pairs_by_role`: pelvis, chest, head, thigh, shin, foot,
  upper arm, forearm, hand), plus the two bodies' roots.
- **Turns:** a paired bone takes the source bone's turn from its rest (Idle, first frame) in model space:
  D(f) = R_s(f) R_s0^-1 and M_h(f) = D(f) M_h0. It turns about its own joint (`jointfit.solve`, held toward the
  survey point), which stays where its parent holds it.
- **Root travel:** the root moves by the source root's travel times `scale` (Turk: his height over the
  Minotaur's, 62.4 / 39.1).
- **Unpaired bones** keep their rest keys and follow their parents.
- **Riding roots** (`attach`) are carried with the bone they ride on: Turk's rider (root 23) on his head (22),
  and his spare claw (root 40) in his right claw (20).
- **Floor:** frames where a body piece would go lower than its lowest point at rest are lifted (`floor`). The
  Minotaur's legs bend backwards, and Turk's went 5.9 under the floor at the strike.
- **Commands and distance:** the commands (hits, dust) come from the source's definition. The distance is 0, so
  X014 places the sides by the model's reach at the hit (`x014_place`, 0x060892C8: a definition's distance, when
  not 0, fixes the gap instead).
- **Where the keys go:** into the host animation's own on-demand chunk, starting at its start frame, so the
  pairing by first key holds.

`swap_weapon` adds a weapon part list to a host that has a mount but none (Turk: his anchor is his claw, body
parts).

Turk's limits: he is 511 polygons and his mesh is 0x76EC of the 0x8000 buffer, so a held weapon needs the 552
switch, and the weapon must fit 0x914 bytes of mesh and 41 polygons.
- No weapon fits for the Knife (every one 35 polygons, mesh 0x4FC over), the Mace (the smallest 0x18 over), the
  Staff (Gracia's, 54 polygons) or the Whip (no model holds one as a weapon part).
- For the Sword only Produn's fits, and for the Rapier only Edmund's; the other swung types have several.

**Status (15 Dec 2026, 22:50):** the owner chose A for the look and A for the size (Modelling tab, answers 111 and
112). Turk's recipes are generated by the `convert` rule (below). `weaponanim.build` takes a recipe's `convert`
(`animconvert.by_survey`: the conversion as in the approved pictures, byte for byte), a candidate list in `weapon_from`
(the first whose weapon fits the mesh buffer and 552 polygons) and `weapon_scale: height` (`scale_weapon`: the
weapon part list and its grip and tip markers scaled about the mount by his survey height, 62.4 without his
rider, over the holder's). 10 types build at P1 and P2, 529 to 551 polygons, with no problem but the over-512 one
(in only with COMBAT_POLYS_552): Sword (Produn's, x2.50), Rapier (Edmund's, x2.30), Blade (Rogan's, x2.23),
Katana (Jubei's, x2.40), Halberd (Cybel's, x1.85 / x1.89), Axe (Rock's, x2.01), Tomahawk (Rock's, x2.47), Rod,
Wand and Ankh (Grace's, x2.18). The Knife and Mace recipes end in "no Knife fits" / "no Mace fits" (the mesh
buffer); the Staff and Whip get none.

## Generated recipes (weaponbatch.py)

The owner's rules (29 Nov 2026), in `data/weapon_models/batch_rules.json`; `tools/randomizer/weaponbatch.py` writes
`data/weapon_models/batch.json` from them and the survey (never edited by hand: a recipe in `recipes.json` for the
same character and weapon wins), built like any recipe (`weaponanim.py OUT --recipes .../batch.json [--no-packs]`;
a generated recipe's pack goes under its weapon, `OUT/<weapon>/<name>_<stage>`):

- a weapon class's types share its motions: Knife, Sword, Rapier, Blade, Katana; Lance, Spear, Halberd; Axe,
  Tomahawk, Mace. A character with one type of a class gets the others by a weapon swap on its own model of that
  class (its Knife, Spear or Tomahawk model when it has one, else its first of the class);
- a staff user (no sword, lance or axe of its own) gets every type of the three classes on its staff model (Rod when
  it has one), as Marky's Blade on her Rod;
- a gauntlet wearer (`fist` in the rules: Robby's Anchor) gets every type of the three classes held in its
  gauntlet's fist (`weapon_align: fist`, `weaponanim.hold_weapon`, the owner's A on 15 Dec 2026). The gauntlet
  stays, and the donor's weapon part list is merged into it with the donor's mount (its grip) at the fist: the
  middle of the fifth of the gauntlet's points furthest from the elbow (the mount bone's solved pivot). The
  weapon turns with the gauntlet in the character's own animations: Robby's spinning arm in Attack close and in
  his specials. The tip marker moves to the new weapon's tip. His Axe recipe in `recipes.json` (Rock's axe,
  confirmed 26 Nov) is held the same way. Robby P1 and P2: 22 builds of 480-501 polygons, none over a limit;
- a character with a converted animation (`convert` in the rules: Turk, the owner's A + A on 15 Dec 2026) gets the
  rule's types (every melee type but Lance, Spear and the fist weapons) on its own slot with that animation
  converted (the Minotaur's Attack close), the weapon in its mount scaled to its height; `weapon_from` lists every
  holder whose weapon parts leave it within 552 polygons, nearest in height first, and the build takes the first
  that also fits the mesh buffer (Turk: 12 recipes, 10 types that build);
- the weapon comes from the holder of that type nearest the character in height (a taller model's weapon comes out
  oversized: Ratchet's anchor on Harold); lances come from centaurs, the only holders;
- humanoids only (centaurs: their own rule, below), and only slots with a weapon part of their own: 80 of S3's
  character slots hold the weapon as a body part (Edmund's knife and mace, Spiriel's halberd and mace, Kate's bow).

First run (29 Nov, S3): 176 recipes (staff 119, swords 47, lances 4, axes 6), 422 builds, 409 within the limits;
13 are 1 to 9 polygons over 512 (Marky's Knife, Sword, Katana, Tomahawk; Isabella's, Primula's, Rogan's Knife).
Not filmed: the owner tests them in bulk.

**Centaurs** (the owner's rule, 29 Nov; being built): a centaur's new melee type (swords, lances, axes; not fists)
takes its motions from one of Durahan, Varlant, Franz, Dantares, Cybel, Donhort or Arthur, a new ranged type from
Justin, Waltz or the Bow Knight, chosen at random (fixed per character and weapon); the sources left over go at random
to the SF1, SF2 and Gaiden centaurs when they are modelled. The monster sources have no Item or Magic: those come
from the character's own model, bone by bone by role; specials copy the attack. Honesty (flying) is not covered yet.

## Item colours (weaponcolour.py)

The owner, 1 Dec 2026: each weapon's model in its item's icon colours, the metal, the handle and the trim, and the
details that stand out, within the limits; colours first, shapes later; the icons take precedence over the items
workbook's colour notes; no see-through blades. Swords first, then (same day) every weapon type.
`data/weapon_models/item_colours.json` holds a spec per item (the items workbook's ids, 213 items: S3's and the S1
imports; not the planned items without an id, nor SF3X's Test Blade) with its model type and: blade, blade2 (the
blade's +y bevels: a crystal's two tones), tip, fuller (the blade's middle), guard, jewel, grip, pommel. What a key
colours per type:

| Types | blade | grip | guard | jewel | pommel |
|---|---|---|---|---|---|
| Sword, Rapier, Blade, Katana, Knife | blade | handle | cross-guard, tsuba | guard centre | pommel, end |
| Lance, Spear, Halberd | head | shaft | socket, fittings | | butt |
| Axe, Tomahawk, Mace | head | haft | fittings | | butt |
| Anchor (Ratchet's, Robby's, Turk's) | the iron fist, the top | | its band (cuff) | | |
| Claw, Glove, Cestus (forearm and fist) | claws, studs | glove, gauntlet, wrap | straps, plates, cuff | | |
| Rod, Ankh, Staff | head (crook, loop) | shaft | collars | | butt |
| (Rod: `inner`) | the panel's plate | | | | |
| Wand | metal fittings | shaft | | gem | butt |
| Arrow, Quarrel, Shell (the projectile) | head | shaft, body | fletching, fins | | |
| Shuriken | the star | | | | |

`python tools/randomizer/weaponcolour.py IMAGE OUT --survey SURVEY [--types Sword ...] [--icons DIR]` writes a review
sheet per type: every model of the type in its roles' false colours (blue blade, brown grip, gold guard, magenta
jewel, orange pommel, as they are: keep), the commonest model as it is, then every item on it (the other models take
each item too, into report.json's logs; `--every`: every item on every model, a row each). SURVEY lists the distinct
weapon models (type, sig, rig survey keys: **slot 1 is the first sub-model**, `sub_models()` index 0; the first sword
sheets of 1 Dec read index 1, the Rapier).

- **The anchors, each holder's own shape** (the owner, 2 Dec: they differ to fit the models; `--every`): the icons
  draw a fist, a cuff (the band's colour, rivets) and a top (the fist's colour). Ratchet's two (a mech arm: tier 1
  061b48ba, tier 2 7ac451fc): top, band, fist. Robby's (605b4740, both tiers: his rocket forearm, the projectile on
  bone 0, so a rest-pose render shows it at his hip): end caps and cones the fist's colour, the six-sided barrel
  (textures 6, 9, 13, 15) the band's. Turk's is built into his body (no weapon part: `body` in weapon_roles.json,
  `body_group`, `apply(..., body=)`): his right forearm's armoured sleeve (part 15: plates and rim strips, textures
  78-94, the fist's colour, the major one; the wrist wrap, textures 95-96 and polygon 21 on texture 13, the band's,
  the trim: the owner, 2 Dec; the skin and inside kept), the claw (part 17) and its copy at the weapon mount (part 36)
  the fist's; the same parts and textures on both tiers, 511 polygons, so colours only (texture 13, which his leg
  wraps share, copied: +160 bytes). Robby's copies 16 textures the body draws too (+7,824 bytes), Ratchet's +1,872
  (tier 1) and +400 (tier 2); all within the texture room.

- **88 distinct weapon models** in S3's 23 weapon types (`Weapon.sig()`: shape and materials). Wing, Beak, Horn, Talon
  and Whip have no weapon part (the weapon is the body: Zero's wings, Pappets's whip), nor some sub-models of other
  types: their 24 items are not coloured. The archers' bow is their body too: the Arrow, Quarrel and Shell weapon
  part is the projectile, and the icons draw arrows and bolts, so the projectile takes the item's colours.
- **Roles by geometry** (`Weapon.roles(type)`): the weapon lies in its mount's frame, the striking end toward -z (or
  +z: held the other way round, as Hazuki's katana: the side with more polygons past the grip). The grip: thin
  polygons (under a twentieth of the length) across the origin; else a thin material on both sides of it within 1 (a
  shaft with a gap at the hand: Masqurin's rod); else the nearest thin ones not of a metal-looking material (a blade
  can start at the hand: Edmund's rapier, Jubei's katana); joined by the thin ones of their materials along the axis.
  The blade: the materials reaching the far end, or metal-looking (saturation under 0.3, value over 0.3, a texture by
  its mean) on the striking side of the grip's middle (an axe head round the haft's end). Past the grip's other end
  the pommel; the rest guard (a pyramid guard's centre triangles the jewel: the Rapier's).
- **Overrides** (`data/weapon_models/weapon_roles.json`): by type and material (`c:<colour word>`, `t:<texture>`) or by
  model (sig) and polygon or material, where geometry can't tell: the fist weapons (laid along y, the skin kept:
  Irene's flat 0xB678, Kahn's and Hera's textures, Frank's and the Cyclops's), the wands' gems, Gracia's staff (her
  long shaft behind the hand), Primula's wand, the anchors (grey fist, coloured band), the arrows', bolts' and shells'
  materials, the shuriken (one textured polygon).
- **Textures** take their polygons' commonest role's colour by brightness (`_tint`). A texture the body draws too
  (Horst's and Obright's axe haft, Robby's anchor) is copied for the weapon first (+its bytes: 960 for the haft), so
  the body keeps its own. Textured weapons get one colour per role: no two-tone, fuller or tip there.
- **Item details** (the owner, 2 Dec):
  - `paint`: the icon's picture of a part drawn onto its textures: `{role, from, to, w}`, from (the part's grip end)
    and to (its far end) in icon pixels; each texel's place on the part (bilinear from its polygon's corners, the
    VDP1 flips honoured) maps to the icon along from-to and across the part's width (`w` icon pixels, or "fit": each
    slice's own centre and width found in the icon's pixels, which follows a curved blade). Background pixels are
    skipped; the texel's own brightness shades it a little. The Battle and Chaos Blades' blades.
  - `project`: `{from, to, roles, head, scale}`, the icon as the whole weapon's side view (`Weapon.project`): from
    (the butt end, the grip side) and to (the far end) in icon pixels; the icon's head found from its pixels (where
    the picture reaches more than 2 pixels past the haft's width from the line, on the side that reaches further) and
    the model's head from its geometry (blade polygons wider than twice the grip), fitted piecewise along the line
    (butt to head, head, head to the far end) and across it by the widest point (icons draw heads larger than the
    models'); a head on both sides of the shaft (the double axes) takes the icon's one head on each side (|y|). `head`
    overrides the icon's head span (the Evil Axe: its gold hook at the butt read as head). Every axe (head, fixings,
    haft: the icons draw the head at the bottom), the Battle Hatchet's head (roles blade, tip). Strip textures
    (under 3 texels a side) are skipped: Rock's and Leon's axes shade every head face with one 8 x 1 strip, so they
    take the colours only (detail there would need textures of their own: bytes in their packs).
  - `runes`: `{colour, role, where, step}`, rune-like glyphs (3 x 5 texels, `RUNES`) in a row along each texture's
    long side, centred across it: where "centre" (the textures across the blade's middle) or "faces" (every texture
    at least 7 x 10). Icons draw runes as a few dark pixels; drawn on from the icon they read as blotches (the owner,
    2 Dec). The Steel and Rune Blades, the Rune and Ultra Tomahawks' heads.
  - `mirror`: true, the head's blade copied to the other side of the shaft (`Weapon.mirror`: the blade's and tip's
    polygons wholly on one side, past 1 unit, mirrored across y = 0; the back spike stays, inside the new blade). The
    Halberod (the Bishop's): +8 polygons, the halberd models 454 and 495 (limit 512); on a Bishop's own rig (weapon
    batch) about 420-440.
  - `shape`: `{head, handle}`, the head past its base scaled out from there and the handle behind the hand toward it,
    normals again (the Gale Lance, the UK translation's "Nelson Lance", confirmed by the owner 2 Dec: head 1.35,
    handle 0.55).
  - `gem`: `{colour, t, size, on}`, an octahedron round the head near its base (+8 polygons; Gungnir's gold gem);
    `on`: the role it sits on. `shape: "gaps"` (`Weapon.gaps`): a mace's jewel between its flanges (8 flanges at 45
    degrees): four flat diamonds facing out in alternate gaps, at t across the flanges' span and `size` of their
    reach, +4 (Rogan's mace sub-model 509; an octahedron, +8, would be 513). Radial diamonds in the gaps (the first
    try) are edge-on or behind a flange from every side; the core coloured reads as a stripe (and on Leon's runs below
    the flanges). The Geo Hammer (owner, 2 Dec).
  - `cap`: `{colour, f}`, a pyramid guard's point turned into a jewel, flush with its faces (`Weapon.cap`): each face
    meeting at the point where the blade leaves the guard cut across f (0.4) of the way to its base, the part above
    the jewel, +1 polygon a face (the rapiers' six-faced cone +6, Spiriel's rapier sub-model 503; Edmund's four +4).
    The Final Rapier (owner, 2 Dec: "replacing the upper end of the guard"; an octahedron above the point first, which
    stood off it). The rapiers' `jewel` role, one triangle of the cone, is too small to see.
  - `inner`: the item's jewel colour (owner, 2 Dec): on a model's inner part (role `inner[:plate role]`: a rod's
    panel) the jewel's texels (`_tint_inner`: saturated, and of another hue than the plate's when the plate is
    coloured) take it, the plate its role's colour; without an inner part, a `stud` where weapon_roles.json places
    one: a four-sided pyramid on a face, +4. Without an item `inner` the inner part takes its plate's colour. The
    gloves are parked (owner, 2 Dec: tackled at the end; the Pretty Glove's jewel reverted): weapon_roles.json keeps
    the studs' places on Irene's, Kahn's and Hera's fists (the back, the side away from the thumb; Hera's 488 with
    one), and Frank's and the Cyclops's glove draw a green jewel on their band (polygons 5-8) that an `inner:<role>`
    would recolour; mapping their rims and band as Irene's (tried 2 Dec) showed that jewel on every glove item.
  - `bands`: `[{to, colour}]`, sections of the shaft below the head (`Weapon.bands`), each from the last's end (the
    head's first) to `to`, a fraction of the shaft's length: every shaft face cut across at each band's end, +1
    polygon a face a band (Justin's and Waltz's flat arrow and quarrel 1, Jade's and Harold's three-finned ones 3:
    Harold's quarrel sub-model 505, so two bands at most). The arrows' short band under the head (Steel, Robin, King,
    Moonlight, Breaker: 0.15) and the quarrels' sections read from their icons head to tail (owner, 2 Dec): the
    fletching is the guard, so a band the icon draws on the shaft is a band, not the guard's colour.
- **Tomahawk hafts**: the disc's three textured tomahawk models (Obright/Horst 60a6fc62, Rock e47f0b44, David
  c68e5362) have four haft faces on four textures; the geometry found one face as grip and three as guard (wider than
  the grip limit), so the haft took the guard's colour. Overridden in weapon_roles.json (those faces: grip).
- **Ratchet's shells**: tier 1's (b38a096c) and tier 2's (a16007ef) are the same 36 faces in the same order (a wide
  block, a neck above and below, a wedge along one side); the geometry gave tier 2's wide block the head's colour
  (blade, tip: its top) and tier 1's side wedge (the owner, 2 Dec: the shell's tip along the top). Tier 1 takes tier
  2's roles face by face (weapon_roles.json).
- **The rods' inner panel** (the owner, 2 Dec: "missing their interior designs"): every crook rod has a flat
  three-polygon panel at x = 0 below the crook, two-sided (attribute byte 0, the plane flag, 1: SGL draws both sides;
  the review render culled it as facing away until 2 Dec, so the sheets never showed it). Masqurin's and Grace's
  (fb081b33, 0062cc33, 8f0c6122; Noon and Uryudo share 0062cc33) are textured: a red jewel with dark spokes on a grey
  plate. Syntesis's, Hedva's, Marky's, Isabella's and Brigit's (eb51344f, 843c592d, b1dee609) are one flat colour, no
  jewel. Role `inner` (weapon_roles.json, by model and polygon; geometry read it as blade or middle and took the
  crook's colour): an item's `inner` (the icon's gem: red, blue, purple, green) colours the jewel's texels (saturation
  over 0.4, `_tint_inner`) and the plate takes the blade colour by brightness, spokes kept; the flat panels take
  Grace's jewel first (the owner, 2 Dec: every rod shows one): weapon_roles.json `graft`, the donor's attribute words
  and textures (Grace:0:1's 8 x 2, 24 x 7, 24 x 9: +800 bytes, read from the disc at build time) onto polygons of the
  same corners (`_graft`, `_add_textures`; apply's `sub` reader); Marky's rod sub-model, the fullest, 0x1B270 of
  0x1C000 texture bytes. 0 polygons. Other two-sided parts the sheets hid until then, coloured all along: the rapiers'
  cup guards, the wands' wings, the maces' flanges, Frank's and the Cyclops's claws, Gracia's staff head, Marky's
  ankh, a katana guard face (single-colour textures or flat: no design lost).

- **The disc's sword** (weapon slot of type Sword, 11): 18 of S3's 20 sword sub-models (Synbios, Julian, Medion,
  Eldar, Fynnding, Zero, Rogan; every tier) carry one sword, the same 31 flat polygons in the same order, two colours:
  the blade 0xE318 (0xC210 on the bird men) and the hilt 0x98C6 (0xB527 Synbios tier 2, 0xB508 Fynnding tier 2).
  Weapon frame (the mount, 0x30, at the origin; blade along -z): blade z -2.42 to -20.9, 2.5 wide (y), 0.44 thick (x),
  a hexagon in section: a flat middle face each side (y +-0.51 at the base, +-0.4 at -18.45; 40 % of the width), a
  bevel each side of it to the edge; the point four faces; guard a bar z -1.59 to -2.52, y +-2.17, x +-0.46 at the
  middle to +-0.18 at the ends (each flat side two faces meeting at y = 0); grip z -1.74 to 2.54; pommel 2.54 to 3.48.
  Produn's sword (both tiers) is his own: 19 polygons, a textured blade (8 polygons), a box guard, a grip.
- **Roles by geometry**, not polygon order: the blade is the colour group reaching the point (textured polygons one
  group), its faces touching the point the tip, its flat faces square to x the middle; the grip the thinnest polygons
  across the origin; past the grip's end the pommel; the rest guard (a pyramid guard's centre triangles the jewel: the
  Rapier's).
- **Costs**: colours, the fuller on a blade with a flat middle (recoloured), two-tone bevels and the tip: 0 polygons.
  The jewel: a bar guard's four side faces each split where the band's edge lies (`jewel_band`, 22 % of the half
  length each side of y = 0), +4 polygons, the surface unchanged (coplanar parts, no overlap: the centre sort can't
  misorder them; a patch laid on a face would vanish at angles). A four-faced (diamond) blade's fuller, as the Rapier's,
  is +2: each side's two faces become edge, strip, edge, the strip tapering to the point (`fuller_width`).
- **Totals with the jewel** (the heaviest case): Rogan 511 (stock 507), Medion Champion 500 (mesh 0x7E50 of 0x8000),
  Synbios Champion 497; Produn 464 (no jewel or fuller: textured blade, box guard). Limit 512 (the defender crash).
- **Textured blades** (Produn's): its own textures (none the body shares) take the blade colour by brightness; no
  fuller, bevels or tip there.

### Handover to the decomp (when the colours are agreed)

X014 picks a combat model per character, tier and weapon slot, never by item: `x014_model_of_unit` (0x06098AC8)
returns unit*16 + tier*4 + x002_export64(unit) (the slot of the equipped weapon's type); `x014_weapon_pose`
(0x06098BB4, export 81, table 0x0609A9E0 {pack, item, pose}, 6 bytes, -1 ends) is the only per-item lookup and gives
the pose only. So every sword a character holds draws one model. Wanted: a per-item hook at the combat model load.

- **What it writes**: after a side's sub-model is loaded (mesh chunk 2 in RAM), the weapon part's polygon colour words:
  the mesh header's fourth u32 is the weapon part record (6 u32: points, count, polygons, count, attributes, vertex
  normals); each attribute is 12 bytes {u8 plane flag, u8 sort|options (0xC3: Gouraud, near clip, centre sort), u16
  texture, u16 draw mode (0x04C4), u16 colour, u16 Gouraud table, u16 type (4 polygon, 2 textured)}; the colour at +6
  is RGB (0x8000 | b<<10 | g<<5 | r), lit by SGL (Gouraud from the vertex normals). Writing 31 (35) halfwords per
  load: no disc read, no load time.
- **Data**: per item 8 colours (blade, blade2, tip, middle, guard, jewel, grip, pommel; 16 bytes) from
  item_colours.json (absent keys resolve as weaponcolour.apply does: tip -> blade2/blade by side, middle -> blade,
  jewel and pommel -> guard); per sword model a role per weapon polygon. The shared sword's, by index: 0, 6 blade2
  (+y bevels); 2, 8 blade; 1, 3, 7, 9 middle; 4, 10 tip (+y); 5, 11 tip; 12, 15, 16, 18, 29 pommel; 13, 14, 17, 19
  grip; 20-28, 30 guard; 31-34 jewel (the builder's split, appended). The builder knows every model's roles
  (`Weapon.roles()`), so it can write a role table per model (or into a spare attribute bit, if SGL ignores one: to
  check) for models it builds (packs, weapon swaps).
- **Every type**: the same hook for every weapon part; the role table per model is the builder's (88 disc models,
  `Weapon.roles(type)` with the overrides). Many weapon parts are textured (Blade, Axe, Tomahawk, Mace, Anchor, Staff,
  some wands, claws and gloves): their textures need tinting by role at load (in RAM before the VDP1 upload: the
  weapon's textures are small, the tint a multiply per texel), or per-item tinted copies in the pack (load time).
- **Per-item shapes, gems, mirrored blades and painted textures** are more than colour words: a lance with its own
  proportions, a gem or the Halberod's second blade is its own weapon part (points, polygons), a painted blade, axe
  (`project`) or rune-written head (`runes`) its own textures. A hook would load the item's
  own weapon part or textures (from the pack, at combat start: a small read) instead of recolouring.
- **Body weapons** (Turk's anchor): no weapon part, so the hook recolours body parts 15, 17 and 36 of his slot 1
  sub-model (their attribute records, the mesh's part table) and tints his textures 78-96 and 110-113 by role (and the
  copy of 13 for the wrap's third face); the data is the same 8 colours per item plus that part list
  (weapon_roles.json `body`).
- **Decisions for the hook**: (1) bake the jewel split into every sword model (+4 polygons each, Rogan 511 of 512) or
  only where it fits; (2) textured weapons: tint at load, or leave them; (3) items without a spec keep the model's own
  colours; (4) the Rapier's fuller (+2: its diamond blade becomes six-faced) baked into every rapier model or not.

**Status (4 Dec 2026, branch weapon-colours):** built as the Weapon Colours Quality-of-life item (ENGINE_NOTES "Weapon colours"): the colour words of every weapon part's flat polygons, the weapon's own textures tinted by role in VRAM (decision 2: tint at load), Turk's anchor by its body records, S1's own items by their registry ids. Not in the hook (the owner's choices, per-item models): the jewel split, the rapier's fuller, shapes, gems, mirrored blades, painted textures, runes (decisions 1 and 4 stay open: the hook does not add polygons); items without a spec keep the model's own colours (decision 3).

## Not yet

- Packs of characters from outside S3 (their models are in packs, not on the disc): the survey reads disc models only.
- The promoted stages in one pack (the page writes one stage; build each stage in turn).
- Lighter models for defending (a second sub-model for side 1; X014 would have to load it).
