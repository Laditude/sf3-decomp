# Replicating S3's head style: technique log

The rules to follow are in `docs/ART_STYLE.md` (the style guide); this log keeps what was measured and tried, and
why, in the order it happened.

How the combat models' heads on the disc are built, and how `tools/randomizer/headmodel.py` copies each trait for
heads made from nothing (makepack: a stage's "head": {"new": spec}). Each entry says what we measured on the disc,
the technique and its spec option, the values that worked, and how it was checked. Newest entries at the end of
each section. Measuring tools (scratch, not in the repo): a per-polygon dump of a head part (how far each point
stands off the skull, sort byte, double-sided flag, which points are shared) with a numbered wireframe over a lit
render, and a sheet of the same heads from eight angles at one scale.

References studied so far: Synbios U and P2, Julian U, Medion U, Masqurin P1 and P2, Grace P1; all 59 cast heads
front-on and from below, and close up Grace, Hazuki, Isabella, Jade, Honesty, Spiriel, Primula, Waltz, Dantares,
Arthur, Pappets, Hera, Harold, Kate, Hayward and Noon (5 Nov); for faces and eyes
every party member's head front-on at tiers 0-2 (scratch eyestudy.py, measure.py: face outline, neck, eye boxes
and pixel classes); 25 heads front-on scaled to one eye-line-to-chin distance for their features (feat.py,
eyecmp.py); the front hair's lower edge of Medion, Synbios and Julian (fringe.py).

## Budget and structure

- **Polygon count** (2 Nov 2026). Disc heads are 93 to 106 polygons in the head part (Synbios U 94, P2 97,
  Julian 104, Medion 96, Masqurin 93 plus a 20-polygon ponytail part). A model may not pass its base's own total
  or 483 (ENGINE_NOTES: more hangs a combat), so a new head on Synbios P2 must stay at 97.
  *Technique:* aim at the base's own head count; spend polygons on the face and the hair's outline, not on what the
  camera hardly sees: the crown and the underside fans pair their triangles into quads, and the neck's back face
  is left out when the nape covers it. Per-stage spec overrides (the recipe builder's "head_stage") trim a stage
  that has less room: Ian's P2 head drops its top blades and headband tails (107 to 97); with Medion's fringe
  (113 polygons) his P2 head also drops the side blades and makes four of its six locks single triangles.
- **Flat versus textured** (2 Nov). About three quarters of a head's polygons are flat-coloured (attribute mode
  0x4C4); the face is 20 to 26 textured ones (0x4AC), each with its own small texture, 8 to 64 texels wide.
  *Technique:* skin cells of the skull lattice within 60 degrees of the front are textured; everything else is
  flat. Each face polygon's texture is sampled from one front-view painting through the polygon's corners (VDP1
  maps a texture's corners A B C D, top left clockwise, onto the polygon), 18 texels a model unit. On a face
  copied from the disc (below) the textured cells reach 95 degrees, as the disc's do (26 textured polygons for
  Mars, the count of polygons unchanged).
- **Lighting does the shading** (2 Nov). Hair is a single flat colour on every reference (Synbios one brown,
  Julian one orange); its light and shade come only from gouraud over the faces' angles.
  *Technique:* one hair colour per head; shape the geometry so the light breaks on it (see Facets).

## Skull and face shape

- **Narrow pointed jaw** (2 Nov, superseded below). Our first fix only scaled the jaw line's width (0.86): the
  chins came out too angled, with little cheek.
- **Head size** (2 Nov, measured front-on, unlit, one scale). Synbios's face is 3.0 units wide at the eye line,
  1.9 from there to the chin, 4.2 from the top of the hair to the chin. Our first skull (4.4 wide, 4.8 tall) made
  a face about 4.25 wide over the same 1.9: too wide and too tall for its lower face.
  *Technique:* the skull's default size is 3.2 x 3.9 x 3.5 (width, top to chin, depth); the eye line sits at 0.53
  of the height.
- **Face outline: Synbios to Julian** (2 Nov; the user set these two as the bounds of an acceptable jawline).
  Measured as the face's width at fractions of the way from the eye line to the chin, over its width at the eye
  line (the textured and skin polygons, the ears left out):

  | | 1/4 | 1/2 | 3/4 | 0.9 | eye line to chin |
  |---|---|---|---|---|---|
  | Synbios (slim) | 0.97 | 0.86 | 0.65 | 0.27 | 0.64 |
  | Julian (full) | 0.99 | 0.97 | 0.53 | 0.22 | 0.62 |
  | Medion, Murasame, Kate, Isabella, Hazuki, Marky, Syntesis | 0.97-1.03 | 0.84-0.95 | 0.59-0.68 | 0.23-0.31 | 0.66-0.77 |
  | our first Mars | 0.96 | 0.74 | 0.50 | 0.30 | 0.57 |

  The cheeks stay full to about halfway down and the face then tapers fast to a small chin; ours lost the cheeks
  early and the lower face was short.
  *Technique:* the outline is a profile between those two (SLIM and FULL in headmodel.py); "jaw" picks a point
  between them (0 Synbios, 1 Julian, 0.5 the default) and the jaw line's columns up to the ears are put on it.
  Mars 0.25 now measures 0.94 / 0.99 / 0.67 / 0.30, eye line to chin 0.70; Ian 0.55, Pyra 0.65, Karry 0.4.
- **No neck in the head part** (2 Nov). The disc's head parts end at the chin: Synbios's lowest point is a stub
  0.2 units below his chin, Medion's lowest point is his chin. The body's collar or scarf brings the neck, which
  where it shows is about 0.6 of the face's width. Ours had a neck 0.6 units long below the chin, a third of the
  face's width, and stood it on the host's lowest point (its chin), lifting our chin about 1.2 units.
  *Technique:* the head is placed by its chin on the host head's chin (makepack `chin_anchor`: the lowest of the
  front-most points of the head's lowest quarter); the neck is a stub 0.3 units below the chin, 0.64 of the skull's
  width across, hidden in the collar.
