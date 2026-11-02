# Replicating S3's head style: technique log

How the combat models' heads on the disc are built, and how `tools/randomizer/headmodel.py` copies each trait for
heads made from nothing (makepack: a stage's "head": {"new": spec}). Each entry says what we measured on the disc,
the technique and its spec option, the values that worked, and how it was checked. Newest entries at the end of
each section. Measuring tools (scratch, not in the repo): a per-polygon dump of a head part (how far each point
stands off the skull, sort byte, double-sided flag, which points are shared) with a numbered wireframe over a lit
render, and a sheet of the same heads from eight angles at one scale.

References studied so far: Synbios U and P2, Julian U, Medion U, Masqurin P1 and P2, Grace P1.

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

- **Narrow pointed jaw** (2 Nov). Synbios's lower face narrows to a point at the chin, the cheeks cut in under
  the cheekbones. Our first heads had a broad, round lower face.
  *Technique:* the jaw line (chin, jaw angle under the ears, nape) is a table in head fractions; spec "jaw" scales
  its width from the chin to under the ears. 0.86 for Mars and Ian.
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

- **Eyes** (2 Nov). The disc's eyes are the face's main detail: large, a dark upper lid, the iris dark above and
  light below, a highlight.
  *Technique:* "eyes": an almond of white, the iris in bands from dark to light, the pupil and a highlight (drawn
  on a layer cut to the almond), a heavy upper lid thickest at the outer corner, which it overshoots; a light
  lower lid. Both highlights on the same side (the light's). Then brows, the nose's shadow, the mouth.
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

## Open

- Julian's shell edge is jagged all round (points along the hem); ours is a straight band edge.
- Sculpted hair silhouettes: the disc's big swept masses (Julian's side hair) are hand-placed triangles, ours a
  lattice plus pieces.
- Long hair against a disc reference (Masqurin's ponytail part, Grace's hood).
- Sprites still show the base's head.
