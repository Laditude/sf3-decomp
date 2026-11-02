# Replicating S3's head style: technique log

How the combat models' heads on the disc are built, and how `tools/randomizer/headmodel.py` copies each trait for
heads made from nothing (makepack: a stage's "head": {"new": spec}). Each entry says what we measured on the disc,
the technique and its spec option, the values that worked, and how it was checked. Newest entries at the end of
each section. Measuring tools (scratch, not in the repo): a per-polygon dump of a head part (how far each point
stands off the skull, sort byte, double-sided flag, which points are shared) with a numbered wireframe over a lit
render, and a sheet of the same heads from eight angles at one scale.

References studied so far: Synbios U and P2, Julian U, Medion U, Masqurin P1 and P2, Grace P1; for faces and eyes
every party member's head front-on at tiers 0-2 (scratch eyestudy.py, measure.py: face outline, neck, eye boxes
and pixel classes).

## Budget and structure

- **Polygon count** (2 Nov 2026). Disc heads are 93 to 106 polygons in the head part (Synbios U 94, P2 97,
  Julian 104, Medion 96, Masqurin 93 plus a 20-polygon ponytail part). A model may not pass its base's own total
  or 483 (ENGINE_NOTES: more hangs a combat), so a new head on Synbios P2 must stay at 97.
  *Technique:* aim at the base's own head count; spend polygons on the face and the hair's outline, not on what the
  camera hardly sees: the crown and the underside fans pair their triangles into quads, and the neck's back face
  is left out when the nape covers it. Per-stage spec overrides (the recipe builder's "head_stage") trim a stage
  that has less room: Ian's P2 head drops its top blades and headband tails (107 to 97).
- **Flat versus textured** (2 Nov). About three quarters of a head's polygons are flat-coloured (attribute mode
  0x4C4); the face is 20 to 26 textured ones (0x4AC), each with its own small texture, 8 to 64 texels wide.
  *Technique:* skin cells of the skull lattice within 60 degrees of the front are textured; everything else is
  flat. Each face polygon's texture is sampled from one front-view painting through the polygon's corners (VDP1
  maps a texture's corners A B C D, top left clockwise, onto the polygon), 18 texels a model unit.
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
  Tips at 0.5 of the head's height, 0.12 out.
- **Back hair over the neck** (2 Nov). Synbios's back hair comes down to a point at the nape, hiding the neck;
  ours showed a bare square neck from behind.
  *Technique:* "nape": a fan from the shell at the nape to a point below it, angled in toward the neck ("in":
  0.75; straight down it stood out as a ledge). One triangle for Mars, two for Ian.
- **Framing strands** (2 Nov). Julian has long pointed locks hanging at the sides of the face down to the jaw.
  *Technique:* blades pointing down at the temples (Ian: at 88 degrees, height 0.42, width 0.36, root 0.3).
- **Long hair** (2 Nov). *Technique:* "curtain": a strip from the shell round the back, flaring out, with jagged
  ends and alternating strand colours ("stripe"). Used for Karry; not yet compared with a disc reference.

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

## Open

- Julian's shell edge is jagged all round (points along the hem); ours is a straight band edge.
- Sculpted hair silhouettes: the disc's big swept masses (Julian's side hair) are hand-placed triangles, ours a
  lattice plus pieces.
- Long hair against a disc reference (Masqurin's ponytail part, Grace's hood).
- Sprites still show the base's head.