- **Face shapes copied from the disc** (2 Nov; the user: the face shapes, jaws and cheeks, can be replicated;
  eyes, mouths, hair and ears carry the personal details). Seen side by side at one eye-line-to-chin scale, the
  disc's textured face is a broad mask: a flat band across the eyes reaching the sides of the head (half-width
  0.84 to 0.9 of the eye line to chin on Synbios, Julian, Medion, Murasame and Syntesis), its lower half a wedge of
  triangles to the chin, the jaw running straight back under the ears. Ours stopped at 60 degrees, so the hair at
  the temples crowded the eyes and the face read narrow.
  *Technique:* "face": a disc character's name (or {name: weight, ...}). makepack reads that head's face
  (headmodel `face_ref`: its textured polygons and the flat skin ones in front of the ears, scaled to its eye line
  to chin, the eye line where its eye whites' texels are) and the face lattice's points from row 2 down, within 95
  degrees of the front, are put on it (`Head.fit`): along the ray from the middle of the head at the eye line, the
  face's farthest crossing; where the ray misses (the jaw line under a narrow chin) the face's nearest point, if
  within 0.2 of the eye line to chin; both sides meaned so the face stays symmetric; several faces weighted. The
  disc face's eye line goes on ours, its eye line to chin on ours, its front at the eye line on the skull's. The
  texture painting is unchanged (it maps through each polygon's corners), the hair grows from the fitted points,
  and the head is placed by its fitted chin. Mars: half Synbios, half Medion; Ian: Medion (his chin now as pointed
  as Medion's; before the nearest-point fallback it stayed wide, 0.78 and 0.5 of the eye line's width at 3/4 and
  0.9 of the way down against Medion's 0.68 and 0.3); Pyra: Marky; Karry: Syntesis. "jaw" stays for heads without
  a "face".
- **Ears stand out** (2 Nov). Synbios's ears are large single quads angled out and back.
  *Technique:* "ears": {"type": "human", "size": 1.35} (one double-sided quad each); elves take a two-triangle
  ear (light and shade halves).

## Hair

- **Shell over the skull** (2 Nov). Julian's hair is a faceted cap over the head, cut off above the brows; on
  Synbios the top is covered by large irregular triangles.
  *Technique:* lattice cells above a hairline (rows of cells from the crown, set per column group: front, temple,
  side, back) are hair, their points grown out from the head's middle ("volume", 1.14 to 1.24).
- **Facets** (2 Nov). The disc's shells are irregular, so the light breaks across them.
  *Technique:* "facet": every other column of the shell pushed out, its neighbours in, giving ridges that run
  down from the crown like locks. 0.07 for Mars and Ian. Alternating by row as well striped the back of the head
  across: columns only.
- **Spikes are pyramids** (2 Nov). Synbios's spikes are three-sided pyramids (three triangles sharing a tip,
  their base hidden in the shell), up to twice the skull's radius long.
  *Technique:* "spikes": [{"at": [degrees, height], "dir": [x, y, z], "width"}].
- **Blades, not cones** (2 Nov). Those pyramids' bases are long and narrow: a point toward the tip and a wide end
  trailing behind, so each spike sweeps from a broad root into a long point. Ours, on an even base, stood up like
  cones and read as a hedgehog.
  *Technique:* "root": the base's length behind the spike's foot (half-widths). Mars's side blades: width 0.24,
  root 0.55, swept back and out.
- **Fringe** (2 Nov). Synbios's fringe is pyramids hanging from the hairline with their tips in front of the face
  below the brows; Julian's shell edge is cut into points over the forehead.
  *Technique:* "locks": two triangles folded along a ridge (or one flat one, "ridge": 0) from the shell's hairline
  to a tip just in front of the face, sort byte 0xC1 (the nearest corner's depth) so they draw over the forehead.
  Tips at 0.5 of the head's height, 0.12 out (superseded below: they covered the eyes).
- **Fringe clear of the eyes, as Medion's** (2 Nov; the user: Ian's eyes were covered, his fringe should resemble
  Medion's; read on 5 Nov as covering eyes being the fault, which it was not: the fault was his fringe reading as
  a block over them, see "Fringes over the eyes"). Measured in face units (x of the half-face at the eye line; height from the eye line, 0, to the chin,
  1, negative above): Medion's front hair ends at -0.48 to -0.55 right across the forehead, above his brows, with
  the parting a shallow point in the middle; his side locks hang at x about 1.0, beside the eyes, down to +0.25 to
  +0.44. Synbios's fringe tips stop at -0.4 to -0.66 over the face and reach the eye line only at the sides (x 0.68
  to 1.0). Our locks' tips were at -0.19, the eyes' tops at -0.15.
  *Technique:* fringe tips no lower than 0.36 of the head's height (about -0.36, just above the brows) within 45
  degrees of the front; anything longer hangs at 70 degrees or more, outside the eyes (their outer corners are at
  about 53 degrees). Ian: four short points over his headband (moved up to 0.24-0.31, above the brows as in his
  art) and two locks at 86 degrees down to 0.7; Pyra's and Karry's front locks shortened the same way, their long
  ones moved out to 72 degrees, and their temples' hairline raised a row so the hair no longer covers the outer
  halves of the eyes.
- **Back hair over the neck** (2 Nov). Synbios's back hair comes down to a point at the nape, hiding the neck;
  ours showed a bare square neck from behind.
  *Technique:* "nape": a fan from the shell at the nape to a point below it, angled in toward the neck ("in":
  0.75; straight down it stood out as a ledge). One triangle for Mars, two for Ian.
- **Framing strands** (2 Nov). Julian has long pointed locks hanging at the sides of the face down to the jaw.
  *Technique:* blades pointing down at the temples (Ian: at 88 degrees, height 0.42, width 0.36, root 0.3).
- **Long hair** (2 Nov). *Technique:* "curtain": a strip from the shell round the back, flaring out, with jagged
  ends and alternating strand colours ("stripe"). Used for Karry; not yet compared with a disc reference.
- **Hair traced lock by lock** (30 Nov; the owner: the SF3 cast drafts relied on hairstyle templates, the shell,
  curtains and locks giving every head the same masses; Palsis's centre parting squares off the sides of his hair).
  *Technique:* "clumps": each mass of the art's hair a strip along a spine of points [deg, y, out] over the head
  (headmodel.hair_point: out from the head's axis a quarter of H below the point, past the face's own planes;
  below "hang", 0.62 H, straight down), its width across the spine (a last 0 a point), a roof along it ("ridge":
  two polygons a step) or flat (one), "near" over the face, "mirror". Hair combed straight back: points by x on the
  front or back half ([x, y, out, "f"/"b"], deg_x), so each strand keeps its line over the crown. Long hair has no
  shell under it ("shell": false; the clumps are two-sided, so through a gap the far clumps' backs show, as on the
  disc's heads). Palsis: from the parting, over the forehead's corners to the temples (out 0.28 to 0.34), there out
  to a corner with two flat wisps, then straight down to 1.6 H. Benetram: a bob of three clumps a side and one
  behind, close about the head (out 0.18 to 0.22), turning in at the jaw ("hang" 1.0, so its ends follow the jaw in),
  his fringe arching over the circlet (out 0.12 to 0.13 there). Garvin and Tyrin: five strands combed back by x
  (0, +-0.3, +-0.6) and hanging behind. Conrad and Fiderit keep the shell as their short hair, clumps for the
  forelock, tufts and swept locks.
- **Hair as solid masses** (1 Dec; the owner: the round-4 hair read as long strands, bits missing at Palsis's;
  Benetram's side hair missing, his fringe to be shorter and wider; Conrad's fringe closer to the head and angled
  down; the Scholar's beard a single thick line along the chin with long sideburns and swept-back hair; Fiderit
  close-cropped, hair and beard; Karna's circlet round her hair, not her forehead). *Technique:* "masses": columns
  of points ([deg, y, out] or [x, y, out, "f"/"b"]) from root to tip, side by side, every column the same count,
  joined into one two-sided sheet (one polygon a cell); "mirror" joins the twin where the first or last column lies
  on the middle (deg 0 or 180), apart otherwise (Palsis's parting: both halves rooted on the parting line, so they
  meet); "facet" pushes every other column out for lock ridges. Palsis: 9 columns of 5 (32 polygons), the corner at
  64 degrees and 0.36 H then straight down to 1.55-1.62 H. Benetram: the bob 9 columns of 5 from the crown to the
  jaw (out 0.04 at the crown, 0.21-0.23 at the cheeks, 0.12 at the turned-in ends), the fringe 7 columns of 3,
  temple to temple (66 degrees), its tips jagged over the circlet's top (0.26-0.32 H). Tyrin, Garvin: combed back,
  7 columns of 5 from the front hairline over the top to the back and down (24 polygons). Scholar: the mane 7
  columns of 5, the sideburns 2 of 3 a side to 1.3 H, the beard one row from 0.9 H in the middle and 0.8 at the
  sides. Karna: the band at 0.16 H, where the lattice is her raised hair all round, with a red jewel on its front
  ("jewel"). Hairline "behind" (95 to 135 degrees) for the strip behind the ears the masses do not reach.
  Polygons: Palsis 91, Benetram 101, Scholar 111, Tyrin 83, Garvin 83, Fiderit 94: every pack within its limit.
- **Polygon room for the head** (30 Nov). makepack warns above 483 polygons a sub-model (the base's own count if
  more): every weapon slot's model with the new head must fit. Edmund's second weapon adds 72 polygons and his robe
  bands 14 to 26, so heads on Edmund get about 100 to 125 (Palsis 99, Conrad and Scholar 111, Benetram 125);
  Fiderit on Campbell 114 (Campbell's third slot 492). The 30 Nov drafts before the clumps were already over
  (Palsis 506, Benetram 518, Scholar 516, Conrad 484 in slot 2), not reported then.
  *Technique:* ridged clumps where seen close, flat ones where hair hangs or lies behind, "shell": false under long
  hair, beards of one row ("rows" 1, "segments" 4 where short), moustaches "flat" (one row, its edges stood off
  the face), no ears where the hair covers them. Scratch hairlab.py prints each head's pieces and the over-limit
  warnings of every slot.

## Bands and gear

- **Headband as Julian's** (2 Nov). Julian's headband is painted across his forehead textures and built as flat
  polygons only where it passes over hair.
  *Technique:* "headband": {"y", "height", "colour", "tails"}: painted into the face canvas; flat quads just off
  the lattice over the hair cells, each column's points taken along the lattice's own edges so the band sits on
  the shell where a point was grown and on the skin where it was not; two tails from a knot behind. A ring of gear
  round the whole head (headgear.py's band) instead stands off the face.

## Face painting

- **Eyes** (2 Nov, first pass). An almond of white, the iris in bands from dark to light, the pupil and a highlight
  (drawn on a layer cut to the almond), a heavy upper lid. They came out too round and tall, with too much white.
- **Eyes as the disc draws them** (2 Nov). Studied on every party member's head rendered front-on (an eye texture
  alone is no guide: each is painted for its own polygon's shape; Synbios's are squashed flat in the texture and
  stretched on the face). On the young human and elf faces (Synbios, Medion, Kate, Isabella, Hazuki, Marky,
  Spiriel, Murasame, Harold, Syntesis):
  - shape: wide and low, about 0.6 to 0.7 as tall as wide; a nearly flat top under a thick dark upper lid that
    runs past the outer corner into a flick with short lashes; the inner corner a little lower; the lower lid a
    short light stroke on the outer half, or none;
  - iris: big, about half the eye's width, filling its height (cut by the upper lid), dark under the lid and light
    below, a darker rim;
  - pupil: narrow and upright, about 0.4 of the iris's width;
  - highlights: one large white one high on the iris, often a small one low on the other side;
  - white: only small wedges either side of the iris, shaded under the lid;
  - size and place: each eye about 0.27 to 0.34 of the face's width, centred about 0.6 of the way out from the
    middle; the brows thin, well above;
  - pixel counts inside the eyes (white / iris / dark): 4-14% / 50-77% / 18-46%; our first eyes 18% white.
  - Masqurin's eyes are a different, painted style (brown, soft, no heavy lid): an older-looking elf variant.
  *Technique:* "eyes" defaults now follow that: x 0.58, y 0.53, w 0.6 (half-widths), h 0.15 (of the height),
  iris_w 0.5, a flat-topped outline, the lid band thickening outward with a flick and two lashes, the iris's top
  three tenths shaded under the lid, a narrow pupil, highlights high and low, the whites shaded under the lid.
  Both eyes' highlights on the light's side.
- **The eye textures as stored** (2 Nov; laid out by number as SF3 Editor's texture atlas shows them, scratch
  atlas.py and eyeascii.py). One texture holds a whole eye on Synbios, Medion and Hazuki (Kate's are split over
  several pieces). They are stored at about half the vertical resolution they show: Synbios's eye is 24 x 8
  texels on a polygon 1.81 x 1.31 units, Medion's and Hazuki's 48 x 14 on 1.6 x 1.0, so 13 to 30 texels a unit
  across and 6 to 14 down; VDP1 stretches them. Horizontal proportions survive the stretch, so they can be read
  straight off the texture, row by row: eye (with its lid line) 19, 30 and 34 texels, iris 8, 13 and 14: the iris
  0.41 to 0.43 of the eye's width (not the half estimated from the renders), the pupil about 0.4 of the iris.
  *Technique:* "iris_w" 0.42; the face polygons that carry the eyes are textured at 26 texels a unit across and 12
  down ("eye_texel"), the others at 16 ("texel"), so Mars's eye cells are 24 x 9-10 texels and his face's textures
  6 KB (18 KB before).
- **Eye spacing, size, lids and brows** (2 Nov; the user: the eyes appear too far apart). On the 25-face sheet at
  one scale the irises' middles sit 0.40 (Medion) to 0.47 (Synbios) of the eye line to chin from the face's
  middle, and each eye, lid included, is about half that distance wide; the earlier "0.6 of the way out" was
  measured against a face narrowed by our own hair. Ours were at 0.58 of W/2 (0.51 of the eye line to chin) and
  0.6 wide plus a long flick and lashes: about 0.7. The dark upper lid is thick and ends in a short downturn at the
  outer corner; Medion's and Marky's have a dark lower lid. Brows are short thick bars close over the eyes
  (Medion's about 0.13 of the head's height above the eye's middle, Murasame's closer), often the hair's colour.
  *Technique:* eyes x 0.48 (0.42 of the eye line to chin; measured 0.50 to 0.53 of the half-face against the
  disc's 0.47 to 0.6), w 0.5, h 0.14, lid band 0.45, a short downturn instead of the flick; "lower": "dark" per
  character. Brows: the eye's width, 0.85 of the eye's height above its middle, 0.03 thick.
- **No eyelashes** (2 Nov; the user: incongruous). The lash strokes are gone from the painter, for every
  character; the women's eyes differ by shape, lid and colour instead.
- **Mouth and nose** (2 Nov). The disc's mouths are a short dark mark with a lighter lower lip under it, 0.57 to
  0.67 of the way from the eye line to the chin (Medion 0.57, Synbios and Murasame 0.63, Justin 0.67); ours sat at
  0.70 and was wider. The nose is a small shade about 0.35 to 0.45 of the way down.
  *Technique:* mouth y 0.82 of the height (0.62 of the way), w 0.1, a lower-lip stroke under it; the painted lip
  and chin shadow follow the mouth; the nose's painted side shortened to the nose's tip.
- **Personal features** (2 Nov). The face's shape is copied; what tells the characters apart is chosen per
  character from the disc's range, after their art: Mars (big round blue eyes in his art) a taller eye (h 0.16),
  a wider iris (0.46), a dark lower lid like Medion's and thick auburn brows; Ian narrower, calmer eyes (h 0.13)
  under fair brows tilted 8 degrees; Pyra brown eyes with a dark lower lid like Marky's, blush and a red mouth;
  Karry a violet mouth and her forehead mark. Ears stay the head's own pieces (human size, elf length and rise)
  and the hair its own shell and pieces.
- **Varied mouths, brows and eyes** (4 Nov; the user: the smiles and eyebrows were uniform, the eyes could vary
  a little). The four heads had one mouth (a small mirrored upturn) and one brow (a level arc). Close up at one
  scale (scratch featzoom.py: brows and eyes, and the mouth, of 14 disc faces), the disc's mouths are seldom
  symmetric: Synbios's a short mark off to his left, slanted; Medion's one corner up over a lip mark; Julian's and
  Murasame's two short strokes; Justin's an L at one corner; Cybel's open; Irene's wide and flat; Kate's a dot;
  Harold's a zigzag. The brows differ as much: Medion's broad arcs reaching past the eyes, Murasame's straight
  bars sloping down to the nose, Syntesis's and Hayward's long thin arcs, Irene's short blocks over the lid,
  Cybel's thin stepped bars, Harold's rough arcs; Synbios's and Marky's hidden by hair. Eyes differ mostly in how
  round the upper lid is (Medion's and Justin's round, Murasame's flat and narrow) and the lower lid's depth.
  The first try, with the corners lifted by 0.012, read as symmetric again: the mouth's texture is about 16
  texels a unit, so a mark has to be about 0.018 thick, darker than skin by a lot, and its asymmetry 0.02 or more
  to survive.
  *Technique:* mouth "corners" (each corner's lift), "offset", "gap" (two strokes), "thick", "lip"; brows drawn as
  a tapering polygon: "arch", "taper", "x", plus "tilt" (outer end up: stern; below 0: gentle); eyes "top" (the
  upper lid's curve), "bottom" (the lower lid's depth), "shine" (highlight size). Per character: Mars a firm mouth
  up at one corner and off to the side (Synbios's), heavy brows sloping 20 degrees to the nose, rounder eyes; Ian
  two short flat strokes (Julian's), long thin fair arcs, narrow flat eyes; Pyra a small open mouth (Cybel's),
  thin raised arcs, round eyes with big highlights; Karry a tiny mark off centre (Kate's), long thin arcs sloping
  up outward (Syntesis's), almond eyes.
- **Texel-level review: why the new faces still look odd** (4 Nov; the user: something odd compared with the
  originals, maybe the detail). Not the resolution: the disc's faces hold as many texels and colours as ours or
  more (scratch texstats.py: Synbios 5,864 texels and 92 colours, Murasame 5,744 and 83, Medion 16,024 and 247;
  Mars 4,624 and 145, Ian 4,320 and 134). The drawing differs. Rendered at three times the eyecmp scale (scratch
  zeyes.png, zmouth.png; Work/review_texels.png):
  - Eyes are dark masses on the disc, light ones on ours. The upper lid is a solid black bar about a third of the
    eye's height (Synbios, Medion, Murasame), not a thin brown curve; the iris is near black in its upper two
    thirds and shows its colour only at the bottom (Synbios green, Medion teal, Julian light blue), where ours is
    mid-blue throughout with vertical streaks from the ring and pupil.
  - The whites: one big pure-white highlight block high on the iris (Synbios's a bar the iris's width) and small
    white or grey wedges at the corners. Ours have a pale grey ring round the whole iris and a small cross-shaped
    highlight: too much light grey, too little pure white.
  - Outline: the disc's eyes are open below (the iris and white meet the skin, with a brown skin-shadow band under
    the eye on Synbios, Medion, Julian); the lid wraps down the outer side on Medion and Marky. Ours are almonds
    outlined all round, which reads as a different (western cartoon) style.
  - Shape: the disc's are blocky, flat-topped with near-vertical sides (Irene's and Justin's plain rectangles); ours
    are lenses with pointed corners.
  - Brows: thick bars in the hair's colour or dark brown, mostly near level and sitting right on the lid
    (Medion's nearly touch it, Irene's are the lid's top). Ours are thin diagonals a skin gap above the eye, and
    every slope renders as a staircase with a soft fringe: they look scratched on.
  - Nose: a clear tan shadow block on one side under the tip (Synbios, Murasame, Julian), with a light bridge on
    Medion. Ours is a faint narrow smudge on the middle line.
  - Mouth: straight chunky strokes in a dark skin brown, often broken in two, with lighter lit blocks under them
    (the lower lip) and a darker block lower (the chin). Ours are thin curves, red-brown, with a soft smudge.
  - Edges: the disc's art is drawn on the texel grid in horizontal and vertical strokes with hard steps; ours is
    drawn as smooth shapes and averaged (3 x 3 samples a texel), so every edge has a fringe of blended texels (a
    blended step at 0.54 to 0.63 of the colour steps on our faces, 0.36 to 0.47 on most disc faces; Synbios's
    0.62 comes from his eyes' gradients).
  *Technique:* the texel-grid painter, next entry; the rules are in ART_STYLE.md (Eyes, Brows, Mouth and nose,
  Face painting).
- **The texel-grid painter** (4 Nov). Read off the disc's stored eye textures (scratch eyetex.py: Synbios 24 x 8,
  Medion 48 x 14, Murasame 32 x 9, Irene and Justin 32 x 10), row by row from the top: the brow; a black lid bar
  two rows deep running a texel or two past the outer corner; under it the iris near black with a white block in
  its top row, its colour (and a lighter shade) only in the bottom rows; grey and white texels in the wedges
  beside it; a grey or skin-shadow row along the bottom, no outline.
  *Technique:* paint_face paints two canvases: the skin with its soft shading (the hairline, eye sockets, chin;
  blush), averaged 3 x 3 into each texel as before, and the features on a layer of their own, hard-edged, each
  texel taking the colour drawn at its middle. The features are built of blocks and bars in the eye's own frame
  (u across, v down): the eye a flat-topped block with its bottom corners cut ("round" arches the top and cuts the
  corners more); grey under the lid, white wedges low beside the iris (i0 - 0.34 and i1 + 0.4 of the half-eye),
  a shadow band (the lid mixed into the grey) under the lid; the iris near black to v 0.3, its colour to 0.68,
  then its light colour, a pupil strip down its middle; a white block under the lid toward the viewer's left on
  both eyes, a small one low on the other side; the lid bar ("lid_h" 0.32 of the eye's height) over it all,
  running "lid_ext" 0.12 past the outer corner and down that side to v 0.5; a row of skin shadow under the eye
  ("under"), or a dark lower lid ("lower": "dark"). Brows: thick (0.035) near-level bars just over the lid. Nose:
  a light strip down the shaded side and a darker block under the tip, to the viewer's right. Mouth: straight
  rectangles in a dark skin brown (skin x 0.62 / 0.42 / 0.36 unless a colour is given), ends stepped up for
  "corners", a lit block under it and a darker one lower. A face of flat skin now holds 15 colours (the averaged
  faces about 140).
  Per character: lids near black tinted toward the hair (Karry navy, Natasha plum); Mars's dark lower lid dropped
  (his art has none); brows thickened to 0.028-0.042 and their slopes cut to 9 degrees or less (thin slopes
  broke into steps); mouths in the computed skin brown unless the art says otherwise (Pyra red, Karry violet,
  Natasha pink).
- **Two more faces: Nick and Natasha** (4 Nov; the user asked for two more). Chosen from the roster's characters
  that wear another character's head now (Nick Synbios's, Natasha Isabella's), one young man and one young
  woman, both with clear art (sfcd_book_nick.jpg, sfcd_book_natasha.jpg).
  - Nick: on Synbios and Julian's faces; brown shaggy hair (five short pointed locks above the brows, side locks
    over the ears' tops, blades at the sides and back, a tuft on the crown); light round blue eyes (round 0.6,
    the lid bar 0.28), brown level brows, a wide mouth stepped up at both ends (his grin). 111 polygons; on
    Synbios P2 that passed the budget by 14, so P2 drops the tuft and back blades and folds four locks flat.
  - Natasha: on Marky and Kate's faces half and half (Isabella's face can't be read: no white texels on its eye
    line; Kate's alone left her eyes too wide for the face); lilac hair parted in the middle (two locks swept to
    the sides, the forehead showing between), long locks beside the face to the chin, hair to the shoulders
    behind (curtain, a darker stripe), two gold balls high on the sides (tubes); green eyes, plum lids, lilac
    brows raised a little, a small pink mouth up at both ends. 134 polygons. Her side hairline had to come up a
    row: at "side": 4 the temples' hair clipped her eyes' outer corners on the broad copied face.
  The recipes: scratch bodies_nn.json through mkrecipe.py to a review recipe; Nick's and Natasha's packs with
  their old borrowed heads stay in Work/newpacks until the user chooses.
- **The face under the engine's light** (4 Nov; the user: do our faces have more faces when lit?). Measured on
  the head parts as stored (scratch lightcmp.py), the disc's Synbios, Medion, Julian, Murasame, Marky, Kate,
  Syntesis, Justin, Irene against Mars, Nick, Pyra, Karry, Natasha:
  - Both light each vertex by a normal that is the plain mean of its polygons' normals (0 degrees off on every
    head), and the engine blends the light across each polygon (gouraud). No trick such as forward-facing
    normals on the disc.
  - Polygons: not more. The disc's textured faces have 18 to 26 (Synbios 22, Medion 24, Julian 26, Murasame
    24, Marky 22, Kate 20); ours 24 to 26.
  - Vertices: about twice as many. The disc's faces have 17 to 26 points, ours 36 to 38: the lattice's quads
    each bring their own corners where the disc fans triangles from a few points. Every vertex is a sample of
    the light, so our faces' light changes in more, smaller steps.
  - Creases: the disc's neighbouring face polygons meet at a median 25 to 38 degrees (a few clear planes: the
    front band, the cheeks, the chin wedge); ours at 14 to 20 (many shallow folds, in the lattice's rows).
  - Shared points: 22 of our face's points are shared with hair or skin polygons, so the hairline's and jaw's
    normals take in the hair's and neck's angles (4 to 9 degrees off the face's own); the disc's faces share 0
    to 10 (Medion, Murasame and Marky none).
  - Our previews lit each polygon flat (headprev), which made every facet show; scratch gouraud.py lights by
    vertex as the Saturn does. Lit that way (Work/review_lighting.png) the disc's faces read as a bright front
    with darker side planes, ours as a smoother, banded gradient.
  *Technique:* the face built on the source face's own polygons (the next entry).
- **The face on the disc's own polygons** (4 Nov; the user: "rebuild the faces from the disc's own triangles").
  headmodel.disc_face replaces the lattice's face cells with one disc face's own polygons and points
  (face_ref keeps them), fitted onto the "face" blend as the lattice's points are. Of the faces named, the
  heaviest is tried first, of equals the first named ("face_mesh": a name, or false for the lattice's cells);
  one that does not fit is refused for the next, then the lattice's (M.face_rejects says why). Steps:
  - the face's sides past 75 degrees drawn forward to end at 97 ("face_sides"): the disc's faces reach on
    behind their hair (Medion's jaw angle at 117 degrees), past our skull, and hid the ears; the ears are also
    put out onto the face's side if it reaches past them;
  - its points above our hairline brought down onto it; its polygons under the jaw facing down and back left out
    (our lattice's underside is there), as are those the bringing down turned over or flattened (Medion's band
    above his forehead line lies almost all under our hair), and any piece apart from the main one (Julian's
    textured skin at the back of his head);
  - the hairline's points and the 95 degree columns' (the sides) put into the face's outline: onto its point
    near them, else the face grows out to them, so the hairline and the head's width stay as the spec draws
    them (without the sides, Synbios's diagonal side edge left the side hair sloping back from the eye and the
    background showed beside it). Where the face already reaches over a point, the point goes onto the face's
    edge: the hairline's square step at the temples (front row 2, temple row 3) eases into the face's own top
    edge there, an arch, as Synbios's and Medion's tops run;
  - the jaw's points matched to the face's outline in order, nearest overall (by angle round the face, they
    crossed where an outline turns back on itself: Murasame's notch at the jaw angle);
  - the model's left half kept and mirrored: the disc's layouts are mirror twins, but the cuts and welds came
    out differently on each side (one temple eased, the other stepped);
  - the face's outline points the lattice did not take put into the lattice's polygons along those edges, and
    lattice polygons that moving their corners folded cut in two (an eased step had folded a temple hair
    polygon over and left a hole); so the face and the hair meet exactly, each with its own points.
  Measured on the packs (scratch lightcmp.py), before and after:

  | | Disc faces | Lattice face | Disc layout |
  |---|---|---|---|
  | Face polygons | 20-26 | 24-26 | 22-24 |
  | Face points | 17-26 | 36-38 | 27-29 |
  | Median crease between face polygons | 25-38 degrees | 14-20 | 21-27 (Natasha 15) |
  | Face points shared with hair or skin | 0-10 | 22 | 0 |

  The thin strips that keep the head's width at the sides bring the median crease down; the face's middle
  creases as the disc's (the lit front, the cheek planes, the chin wedge: Work/review_face_layout.png, lit per
  vertex). Whole heads stay at their polygon counts (Mars 97, Nick P2 94). Texture words 4,900 to 6,400 (the
  disc's faces 5,900 to 20,300): face polygons with nothing painted on them take 8 texels a unit ("skin_texel"),
  one-colour ones 8 x 2. Packs now store each polygon's normal by Newell's method over all its corners
  (headgear.encode): a quad's first three corners can lie in a line (a point put on an edge).
  Of the S3 cast's faces as layouts under Mars's and Karry's hair, 57 of 104 fit (scratch sweep.py); the
  refused are mostly beasts and robots (outlines pinched or folded), and some old men's (Campbell, Noon).
- **The eyes against the disc's again: too square** (4 Nov; the user: do the eyes seem a bit too square? other
  differences?). Measured off the stored textures (scratch eyemeas.py: every near-black and white texel placed on
  the model through its polygon), in units of the eye line to the chin:
  - Size was right: ours 0.45 wide, 0.29 to 0.38 tall; Medion 0.43 x 0.33, Synbios 0.55 x 0.40, Murasame 0.45 x
    0.28.
  - Shape was not. How much of its bounding box the eye fills: lenses (Synbios 0.47, Medion 0.54, Masqurin 0.41,
    Murasame 0.42, Marky 0.43, Syntesis 0.33), blocks (Julian 0.82, Justin 0.83, Irene 0.70), ours 0.54 to 0.64:
    a full-width lid bar running straight down the outer side over a near-rectangular body.
  - The disc's textures (Synbios's 24 x 8, Medion's 48 x 14) draw the lens squashed, a dark line under its outer
    part too.
  *Technique:* eyes "shape": "lens" by default (headmodel.eyes): pointed corners (the inner at v 0.25, the outer
  at 0), the top a power curve rounder with "round", the lid a crescent thickest over the iris (lid_h) thinning
  to the corners and flicking past the outer one, a thin dark line under the outer part; the iris dark only
  above v 0 (colour to 0.55, light below: "iris_split"). "shape": "block" keeps the old eye.
  Other differences found:
  - Sawn lids and brows: the texture rows fanned out from a triangle's doubled corner (A = D), and a layout's
    diagonal across an eye (Synbios's) put half of it on rows slanting 40 degrees; the tall eye texels (26 x 12
    a unit) stepped every level edge into teeth. *Technique:* triangles doubled at C = D with their most level
    edge as A-B (rows parallel to it; A = B would leave the first three corners in a line), and eye polygons
    whose rows slant more than 8 degrees take square texels. (Cutting the face along level lines over the brows
    and under the eyes, "eye_band": true, also works but costs 10 to 14 polygons.) Texture words 10,500 to
    14,000 a head (the disc's faces 5,900 to 20,300).
  - Mouths half the disc's width: the men's measured 0.26 to 0.36 U (Medion 0.31, Murasame 0.28, Justin 0.36);
    ours 0.19 U (w 0.11). Widened to w 0.16 (Mars, Ian, Nick) and 0.10 to 0.12 (the women).
  - Irises showing little colour under the lens's lower lid: split moved up (above).
  - Noses a little smaller and fainter than the disc's two-tone blocks: left as they are.
  - Quads with a point on an edge (a straight corner) can start with three corners in a line, and whatever takes
    a polygon's facing from its first three corners gets it wrong (a preview showed a hole over Pyra's eye):
    every polygon's corners are turned so the first three bend (headmodel.bent).
- **Max, Sheela and Pazort** (4 Nov; the user: choose three more faces with the updated guide and methods). From
  the survey's simple groups and their art (Images/Profiles):
  - Max (SF1): Medion's and Synbios's faces (Medion's layout), shaggy auburn hair with a fringe swept over an
    olive headband (the Final Conflict art's; kept when promoted), locks to the jaw, green eyes, a one-sided
    smile. On Synbios (the orange tunic to olive, the green trousers to maroon, the red back to blue) and promoted
    on Synbios P2 (the blue darkened to navy); P1 was 13 polygons over in two weapon slots, so promoted the back
    blades go, the locks fold flat and the nape is one segment (as Nick's P2).
  - Sheela (SF2): Marky's and Irene's faces (Marky's layout), orange-auburn hair, a blunt fringe at the brows
    (hairline row 3 across the front), a high ponytail with a red tie (gear tubes), half-lidded brown eyes (a
    deeper lid). On Irene's promoted body (her neck dropped; her twin tails are in her head part), the red trim
    to green over the cream top.
  - Pazort (SW, a dark elf): Medion's and Murasame's faces (Medion's layout), long wild red hair swept back with
    lighter streaks (blades back from the top, a curtain past the shoulders), long ears straight out, gold
    earrings (gear), red tattoo marks painted on the brow and cheeks, pale skin, narrow upturned teal eyes, a sly
    one-sided mouth. On the modeller's Dark Mage and Master Mage (Tyrin's pack: makepack's pack stages now take a
    new head): the brown robe to red (textures only, so his hands keep a colour: pale), the green to gold, the
    Dark Mage's beard texture on the chest to bare pale skin.
  - Locks on a disc face's polygons: the face's flat planes stand out past the skull at 30 to 45 degrees, so
    lock tips are put out from the face (as the ears are).
- **More disc heads; the eyes in place** (5 Nov; the user: review more original heads, refine the new ones, and
  Max's hair clips under his chin). All 59 cast heads rendered front-on and from below (scratch allheads.py,
  under.py), and 16 not studied before close up, unlit, at one scale (facezoom.py; Work/review_disc_faces.png,
  review_disc_below.png). Measured, disc against ours:
  - *Under the chin.* Every disc head's underside is skin (Synbios, Medion, Julian, Justin, Irene, Kate, Waltz,
    Dantares, Pappets); hair lower than the jaw hangs behind the neck (Honesty, Arthur, Justin, Waltz). Ours: the
    lattice's underside fan took the hair's colour under hair cells, so under the back hair it was hair, and from
    below (Beetle's camera low in front, Max's head tilted back as he cast) a plate of hair showed between his
    chin and his collar. *Technique:* the underside always skin (headmodel.build).
  - *The nape.* Short back hair ends 1.11 to 1.19 U below the eye line (Synbios and Medion 1.12, Julian 1.19,
    Murasame 1.11; scratch hairext.py); Max's and Ian's 1.30 (length 0.42), now 0.36 (1.17). Their fans of one
    or two segments spanning 95 to 220 degrees had bases cutting through the head and showed below as a flap to
    one side. *Technique:* each nape segment at most 60 degrees (the fan narrowed to fit; no more polygons).
  - *The eyes' place.* On every disc face measured each eye's middle sits above its eye line (the whites' line:
    they sit low in the eye), by 0.07 to 0.17 U (Synbios 0.11, Medion 0.12, Marky 0.17, Kate 0.12, Irene 0.10,
    Masqurin 0.10, Murasame, Syntesis and Justin 0.08, Julian 0.07; scratch eyemeas.py). Ours were centred on it:
    0.1 U low. *Technique:* face_ref finds the model's left eye's middle and records it as a point of its face
    polygons (the triangle under it, its weights: "eye_at"); disc_face carries it through the fit and build paints
    the eyes there ("eyes" "x" still sets the spacing; "eye_lift", from the faces' "eye_mid", for the lattice).
  - *Teeth on the lids.* Each disc eye lies inside one polygon with a regular grid of texels (Medion's: one quad
    from the face's middle to its side across the eye band). Ours straddled two or three, triangles among them
    whose texels fan into slivers (scratch eyegrid.py, WIRE=tex): the lid's level edges came out as teeth a
    texel high that read as lashes. Two causes: the eyes painted off the layout's eye polygon, and the temples'
    hairline (row 3, 0.42 of the height) reaching below the raised eyes' tops, its points put into the eye quad's
    top edge and the quad cut into pieces through the eye. *Technique:* the eyes at the layout's eye (above);
    every head's temple hairline at row 2 (the guide's "temples stay clear" rule); and the layout chosen so the
    eye sits in one polygon (scratch eyecross.py: edges across the eye): Medion's for all nine (Mars "face_mesh":
    "Medion"; Nick, Pyra, Natasha, Sheela, Karry a weight of 0.1 to 0.3 of Medion in "face" for his layout,
    their faces' shapes otherwise as before). Synbios's layout kept an edge through the eye's outer part (Mars,
    Nick); Marky's put the eyes 0.6 U out and 0.16 up, into the side hair and the fringe (Pyra, Natasha, Sheela).
  - *Texel size* (corrected for triangles, whose D-C edge is a point): the disc's eye polygons carry 25 to 72
    texels across a U, most 40 to 55 (Synbios 25, Murasame 40, Irene 40, Justin 46, Medion 50, Marky 51, Jade
    55, Harold 65, Pappets 68, Waltz 72); ours 48 to 56. Not the cause.
  - *Strokes.* The disc's lids are flat runs stepping down at the ends; ours were smooth curves. *Technique:* the
    eye's edges (outline, lid, lower line, skin shadow) drawn as level runs over nine spans across the eye, the
    longest over the middle ("runs"), its tilt applied a run at a time; the lens's top flatter (power 3.2 - 1.4 x
    "round", was 2.2): rounder tops on the coarse eye polygon came out as small diamonds; the lower line under the
    outer part only (under the middle it hung a block below the eye); brows six level runs.
  - *Size.* The disc's eyes 0.43 to 0.66 U wide, 0.28 to 0.40 tall (the young women's 0.35 to 0.46: Jade 0.35,
    Marky 0.37, Kate 0.40, Pappets 0.46). Ours, on the coarse eye polygons, measured 0.43 x 0.23 to 0.30 (their
    thin corners lost); defaults now w 0.54, h 0.16 (measured 0.45 to 0.49 x 0.27 to 0.34), Pyra, Natasha and
    Sheela taller (h 0.175 to 0.185: 0.35 to 0.36 U). Fill of the box 0.47 to 0.64 (the disc's lenses 0.33 to
    0.54, blocks 0.70 to 0.83).
  - *Noses.* The disc's are two tones, 0.1 to 0.15 U wide and 0.15 to 0.2 tall, the tip 0.4 to 0.5 U down
    (Synbios a lit block over a shadow, Medion a lit bridge and a shadow under the tip, Justin, Murasame, Waltz,
    Honesty's with nostrils); ours a third of that and faint. *Technique:* a shaded strip down the side (skin x
    0.88), a shadow under the tip (x 0.76) and a lit bridge (a quarter toward white), the tip at 0.725 of the
    height.
  - *Fringes against the raised brows.* Mars's, Nick's and Max's fringe tips (0.38 to 0.44 of the height) now
    reached the brows; raised to just over them (0.32 to 0.33; Max's headband up to 0.245). Sheela's blunt fringe
    was the hair shell cut at row 3 (0.42), at her raised lids: now the shell at row 2 and five flat locks with
    level tips at 0.32.
  - *Seen, not acted on:* several young women's fringes come to points between the eyes (Jade, Primula, Arthur's
    locks cross his eye), against the owner's rule; young women's cheeks often carry blush or light patches
    (Hazuki, Kate, Spiriel, Honesty; Pyra has blush); their side hair frames the face to the jaw (Kate, Jade,
    Primula, Isabella, Honesty, Noon), as Natasha's and Sheela's do.
  - Polygons: Mars 99 on Medion's layout (95), so promoted his back blades go and his locks fold flat (Synbios
    P1's budget); the others within theirs.
- **Fringes over the eyes; Deanna, Ruburan and Kojirou** (5 Nov; the user: a fringe may cover the eyes, the fault
  was a fringe reading as a block over them rather than strands the eyes show through and past from other angles;
  model three more heads with the new method). The rule "the fringe never covers the eyes" (2 Nov, from Ian's)
  was a misreading and is replaced (ART_STYLE: a fringe is strands, never a block). Three more from the survey,
  each adding something the nine had not: a fringe over an eye, black hair slicked into a long ponytail on an elf,
  a samurai's tail; all on Medion's layout, every eye in one polygon (scratch eyecross.py: 0 edges).
  - Deanna (SFG2): Synbios and Medion's faces, a brown bob (volume 1.26, side locks to the jaw), the fringe parted
    on his right and swept across his left eye in five strands, each longer than the last (tips at 0.34 to 0.64 of
    the height, 0.1 to 0.16 out, folded). As narrow strands (roots 26 degrees across) they read as needles and the
    eye showed as if uncovered; broad ones (roots 34 to 46 degrees, overlapping) read as a heavy fringe with the eye
    showing between their points from the front and clear behind them from the other side. A white headband under
    it; teal eyes. On Synbios (his recipe's colours); promoted on Synbios P2, 10 polygons over, so there the back
    blades go, the side locks fold flat and the nape is one segment.
  - Ruburan (SFGFC): an elf on Syntesis, Murasame and Medion's faces, black hair slicked back (volume 1.12, no
    fringe) into a long thick ponytail streaming out to his right (a tube of six rings, tied at the root), long ears
    angled up (length 0.85, rise 0.36), a gold ring in each ear (closed tubes), narrow grey eyes tilted up under
    heavy brows angled down to the nose, a one-sided grin. On Hagane P1 and P2: his helm's lower-face mask dropped
    (the part after the head), the blue-grey armour to orange and the navy to red. Not done: the neck cloth to his
    white scarf (it is in the torso's texture; a height zone matches parts by their middles).
  - Kojirou (SFGFC): Medion and Murasame's faces, black hair parted in the middle, two strands framing the face,
    swept back into a big tail tied at the crown with a dark red tie, rising and arcing back and down (a tube of
    five rings). Tried first: blades standing up from the front (a crest), a smooth mass along the top (a bun,
    then a hat's brim when widened). On Jubei P1 and P2: the head put in place of his largest part ("host_part":
    "largest"; the default, the topmost part of 20 polygons or more, is Jubei's topknot, so the new head went there
    and his own stayed), his topknot and face mask dropped, his recipe's colours.
- **Odd-Eye, Hawel, Minto, Sig and Dawn** (5 Nov; the user: more consistent with the disc; pick five more). The
  ten the roster plans new heads for, five chosen for what the twelve so far did not have: odd eyes, glasses, a
  bun with a pin, a broad comic face, a centaur woman with a winged circlet. All on Medion's layout, every eye in
  one polygon.
  - Odd-Eye (SFGFC): dark blue shaggy hair, a fringe of four broad strands over both eyes, points round the crown;
    odd eyes (his name; his art shows them shut), blue and gold. *Technique:* "iris_right" (and its light and dark)
    paints the model's right eye its own colours. On Julian P1 and P2 (his recipe's colours): Julian's promoted
    body has a high face guard in its torso part, over the mouth (his own head sits in it), so the head is raised
    ("lift": 1.3 units unpromoted, 0.6 promoted) and the guard sits under the chin as a high collar.
  - Hawel (SFGFC): a boy, Julian and Medion's faces, a big round head of combed-back hair (volume 1.34, facet 0.05:
    at 0.12 its outline was jagged where the art's is smooth), big ears (1.5), round brown eyes, round glasses.
    *Technique:* "glasses" in the eyes' spec: rims painted about each eye where it sits (16 segments, "r" 0.6 of
    the eye's width, "thick" 0.034), a bridge to the middle, arms to the canvas's sides, a white glint; painted in
    the eyes' own place, so they follow the layout's eye. On Syntesis P1 and P2: her face part (28 polygons) is the
    host and her head and hair part (157) after it dropped; her blue to near black. Her body is the plan's: an
    archer's tunic and bare legs, not his long robe.
  - Minto (SFGFC): an elf girl on Marky and Medion's faces, orange hair, a light fringe of four strands to the
    brows, locks beside the face, a big two-tier bun rising from the back of the crown (two tubes and a yellow
    band), a teal pin through it, red bead earrings, half-lidded green eyes, blush. The bun first stood on top of
    the head as a separate stack; moved back and down into the hair. The pin, a flat strip lying level, was
    edge-on from every side; set upright. On Masqurin P1 and P2 (her ponytail and neck dropped; her recipe's
    colours).
  - Sig (SFG1): Murasame and Medion's faces, red hair spiking up and back over a blue-grey headband with tails, a
    big round red nose (a painted ellipse, 0.15 x 0.038, the nose's lit bridge off), a wide open grin (w 0.22,
    open 0.04), brown eyes, tanned skin. On Kahn (his recipe's colours), Kahn's hat top dropped.
  - Dawn (SFG2): a centaur woman on Marky and Medion's faces, wild red hair, three flat fringe strands, long
    strands beside her face past the chin, a silver circlet painted and over the hair, a dark wing on it (a
    two-sided fin), elf ears, green eyes. 103 polygons: Campbell's model is at the limit with his 118-polygon head.
    Her long strands, single flat triangles along the sides of the head, showed only side-on; moved forward
    beside the face and folded. On Campbell (her recipe's colours).
  - Previews (scratch gouraud.py) now draw two-sided polygons from behind, as the Saturn does; they had hidden
    pins, wings and long hair from one side.
- **The owner's notes on seven heads** (5 Nov; the user: Max's, Deanna's and Odd-Eye's fringes a thicker mass
  like their art; Hawel's hair with lines front to back; Minto's hair too big, its pieces not joined: the hair on
  her head puffier, then the beige wrap merging into it, then a bit of hair out the back, less exaggerated; Sig is
  bald with a mohawk; Dawn is a girl, her circlet has a wing each side, the hair before her ears to her chest and
  the hair behind just below her shoulders).
  - Thick fringes. Higher folds alone ("ridge" 0.24) added depth, not width: front-on the locks still read as
    strands, their broad roots high on the crown. Rooted low (y 0.19, just above the hairline at 0.26) the broad
    roots cover the forehead and overlap: a mass with a jagged edge, gaps between the points. *Technique:* a lock's
    "swell" (its fold's place along it, 0.3 by default; 0.45 for a fuller clump). Max's swept to his left over the
    headband and the tops of his eyes, five clumps; promoted (Synbios P2's budget) its side locks and outermost
    clump fold flat and the tuft goes.
  - Hawel's lines. Alternate columns of the shell in a second shade ("hair_stripe", kept as an option) gave a few
    broad bands, not lines. *Technique:* "lines": thin strips (width 0.045 of the half-width) in seven vertical
    planes across, from the front hairline up over the crown and down the back, each point cast out from the
    middle of the head onto the shell's own polygons and lifted 1.5 percent off them, sorted by their nearest
    corner. On the smooth surface the shell is built from they stood above its flat crown, and where the cast
    finds no shell (past the hairline) the point is left out (they had stuck out there). 65 polygons.
  - Minto's bun: no stacked tubes; the shell fuller (volume 1.3), a beige wrap sunk into it at the back of the
    crown, a smaller puff from the wrap out the back and up, the pin through that.
  - Sig: hairline 0 all round (a bald skin scalp), a mohawk of a thin ridge (a tube) from the brow over the crown to
    the nape and five blades swept back along it (the first, upright, read as a horn); the headband round the
    scalp.
  - Dawn: Marky's face 0.85 (Medion 0.15 for his layout), the eyes taller and rounder with a dark lower lid, thin
    arched brows, a small pink mouth, blush; a wing each side of the circlet (convex quads facing forward: the
    first, front to back, was edge-on, and the mirrored one, its corners reversed by the mirroring, faced back and
    showed nearly black); the locks before her ears to her chest (1.7 of the height), a curtain behind to just below
    the shoulders; 110 polygons.
- **The owner's second notes** (5 Nov; the user: Max's front neck looks missing; the fringes of Max, Deanna and
  Odd-Eye clip the headband (Deanna's may sweep over his eye), Max's a smaller, messier, thicker Deanna's,
  Odd-Eye's looks detached, all need thicker hair and a more joined fringe; Minto's pin looks more like a feather in
  her art; Sig's mohawk is an arch joining front and back, it should grow out of his head; Hawel more lines; Dawn's
  wings angled as her ears, with drawn detail as Minto's feather).
  - Max's neck: on Synbios P2 the body keeps Synbios's neck piece (9 polygons: four skin, five near black,
    16,16,24), his choker; with the head tilted back in the combat camera it showed between the chin and the
    collar as a hole. A stage rule turns that black olive (Max's neck wrap), at neck height only.
  - The fringes. Each now a short curtain across the front from 0.18 of the height, lifted 3 to 5 percent off the
    shell, flared 1.12 to 1.14, jagged, sorted by its nearest corner, its edges' lengths longer on the side it
    sweeps to (Max's 0.22 of the height at his left to 0.09 at his right, Deanna's 0.36 over his left eye to 0.11,
    Odd-Eye's 0.3 across both eyes), and three or four broad clumps over it with their roots lifted 4 to 6 percent
    (over the band); the hair round the head fuller (volume 1.27 to 1.3). *Technique:* the curtain's "lift",
    "near" and "lengths", the lock's "root_out". Promoted on Synbios P2 (its budget) Max's and Deanna's fringes are
    the curtain alone in four or five segments.
  - Minto's pin a teal feather: a kite from the bun out to a point, drawn: a light shaft from the root to the tip,
    darker barbs slanting back, a dark tip. *Technique:* a fin's "paint" ("feather" or "wing"; headmodel.paint_piece)
    gives it a texture of its own (32 x 16 texels), double-sided.
  - Sig's mohawk a crest: its feet on the head's own polygons either side of the middle at eight places from the
    brow over the crown to the nape, its edge out from them, every other one lower and swept back, two faces a
    segment. *Technique:* "crest". The feet on the face's polygons too: a bald brow is face.
  - Hawel: ten lines across 0.85 of the half-width, in coarser steps (three up the front, four down the back:
    "steps") so his head fits Syntesis's budget (137 polygons).
  - Dawn's wings out from the circlet as her ears go (out, a little up, back), three drawn feathers each.
- **The owner's third notes** (5 Nov; the user: Deanna looks great; Max's and Odd-Eye's hair could be puffier;
  Dawn's long bangs clip through her cheeks facing forward, her wings at the right angle but more level; Minto,
  Hawel and Deanna finished). Max's volume 1.35, Odd-Eye's 1.37. Dawn's locks before her ears rooted at 60 to 94
  degrees and hanging to 74 (they were at 44 to 80, hanging to 60, through the cheeks of her broad face), bowed out
  ("ridge" 0.26, "swell" 0.4, "out" 0.3); her wings' tips at 0.14 of the box's height, the root 0.24 to 0.34 (they
  rose to 0.02). Finished by the owner: Deanna, Minto, Hawel.
- **The owner's fourth notes** (5 Nov; the user: Max and Odd-Eye don't need the one point of hair up out of the
  middle; there still looks to be a gap between Max's head and chest; his promoted head offset from his body).
  The crown tufts gone. Max's neck stub 0.4 of the width and 0.8 units down (0.32, 0.3). The offset:
  makepack.chin_anchor put a new head across at the middle of the host head's lowest quarter, which on Synbios P2
  (his hair swept to one side, his head part -3.74 to 2.2 across) is 0.35 units aside: Max's and Deanna's promoted
  heads, and Ian's and Nick's, sat that far off their necks, Odd-Eye's 0.17 on Julian P2. *Technique:* the anchor
  across at the middle of the host's textured face (0.0 on every host with one); the lowest quarter's only for a
  host without (a beast's). Every new head's pack rebuilt.
- **The Warriors** (5 Nov; the user: model each of the Warrior class characters' heads and helmets). Fourteen heads,
  the humanoid Warriors and Red Barons from outside SF3 (the beast and bird Warriors and SF3's own on their monster
  models left for later), each against its art (Gort's the owner's, sent that day), in Work/newpacks_review
  (recipe review_warriors, with Bill, a Monk, below): Luke (Lug) and Gort with a promoted head of their own (a
  helm), Jaha, Randolf, Gyan,
  Ruce, Gates, Aaron, Lloyd, Paige and Ridion on the modeller's Dwarf packs, Lemon on his (the Kaiser Guard
  body), Vyrun on Obright's body, Mortred on Rogan's.
  - Beards studied on the disc (flat polygons grouped by colour, extents in the face's height, wireframes over
    lit renders): Obright's hair and beard one blue, 51 polygons, from 0.28 of the height to 1.47 (below the
    chin by nearly half the face), wrapping from ear to ear, the green cap textured; Donhort's dark red, 69, to
    1.31, three points, his nose standing out; Unoma's grey beard and hair 73, his glasses 94 more; Campbell's a
    block under the mouth. Every one over a whole textured face. Helmets: Hagane's hood a flat shell with a
    textured brow plate and textured cheek plates standing off; Rogan's beret and Campbell's hat flat shells
    and bands.
  - *Technique:* "beard": columns from -width to +width degrees, the top edge cast onto the head's own polygons
    (the face's included) from under the nose rising to "side_top", each column's rows out from the face to
    "out" and down past the jaw to "length", widening by "flare", every other column "jag" shorter; a fan under
    it to a point before the neck in a darker shade; the face's texture under it painted its colour (Head.covers).
    "moustache": five columns, top, front and underside rows, the ends one point. "nose_ball": a six-point ring,
    a ring out and a tip. "neck_colour" for a coif. makepack "chin" for where a host head's beard misleads
    chin_anchor (Gort's pack: -14.18, the beard's point; Obright's -16.58).
  - Helmets as the hair shell in their colour; the first draft's helms low over the brow (the shell's edge at row
    3) put a face polygon's edge across the eye of Gort, Gates and Aaron, and temples at row 3 Luke's and Ruce's
    (scratch eyecross.py: 1 or 2 edges): the shells to row 2 and the rims painted lower and deeper (0.24 to
    0.36). Lemon's coif at temple 3 lost Medion's layout for the lattice's (10 face polygons): at row 2 it fits.
  - The first draft's eyes at their defaults (0.46 to 0.48 across, 0.12 to 0.17 high) read as young humans' beside
    the dwarves' art: 0.36 to 0.44, 0.09 to 0.12. The heads 1.12 larger on the Dwarf body (Vyrun's 1.15 on
    Obright's). Randolf's lavender hair as spikes stuck out like blades: shorter and broader, down and back.
    Gyan's plume a thin tube: radius 0.25 to 0.4 of the box's half-width, arcing back past the nape.
  - The owner's notes (5 Nov; the user: Jaha and Randolf both have bandanas, not a helm for Jaha nor plain hair for
    Randolf; his hair grey-lavender, his bandana red; the others looking good). The first draft gave them a
    helm promoted (the plan's Gladiator helm) and Randolf's bandana, faceted (0.1) and puffed out (1.18) over
    nothing below it, read as red hair. Both now keep their wraps in both stages; the wraps smooth and close
    (facet 0, volume 1.12), a darker hem and knot tails; under Randolf's (to row 4 all round) a lavender curtain
    from its edge through the back (0.3 of the height, two shades) and two tufts each side over the ears.
  - The owner's second notes (5 Nov; the user: the reference for Luke (Lug) is bald; Gort has a tiny gap between
    the band of his helmet and the helmet). Luke bald under his red headband (and under the promoted helm, the
    black hair gone). Gort's gap: his rim was a "headband" (painted across the face, flat quads over the shell);
    the face's top edge sat above the painted band's top (0.24), its first texel row skin; and at the sides each
    band quad ran straight from 0.24 to 0.36 across the shell's row at 0.23 grown out 1.14, so its middle sank
    inside the shell and the rim showed in pieces, the helm between. *Technique:* "rim": the shell's own lowest
    row of cells in the rim's colour, the forehead's part painted from 0.18; every helm (Luke's, Gort's, Gyan's,
    Gates's, Aaron's, Lloyd's, Paige's) so, 6 to 10 polygons fewer each.
  - The owner's third note (6 Nov; the user: all fine but Lug's promoted helmet: he's a monk, named Bill in their
    roster; their names follow the US SF1 and SF2, a Gaiden name that clashes taking the American or Japanese one
    not yet used). The art taken for Luke (Lug), sfcd_book_luke (bald, a red headband, a staff), is Bill's (SFG2,
    a Monk): that head moved to Bill on Kahn's bodies (tiers 0 and 1, his earlier recipe's green, 1.12 larger),
    the same in both stages, no helm. Luke (Lug) a head of his own from sfcd_book_lug (an axe: brown hair, a full
    brown beard and moustache, a red ball nose, his eyes shut in a smile, painted as two arcs with no "eyes"),
    the pack's blue horned helm over it promoted. Bill's headband on his bald head broke at the temples: Medion's
    temple polygon runs from the crown to the cheek on a head with no hairline and its texture twists, the painted
    band landing below the rest. *Technique:* headband "ring": quads all round, over the face too (sorted by
    their nearest corner), the paint under them. His thick brow at tilt 10 stepped down onto the lid (a stroke into
    the eye): tilt 6, "gap" 0.03.
  - The owner's fourth note (8 Nov; the user: Aaron wears a cooking pot, not a helmet, the "spikes" the three
    protrusions it rests on (his promoted art sent); Lemon's coif should come down from his ears to his
    shoulders, not in at the neck; Ruce's hair has great volume but the bit poking out on top is slightly
    detached; the rest good to commit). Aaron's pot smooth (facet 0, volume 1.24), a lighter rim, three feet
    (four-sided cones) a third of the way round each at the crown, out and up, the brim gone; black hair under it
    (his promoted art's), a short curtain. Lemon: the flared band at his neck gone; a curtain from the shell at
    0.5 of the height (his ears) round the sides and back, 0.62 long, flaring 1.32, and one under the chin across
    the front from 0.95, 0.3 long, both in two shades of the mail. Ruce's two points on top gone.
  - Polygons: the heads 86 (Lemon) to 154 (Lloyd), Lloyd's 176 in the first draft until his curved horns
    went to three rings of four sides; on the Dwarf body (314) the packs within 483.
  Beetle (6 Nov): all fourteen and Bill ran both combat scenes in slot 7, which shows the promoted stage (frames scene 1 / scene 2: Luke (Lug) 35/17, Gort 35/17, Jaha 35/17, Randolf 35/17, Gyan 35/17, Lemon 36/15, Ruce 35/14, Gates 35/17, Aaron 34/17, Lloyd 35/17, Paige 35/17, Ridion 35/17, Vyrun 33/10, Mortred 34/14, Bill 35/15; Luke's, Gort's, Gyan's and Bill's run again after the owner's second and third notes). At the opening close-up the heads read: Jaha's wrap, Randolf's bandana, Gates's, Lloyd's, Paige's and Ridion's beards and helms (Work/review_warriors_ingame.png). The unpromoted heads, different only for Luke and Gort (no helm), not run.
- **The Knights** (9 Nov; the user: go over the remaining Knights). Seventeen, by the owner's roster (Knight and
  Pegasus archetypes, SF3's own on their monster models left out): Eric, Chester, Rick, Higins and Jaro (SF2),
  Apis, Kashing and Dongo (SFG1), Polnareff (SFG2), Mead and Sylvia (SFGFC), Varios, and SF1's Ken, Mae, Pelle,
  Vankar and Earnest, those five drafts from the survey (no art on disk: one palette-swapped battle sprite).
  Recipe review_knights; the SF1 and SF2 ones on the modeller's packs, the Gaiden ones on their earlier recipes'
  bodies and colours (Campbell's centaur), Dongo on Campbell 0 and 1 in Kashing's silver (Dawn's turned him blue).
  Each keeps its head promoted: no art of their promoted looks (the plan's helms are the modeller's, as Jaha's).
  - New-head kit only: long elf ears for the SF2 and Gaiden centaurs; fringes as three broad clumps swept one way;
    Higins's handlebar moustache with its tips up ("droop" -0.05); Kashing's drooping one (0.22); Dongo's full
    beard and a painted scar; Polnareff's gold circlet with a green mark and a drawn feather beside it; Sylvia's
    silver frame (a band), a round lens at one side (a short cone) and a crest; Apis's red headband with a bow
    (two fins); Chester's white headband with long tails.
  - Polnareff's feather showed as a grey stick: set side-on, then front-on with its stored normal facing back
    (dark); its corners reversed, then moved to the art's side (mirrored, its corners reversed again).
  - Placement: Mae's and Earnest's unpromoted packs (Arthur's body) hang long hair below the chin, and
    chin_anchor took the hair's ends behind the neck (z +3.3, +2.5): the heads landed in the shoulders. Eric's
    sat 1.4 units low, Jaro's 1.6. *Technique:* makepack "chin" at the body's neck (-25.82, as the pack's other
    stage). Every pack head's anchor checked against the bottom of its textured face.
  - Budgets: Rick's, Vankar's, Varios's and Dongo's packs over by 1 to 11 polygons in some weapon slots. Rick's nape gone and one clump flat; Varios's forelock gone; Vankar's moustache painted and his hair
    in four strands; Dongo's beard in two rows and his hair in four strands.
  - The owner's note (9 Nov; the user: the centaur heads look good; Polnareff a bejewelled headband, nothing
    protruding from his head, longer and thicker hair; Varios a shorter Guile-style cut; Sylvia's hair close to
    SF3's Stella). The packs hold 113 to 114 head polygons (each weapon slot within 0 to 5 of its budget), so
    every change was paid for. *Technique:* scratch polycost.py (a spec's total, then without each key or gear
    item).
    - Polnareff (114): the feather gone (the art's dark streak was a spike of hair); the band 0.1 deep, its front
      painted: a red diamond with a pink facet in the middle, blue round jewels either side, green scroll lines.
      The fringe locks over the band gone, the hair spiking above it (four spikes); volume 1.3; a curtain from 100
      to -100 through the back, 0.72 long, flare 1.3, six strands; flat locks beside the face from 76 to 100
      degrees (rooted at 62 they crossed the cheek in profile).
    - Varios (112): a flat-top, headmodel's new "flat_top": the crown's rows level at y (of H), their edge over row
      2's shell times "spread". At y -0.17 and spread 1.02, then -0.05 and 1.0, it read as a chef's hat (walls
      straight up from the hairline); at -0.02 and 0.86 the walls lean in, as cropped hair. Volume 1.07, no facets,
      the hairline front 2 (all crown points then hair), back 6, the nape gone.
    - Sylvia (113): Stella's head studied (monster 155, X8PC855; scratch monhead.py, the head region lit with
      single-sided polygons culled by the SGL plane flag): teal hair close to the head, bands combed back to a tall
      bun cage at the back of the crown, gold pins. Sylvia: volume 1.08, no facets, back 6, the spikes, nape and
      crest gone; strand lines (36 polygons) and tube loops (16 each) over budget; a five-sided bun (a tube
      flaring 0.26 to 0.32) and two loops of two flat ribbons each. Open, the loops read as antennae; closed back
      onto the bun's sides they read as loops. Her lens and silver band kept.
  - The owner's second note (9 Nov; the user: Varios more of a mullet; Polnareff's headband bigger; try Sylvia with
    Stella's hair).
    - Varios (114): the flat-top kept, the back hairline at 7 and a curtain behind from 125 to -125, 0.55 long,
      four strands, jag 0.2; his beard in two rows to pay for it.
    - Polnareff (114): the front hairline a row higher (1), so the band painted across the face from 0.13 to 0.32
      shows whole (with the hairline at row 2 the shell hid its top half), its jewels and scrollwork scaled with it;
      the side locks gone to pay for the band's two more quads over the temples.
    - Sylvia (111): Stella's own hair. Her head part is a face with a cage of 22 flat teal bands over it, no scalp;
      fitted with headgear's new "mesh" (scratch stella_hair.py): scaled by the faces' heights (1.12), her chin and
      face front on ours; the depth behind the ears pressed to our head's (x 0.43: her cage runs far behind); the
      bun's pieces moved forward onto the band round the head (her gold pins, 46 polygons, joined them). The two
      strips hanging from the pins (parts 7 and 8) left out: alone they floated. Over Sylvia's close blue cap, in a
      darker blue; her own bun, loops and silver band gone, the lens kept.
  - Beetle (run15: slot 7, battle 1's two combat scenes, frames kept per scene): Aaron 34/17, Lemon 36/15, Ruce
    35/14; Chester and Rick 26/11, Apis 33/17, Kashing 34/17, Dongo and Mead 34/15; after the owner's notes
    Polnareff, Varios and Sylvia 34/15. Eric, Ken and Pelle first stopped in packart (their unpromoted field sets'
    fifth walking frame on a 44-frame host; makepack now drops it): Eric 34/15. The SF1 five from Sega's art: Ken
    and Pelle 34/15, Mae, Vankar and Earnest 26/11. Higins and Jaro: no combat scene in 4000 frames, with their
    sprites, models only and the modeller's own packs alike (their monster-based models; RANDOMIZER).
- **The healers** (9 Nov; the user: "start modelling the rest of the healers"). The roster's Priest and Monk lines
  from outside SF3 without new heads: fourteen. Karna, Sarah, Frayja (SF2), Milo (SitD), Cray, Mayfair (SFG1), Sane
  (SFG2), Knuckles, Cynthia, Morton (SFGFC) from their art; Lowe, Gong, Khris, Torasu (SF1) first as survey drafts,
  then from Sega's art (below). Sara and Dayan (kyantol faces) left with the other beasts. Recipe review_healers
  (scratch mkrecipe_h.py): the SF1 and SF2 ones on the modeller's packs (Grace, Kahn, Noon; Frayja's and Torasu's
  only stage, and Lowe's promoted one, on the High Priest, monster 62); Milo and Sane on Gort's pack (the plan's
  Dwarf, monster 20); the Gaiden ones on their earlier recipes' bodies and colours. Promoted, each keeps its head.
  - headmodel's new "tonsure" (Frayja's bowl round a bare crown, Morton's bald crown and side tufts). Grown at the
    bare edge, Morton's crown rose to the ring as a cone; then, with front and temple hairlines 0, the face was fitted
    to a forehead running to the crown (12 polygons) and his dome came out pointed. A full head's hairline (front 2)
    with the tonsure baring its front rows: round.
  - Caps and hoods as the shell in their colour, the hair below in its own: Mayfair's white cap with a red stripe
    (a "crest" from the cap's front edge, 0.24, to the crown), Cynthia's with a red jewel (a four-sided cone on its
    front: higher, it floated off the cap's curve), Khris's hood (Lemon's coif), Milo's cap, Sane's tall cylinder
    (a flat-top at y -0.42), Torasu's mitre (spread 0.8; its "rim" turns the front wall: the shell's last row there),
    Cray's turban (a rim a shade darker, the tail a tube outside the shell: at 0.62 of the half-width it was buried).
  - Fringes under caps: Mayfair's as locks from the parting down to 50 degrees crossed her eyes as grey wedges;
    near sheets alone read as a visor (Mayfair's) or a headband (Cynthia's blunt one, until jagged: 6 strands, jag
    0.14); clumps ending above the eyes joined by a short jagged sheet (ART_STYLE) read as hair, Khris's blonde
    ones a tiara until the sheet was under them.
  - Knuckles's eyes shut in a grin: the painted eye hidden (all its colours the skin's) and an arc drawn; short eyes
    in the lid colour read as black bars under the brows.
  - Karna's and Sarah's pack heads hang hair below the chin: chin_anchor took it, 0.7 and 1.4 units low; the chin
    of Khris's pack on the same body. Cynthia's blue hair came out white: her earlier recipe's head rules (Grace's
    hair to the old head's colours) recoloured the new head; makepack applies "head": true rules to it. They are
    kept for the sprites only ("on": "sprites").
- **The SF1 heads from Sega's art** (9 Nov; the user sent fantasyanime.com's page of Sega's SF1 art, saved to
  Images/Profiles/fantasyanime). Ken (orange-red hair, an open grin), Mae (a red band with long tails), Pelle (fair,
  not the survey's darker skin), Vankar (light brown hair, a painted pink nose), Earnest (silver hair across one
  eye, a painted scar), all elf-eared; Lowe (teal-blue hair, big ears), Gong (a cream cap under a blue-grey band, not
  bald), Khris (a teal hood, amber eyes, blonde side locks), Torasu (a pale mitre with a teal front, eyes shut in a
  smile, a round nose). Luke remade: Sega's Luke is beardless and black-haired, grinning with his eyes shut;
  sfcd_book_lug's bearded axe dwarf (his first head) is someone else.
  - Beetle: Karna 33/14, Sarah 34/14, Frayja 35/11, Milo and Sane 35/17, Cray 33/15, Mayfair 34/15, Knuckles 35/17,
    Cynthia 34/16; from Sega's art Lowe 35/11, Gong 32/17, Khris 34/17, Torasu 35/17, Luke 35/17 (the High Priest
    bodies, monster 62, run: Frayja's, Torasu's, Lowe's promoted). Morton stopped in packart: his pack's sprites
    (Unoma's own, 40 x 40) against a set of slot 7's wanting 48 x 32 frames; models only, 26/11 (RANDOMIZER).
- **The rest of SF1 from Sega's art** (9 Nov; the user: draft the rest of the SF1 characters from that page). Ten
  with human faces, recipe review_sf1 (scratch sf1b.py, mkrecipe_s.py), on the modeller's packs (Hayward, Masqurin,
  Kate, Campbell, Waltz, the Birdman and Wing Knight monsters, Hagane, Murasame; Hans's and Diane's promoted stage
  the Sniper monster), each keeping its head promoted. Max (on Synbios, his earlier recipe) from the SF1 art now:
  bright orange hair, a green band knotted at the side, blue eyes (the Final Conflict book's olive band and green
  eyes before), his tunic green; promoted, the art's blue-grey band. The nine without human faces (Zylo, Bleu,
  Amon, Balbaroy, Adam, Guntz, Alef, Jogurt, Domingo) not modelled: no muzzles or beaks in headmodel; their packs'
  bodies logged in Work/roster/names_and_art_log.md.
  - Hans and Diane: archer caps as the shell (Hans's yellow band its rim), the hair as coloured locks under it and a
    curtain behind; the point a broad cone from near the crown (Hans's forward and to his right, radius 0.62;
    Diane's back to her left). Their feathers first read as a sheet of paper (a quad, B and D halfway up the
    shaft); a kite with B and D a third of the way up and barbs a mid grey reads as a feather.
  - Tao's ponytail a tube rising from the back of the crown, over and down to the shoulders, tied with a short
    brown tube. Anri's long silver hair parted near the middle, a lock over one eye. Arthur's fringe swept to his
    left in four clumps, half-shut eyes, a lopsided smirk. Lyle's cream cap with a green rim over orange locks,
    painted freckles (cap and hair first a near yellow: the cap read as hair).
  - Kokichi: Gort's beard, moustache and nose, a green flying cap with a brown strap ("headband") and goggles
    (two six-sided cones on its front), big ears, white brows, squinting eyes.
  - Hanzou: a grey hood (side 7, no ears), the neck stub black, a black mask painted from 0.62 to under the chin
    (paint goes on after the mouth: it hides it), the blue band with a steel plate painted at 0.3 (at 0.22 the hood
    covered it).
  - Musashi: a steel kabuto with a darker rim, a laced neck guard (a curtain from ear height flaring 1.5, striped
    red), a blue-grey face guard painted over the lower face with a white moustache on it. His horns first as
    cones 0.75 up stood far above the helmet (gear y is of the head part's box, which runs down the neck); as
    tubes out sideways from the crest, 0.15 up at the tips, a crescent. A red band across the forehead read as a
    cap: the band in steel, a flat red knob sunk into the crown.
  - Budgets: Synbios P2 leaves Max's promoted head 97 polygons (117 was 20 over in every weapon slot): his band's
    tails, spikes and nape gone, the fringe sheet in three strands, every lock flat. Diane's cap point four-sided
    (one over).
  - Beetle: Max 26/17, Hans 34/11, Tao 33/15, Diane 34/17, Anri 34/17, Arthur 34/15, Lyle 34/14, Kokichi 36/14 (the
    Wing Knight body; his head sits on it, small in the bird's hunched poses), Hanzou 35/15, Musashi 35/14.
- **The owner's review of the first six, and the common faults** (9 Nov evening; the user, going through every head
  on the face sheet: floating bits of hair ("float"), many fringes the same triangles across the forehead, hair
  flatter than the art, sideburns standing off by the ears as downward chevrons, heads inverted against their art;
  Max's neck too thick, his hair thicker, clipping his band's side; Max promoted a thick white metal plate on the
  band; Lowe's side of the head odd, inside the ear covered; Hans's fringe, his cap's yellow rim level all round,
  its side odd; Tao's sideburns detached; Mae's hair distinct thick locks, not a spiky fringe). The faults over all
  76 heads: Work/roster/hair_audit.md (scratch audit.py).
  - **Inverted:** the review renders (scratch gouraud.py, x8view.render) drew +x on the viewer's left. The Saturn
    draws it on the right as the head faces them: Minto's feather (+x) shows right of her face in Beetle (ct
    Minto, c01 frame 420) and left in the renders. Both renderers fixed (the light's x turned too, so it still
    comes from the screen's upper left). Drawn the game's way, most heads match their art (the SF1 heads were made
    by the model's left); three made to match the old renders were the wrong way round in the game: Minto,
    Ruburan, Deanna, now "mirror": true (headmodel.mirror_spec puts their one-sided parts across; the face's light
    and shade stay on the light's side). Each head's front and three-quarter views beside the same mirrored and
    its art: scratch asym.py.
  - **Float:** locks, curtains and sideburns now start inside the shell (TUCK 0.92 of its distance out); their
    roots were on its smooth surface, which the faceted cells left gaps under, or lifted off it ("root_out",
    "lift") to clear a band. "root_out" now lifts a lock's ridge instead. Blades stay at 0.97: deeper, Max's
    back blades' long bases showed through the hair above his band in the painter's order.
  - **Chevrons:** a lock hung beside the face stood off it, folded, a point by the ear. "sideburns" lie on the face
    instead: a strip from under the shell's side edge (0.08 under it; 0.01 for another colour under a cap) bending
    once over the cheek 0.03 off it, narrowing to a blunt end; past the jaw (long hair) it hangs straight down.
    The 20 heads with such locks converted (scratch sf1c.py: two rows where the lock was folded, one where flat,
    the same polygons), and the trimmed promoted variants only their recipes hold (Deanna P1, Ian P2, Nick P2).
  - **Ears:** a human ear is two halves now, the inner (next to the head) in the shaded skin, a little forward
    and out, the outer the rim: one flat skin quad read as covered over. One polygon more an ear ("inner": false
    keeps one; Max promoted's).
  - **The six** (scratch sf1c.py): Max's neck 0.31 wide (0.4; still 0.8 long for the collar), volume 1.42, sideburns
    (his side locks had crossed the band). Max promoted the same, his band with a white plate (a quad off the
    forehead 1.9 of the band's height, a lighter top edge back to the head: headband "plate"), within his 97
    polygons (the fringe sheet two strands, the ears one piece). Lowe: five uneven strands parted toward his
    right (in place of the shared three), sideburns to the jaw, volume 1.28, the ears' hollows. Hans: the shell his
    pale hair; the cap an eight-sided cone (radius 0.86, the tip leaning back) with a yellow band level all round
    (gear "band" 0.12 high, grown 1.12); the fringe two long strands parted in the middle with blunt ends and a
    framing lock outside each; long sideburns. (A cone 1.04 wide read as a witch's hat.) Tao: sideburns, blunt.
    Mae: three thick locks with blunt rounded ends ("tip_w" 0.55 to 0.6, folded out 0.26 to 0.28), volume 1.3,
    long framing hair to below the jaw; her band as it was.
  - New in headmodel: "tip_w" and "round" on locks, "sideburns", "mirror", the headband's "plate" and "knot" (the
    tails' column: 135 behind an ear), ears' "inner".
  - Every review pack rebuilt (Work/roster/recipes/review_all.json: one recipe per pack, the specs brought up to
    date by scratch resync.py; six makepack processes at once, their last step, setjson.batch over the whole out
    folder, then run once more alone: at once they removed each other's frames). Over budget only Deanna's P1, by
    one in each weapon slot (the ears' hollows): her P1 ears one piece each. Jaha's and Aaron's dark sideburns
    under the bandana and the pot narrowed to strips (30 degrees wide, they read as squares).
  - Beetle (slot 7, both combat scenes): Max 26/17 (his promoted head, the plate in the close-ups), Lowe 35/11,
    Hans 34/11, Tao 33/15, Mae 26/11, Deanna 35/10, Jaha 35/17, Minto 25/14.
- **Masqurin's collar** (4 Nov). The reddish pieces under Natasha's chin (and Pyra's and Karry's) were not
  Masqurin's hair: her neck part (the part before the ponytail, 4 polygons under the jaw, skin with red stripes)
  and her collar (the torso's textures 25 to 28 unpromoted, navy with a red lining; 25 to 29 promoted, dark red
  with gold trim; the same numbers in every weapon slot). Our heads' jaws are narrower than hers, so both show.
  *Technique:* the head drops the neck too ("drop": ["-1", "-2"]: our head brings its own neck stub), and a
  stage rule recolours the collar's red: navy for Pyra and Karry (both stages), dark slate for Natasha (her art's
  collar), the gold trim kept.
- **Painted shading** (2 Nov). Masqurin's face textures carry soft painted shading; Synbios's and Julian's are
  nearly plain skin. *Technique:* "shading": stacked faint shapes under the hairline, in the eye sockets, down
  the nose's shaded side, under the lower lip and along the chin, kept off the face's sides where it meets the
  flat skin polygons (a darker edge there would show a seam). Strength 1.0 is mild, nearer Synbios than
  Masqurin.
- **No imaging library**. makepack runs under `python -I`, so the painter is a small scanline rasteriser of its
  own (polygons, lines, ellipses, alpha, pasting through a mask).

## Checks

- Lit renders from eight angles beside the disc references at one scale; the full model beside the art.
- Beetle: the pack in Julian's slot, battle 301, both combat scenes (the second is the polygon-limit test).
  Mars, Pyra and Karry (first versions) ran both scenes; the faces, bows, ears and Karry's mark read at the
  opening close-up. Mars's second version (blades, nape, facets, 97 polygons) and Ian (headband, side strands,
  107) ran both scenes too; Ian's band, knot tails and fringe hold up in the game's camera.
  With the new size, chin placement, face outline and eyes, Mars and Ian ran both scenes again, their heads on the
  collar like Synbios's.
  On faces copied from the disc, with the new eyes and Medion's fringe, Mars, Ian, Pyra and Karry all ran both
  scenes (Ian's P2 within Synbios P2's budget after its trim).
  The varied mouths, brows and eyes (4 Nov) change textures only: the same polygons and texture sizes.
  With the texel-grid painter (4 Nov) Mars, Ian, Pyra, Karry, Nick and Natasha all ran both scenes (lit frames
  scene 1 / scene 2: 35/10, 35/14, 24/15, 24/15, 35/15, 25/17). Natasha's close-up reads as the disc's faces do:
  dark lid bars, green irises, the block highlights. Seen there: reddish pieces at her collar, which turned out
  to be Masqurin's red-striped neck and red collar, not her hair (Face painting, "Masqurin's collar"). With the
  neck dropped and the collar recoloured, Pyra (unpromoted body) and Natasha (promoted) ran both scenes again
  (35/15 each); the collar checked in close renders (scratch neckzoom.py), the camera not coming close that run.
  With the owner's fourth notes (5 Nov): Max, Odd-Eye and Deanna, their packs rebuilt with the head centred on the host's face, ran both scenes again (26/17, 34/10, 35/10); the other new heads' packs rebuilt for the same change of place, not run again.
  With the owner's third notes (5 Nov): Max, Odd-Eye, Sig and Dawn ran both scenes again (26/17, 34/10, 35/17, 33/17).
  With the owner's second notes (5 Nov): all seven ran both scenes again (frames scene 1 / scene 2: 26/17, 35/10, 34/10, 34/17, 25/17, 35/17, 33/17).
  With the owner's notes on seven heads (5 Nov): Max, Deanna, Odd-Eye, Hawel, Minto, Sig and Dawn all ran both scenes again (frames scene 1 / scene 2: 26/17, 35/10, 34/10, 34/17, 25/17, 35/17, 33/17; Hawel's on his pack rebuilt with the lines left out past the hairline). The camera came in on Max (promoted): his fringe reads as a mass over his forehead and headband (Work/review_max_fringe_ingame.png).
  Odd-Eye, Hawel, Minto, Sig and Dawn (5 Nov) all ran both scenes (frames scene 1 / scene 2: 34/10, 34/17, 25/14, 35/17, 33/17), on their promoted bodies in the test slot; Hawel's promoted violet top was turned near black after the run (colours only). The camera came in on Minto: her bun, pin and eyes read at the game's size (Work/review_minto_ingame.png).
  Deanna, Ruburan and Kojirou (5 Nov) all ran both scenes (frames scene 1 / scene 2: 35/10, 35/17, 34/15), Ruburan on Hagane's rig and Kojirou on Jubei's in Julian's slot. The camera came in on Ruburan: his ears, rings, eyes and grin read at the game's size (Work/review_ruburan_ingame.png).
  With the eyes in place and drawn in level runs, the two-tone noses, skin undersides, the nape's segments capped, every head on Medion's layout and the temples' hairline at row 2 (5 Nov): Mars, Pyra, Karry, Nick, Natasha, Ian, Max, Sheela and Pazort all ran both scenes (frames scene 1 / scene 2: 35/10, 34/14, 34/14, 35/15, 34/14, 35/14, 26/17, 35/15, 33/17). The camera came in on Max at the same moments as on 4 Nov: the hair under his chin is gone, the jaw's underside skin and the neck in shade below it (Work/review_max_chin_ingame.png); the others were seen from behind and beside, whole.
  With the lens eyes, level texture rows and wider mouths, and Max, Sheela and Pazort (4 Nov): Mars, Pyra, Karry, Nick, Natasha, Ian, Max, Sheela and Pazort all ran both scenes (frames scene 1 / scene 2: 34/12, 34/14, 34/14, 35/17, 34/14, 35/14, 26/17, 34/15, 33/17); Pazort on the Dark Mage's rig in Julian's slot. The camera came in on Max (Work/review_max_ingame.png): the lens eyes, brows, band and fringe read at the game's size.
  With the faces on the disc's polygons (4 Nov): Mars, Pyra, Karry, Nick, Natasha and Ian all ran both scenes (frames scene 1 / scene 2: 35/10, 34/14, 34/14, 35/15, 34/14, 35/14). The camera kept behind and beside them this run (no close-up of the faces); the heads draw whole at every angle shown, Natasha's cheek in profile and the far shots facing the camera (Work/review_faces_ingame_layout.png).

## Open

- Julian's shell edge is jagged all round (points along the hem); ours is a straight band edge.
- Sculpted hair silhouettes: the disc's big swept masses (Julian's side hair) are hand-placed triangles, ours a
  lattice plus pieces.
- Long hair against a disc reference (Masqurin's ponytail part, Grace's hood).
- Sprites still show the base's head.
- Faces on the disc's polygons: about half the S3 cast's faces fit as layouts (57 of 104 tries under
  Mars's and Karry's hair). Since the sides grow out to the 95 degree column, Murasame's and Justin's fold a
  side hair polygon under Karry's hair (the face's outline points put into it run past the column) and are
  refused; the old men's (Campbell, Noon) turn a polygon over. Refused faces fall back cleanly.
- The temples' square hairline step eases into the disc face's top edge where it runs over it (an arch): kept
  for the user to judge; a true notch would need the face cut along the step. (Since 5 Nov the temples' hairline
  is at the front's row on every head, so there is no step at the temples.)
- All nine heads are on Medion's layout now (the one whose eye polygon holds the eye under their hair); others
  could serve if their eye polygon survives the hairline (scratch eyecross.py).
