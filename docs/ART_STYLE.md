# S3 art style guide

The rules new art must follow to sit beside Scenario 3's own. Every rule here was measured on the disc or set by
the project owner; the measurements, what was tried and why, are in `docs/HEAD_STYLE.md` (the technique log). When
a rule changes, change it here and log the reason there. Numbers are given in the units named with them; "face
units" are fractions of the distance from the eye line to the chin (U), across from the face's middle.

Scope so far: combat models (the 3D battle scenes), mostly their heads. Field sprites, portraits and bodies are
listed under Not yet studied; nothing here should be applied to them without measuring them first.

## 1. Combat models: budget and construction

- **Polygons.** A model may not pass its base's own polygon total or 483, whichever is larger (more can hang a
  combat). A head part is 93 to 106 polygons (Synbios 94 to 97, Julian 104, Medion 96); aim at the base's own head.
- **Spend polygons where the camera looks:** the face, the hair's outline, spikes and locks. Pair triangles of one
  colour into quads on the crown and under the jaw; leave out faces nothing sees (the neck's back under the nape).
- **Mostly flat colour.** About three quarters of a head's polygons are flat-coloured; only the face (20 to 26
  polygons) is textured. Hair, ears, neck and headgear are flat.
- **One colour per surface.** Hair is a single flat colour on every reference; its light and shade come from the
  engine's gouraud lighting over the faces' angles. Do not paint shading into hair, and do not use two hair colours
  for light and shade. Shape the geometry (facets, ridges) so the light breaks on it.
- **Textures** are small, one per polygon, 8 to 64 texels wide in multiples of 8, painted for that polygon's own
  shape. Mirrored halves of the face share a texture (flipped). Eyes are stored at about half the vertical detail
  they show (Synbios's eye 24 x 8 texels on a 1.81 x 1.31 polygon): about 26 texels a unit across and 12 down on
  the eyes' polygons, 16 a unit elsewhere on the face. No transparent texels on the face.
- **A few clear face planes.** The disc's textured face is 18 to 26 polygons over only 17 to 26 points, mostly
  triangles fanned from a few points, neighbouring planes meeting at 25 to 40 degrees: under the engine's
  per-vertex light it reads as a bright front, darker cheeks and a chin wedge. Keep the face's points few and
  its own (not shared with the hair), so its light comes from its own planes; many shallow folds light as a
  banded gradient. New heads build the face on a disc face's own polygons (the first of "face" that fits:
  headmodel.disc_face), the hairline and the head's width kept from the spec; judge the lighting in renders lit
  per vertex (scratch gouraud.py), never flat per polygon.
- **Draw order.** Locks of fringe that hang in front of the face sort by their nearest corner (sort byte 0xC1),
  so they draw over the forehead.

## 2. Head proportions

- **Size** (Synbios, front-on): face 3.0 units wide at the eye line, 1.9 from the eye line to the chin, 4.2 from
  the top of the hair to the chin. Skull defaults 3.2 x 3.9 x 3.5 (width, top to chin, depth); eye line at 0.53 of
  the height.
- **The head ends at the chin.** The body's collar or scarf supplies the neck. Place a head by its chin on the
  host's chin; any neck is a stub (0.3 units) hidden in the collar. No long or thin necks.
- **Face shape: copy it, don't invent it.** Jaws, cheeks, nose and brow are generic across the cast; take them
  from a disc face ("face": a character's name, or several weighted). The textured face is a broad mask reaching
  the sides of the head (half-width 0.84 to 0.9 U), a flat band across the eyes and a wedge down to a small chin;
  the jaw runs straight back under the ears.
- **Acceptable faces lie between Synbios (slim) and Julian (full).** Width at fractions of the way from the eye
  line to the chin, over the width at the eye line: Synbios 0.97 / 0.86 / 0.65 / 0.27 at 1/4, 1/2, 3/4 and 0.9;
  Julian 0.99 / 0.97 / 0.53 / 0.22. Cheeks stay full to about halfway, then the face tapers fast to the chin. No
  sharply angled chins with hollow cheeks. Choose the source face by build and age: Synbios, Medion or Julian for
  young men; Murasame for a sterner one; Marky for young women; Syntesis for elves.

## 3. Personal features

What tells characters apart is the eyes, mouth, brows, hair, ears and gear; choose these after the character's
own art, within the ranges below.

### Eyes

- **Place.** Iris middles 0.40 to 0.47 U from the face's middle (Medion 0.40, Synbios 0.47): about halfway out
  across the face. The gap between the eyes is a little less than an eye's width. On the eye line, which is
  just over half the head's height from the top.
- **Size.** Each eye, lid included, about 0.45 to 0.5 U wide; height 0.6 to 0.9 of the width, rounder for
  younger or gentler characters (Medion), narrower for stern ones (Murasame).
- **An eye reads as a dark mass.** The upper lid is a solid black (or near-black, tinted) crescent, thickest
  over the iris (about a third of the eye's height there) and thinning to the corners, its outer end flicking out
  past the corner. Below the lid the iris is near black only in its top rows; its colour shows from about the
  middle down, then a lighter colour, and the highlights.
- **Shape: a lens, or a block for a few.** Measured off the stored textures (every near-black and white texel
  placed on the model), most disc eyes are lenses pointed at both corners, the inner corner lower: Synbios,
  Medion, Masqurin, Murasame, Marky, Syntesis, the eye filling 0.33 to 0.54 of its bounding box. Julian's,
  Justin's and Irene's are blocks (a flat top, near-vertical sides), filling 0.70 to 0.83. Lens by default; block
  for a character whose art is squarer. (Corrects the 4 Nov rule "blocky, not a lens", read off a few renders:
  ours, blocks with a full-width lid bar running down the outer side, filled 0.54 to 0.64 and looked square.)
- **Below the eye.** A lens has a thin dark line under its outer part, running up into the lid's flick (Synbios,
  Medion); a block is open over a band of brown skin shadow. A heavy dark lower lid only for characters whose art
  has one (Marky).
- **No eyelashes** on anyone, women included (the owner: incongruous). Women's eyes differ by shape, a dark lower
  lid, colour, and softer brows.
- **Vary the eyes a little** between characters: the upper lid's curve (flat for calm or stern, rounder for
  young or eager), the lower lid's depth, tilt (0 to 10 degrees), the iris's width and the highlights' size.
  Keep every eye inside the ranges here; a cast with one eye shape repeated looks stamped.
- **Iris** 0.41 to 0.43 of the eye's width (read straight off the stored textures), filling the eye's height and
  cut by the lid; dark under the lid, its colour from about the middle, lighter below, a darker rim. Pupil narrow
  and upright, about 0.4 of the iris's width.
- **Highlights:** one large pure-white block high on the iris, just under the lid (Synbios's a bar the iris's
  width), often a small one low on the other side; on the same side of both eyes (toward the light: the viewer's
  left), not mirrored. Blocks, not round dots or crosses.
- **White:** small wedges in the corners only (4 to 14 percent of the eye), pure white or one light grey. No pale
  ring round the iris. Too much white or light grey is the commonest way a new eye looks wrong.
- Colours: any iris colour the character's art gives; the lid near black, tinted toward the hair or skin.

### Brows

- Thick bars sitting on or just above the lid (Medion's nearly touch it; Irene's are the lid's top), about the
  eye's width or longer, in the hair's colour or dark brown (Medion yellow, Syntesis green, Murasame dark brown).
  Mostly near level: on the texel grid a thin slope turns into a staircase, so slope only thick brows, and only a
  little.
- **Every character's brows are their own.** The disc's range: Medion's broad arcs reaching past the eyes,
  Murasame's straight heavy bars sloping down to the nose, Syntesis's and Hayward's long thin arcs, Irene's short
  blocks low over the lid, Cybel's thin stepped bars, Harold's rough arcs. Choose weight (thin 0.02 to heavy 0.045
  of the head's height), arch, taper toward the outer end, length and tilt: angled down toward the nose for stern
  or determined, level for calm, inner ends raised for gentle or worried. No two characters in one cast share a
  brow.

### Mouth and nose

- Mouth: straight chunky strokes in a dark skin brown (not red), often broken in two, with lighter lit blocks
  under them (the lower lip) and a darker block lower (the chin), 0.57 to 0.67 of the way from the eye line to the
  chin. Width, measured off the textures: the men's 0.26 to 0.36 of the eye line to the chin (Medion 0.31,
  Murasame 0.28, Justin 0.36, Irene 0.26; headmodel "w" 0.15 to 0.21); the women's a little narrower (w 0.10 to
  0.13). Ours were 0.10 to 0.12 for the men, half the disc's. No curves. A red or tinted mouth for some women
  (Marky's purple). Both corners up at a small width reads as a cat's mouth: lift one, or widen it.
- **Mouths are seldom symmetric and never one shape for the cast.** The disc's: a mark off to one side and slanted
  (Synbios), one corner up (Medion), two short strokes (Julian, Murasame), an L at one corner (Justin), open
  (Cybel), wide and flat (Irene), a dot (Kate), a zigzag (Harold, gritted). Pick one after the character's
  temperament: a lifted corner for confidence, flat strokes for calm, open for eager, small for shy or serene.
- **Make the mark readable.** Face textures are about 16 texels a unit: a mouth needs about 0.018 of the head's
  height in thickness, a colour well darker than the skin (the men's a dark brown-red, not pink), and any
  asymmetry 0.02 or more, or it blurs back into a mirrored smile.
- Nose: a clear tan shadow block on one side under the tip, about 0.35 to 0.45 of the way down (Synbios,
  Murasame, Julian), sometimes a light block on the bridge (Medion); no outline. Not a faint smudge on the middle
  line.

### Ears

- Human: one large flat quad each side, angled out and back, at the eye line to the nose. Elf: a long two-triangle
  blade (a light and a shaded half), length and rise per character.

### Hair

- A shell over the skull, grown out about 1.14 to 1.24 of the skull's size, faceted so the light breaks into
  ridges running down from the crown (every other column out).
- **The fringe never covers the eyes.** Front hair ends above the brows (Medion's lower edge at -0.48 to -0.55 U
  above the eye line right across the forehead, the parting a shallow point in the middle). Any lock longer than
  that hangs beside the eyes, 70 degrees or more from the front (Medion's side locks at the face's edge, down to
  the cheeks). Locks in front of the face are short pointed triangles, tips just in front of the forehead.
- **The temples stay clear to the eye's outer corner;** side hair covers the ears and the head's sides, not the eye
  band.
- **Spikes are blades:** three-sided pyramids whose base is long and narrow, pointed toward the tip and wide at the
  trailing end, so each sweeps from a broad root to a long point. Even-based cones read as a hedgehog.
- **Back hair** comes down to a point over the nape, angled in toward the neck, hiding it from behind.
- Long hair hangs as strips with pointed ends; strands may alternate between two close shades of the hair colour.
- Silhouette and colour are the character's: follow their art for parting, length, spikes and stray strands.

### Bands and gear

- A headband is painted into the forehead's textures where it crosses the face and built as flat quads only where
  it passes over hair (Julian's); knot tails hang behind. It sits on the forehead above the brows; the fringe may
  fall over it.
- Rings of gear round the whole head stand off the face; use them for crowns and circlets, not headbands.

## 4. Face painting

- **Draw on the texel grid.** The disc's faces are pixel art: features built of horizontal and vertical strokes
  and blocks with hard steps between a few colours (black, white, the iris's two or three, the skin's shadow).
  Do not draw smooth shapes and average them down: every edge gets a fringe of blended texels and the face looks
  airbrushed. Gradients only in the skin's faint shading. (headmodel: each feature texel is the colour drawn at
  its middle; a face of flat skin holds about 15 colours.)
- **Features at least a texel or two.** Face textures are 16 texels a unit (26 across and 12 down on the eyes'
  polygons): a brow 0.03 of the head's height or more, a mouth stroke 0.02, a lid bar a third of the eye. Thinner
  marks come and go between texels.
- **Rows run level under the features.** A texture's rows follow its polygon: a quad's from its A-B edge to its
  D-C, a triangle's (corners C = D) parallel to its A-B edge, so each takes its most level edge as A-B. Where a
  layout puts a diagonal across an eye (Synbios's), the rows there slant and tall texels saw the lid's and brow's
  level edges into teeth a row high: those polygons take square texels (26 a unit both ways). Faces with polygons
  sitting level over the eyes (Medion's band) keep the disc's tall ones.

- Skin is one flat tone with faint painted shading at most: under the hairline, in the eye sockets, on the nose's
  shaded side, under the lower lip and along the chin, in stacked faint shapes so the edges fade. Keep it off the
  face's edges, where the textured face meets flat skin polygons (a darker edge shows a seam). Synbios's and
  Julian's faces are nearly plain; Masqurin's are the most shaded.
- Blush (two soft ellipses on the cheeks) for some young women only.
- Marks (forehead jewels, tattoos) are painted, small and flat-coloured.

## 5. Checks before a head is shown or shipped

0. Previews light per vertex and sort as the Saturn does (scratch gouraud.py: locks with sort byte 0xC1 by their
   nearest corner; sorted by their middles a face polygon hid Max's fringe).
1. Front-on, unlit, at one eye-line-to-chin scale beside the disc faces it is meant to match (scratch eyecmp.py,
   feat.py; ZOOM=2 for the features): eye place and size, mouth height, brow place, fringe edge. Then beside the
   rest of the cast: no two share a mouth or brow, and the eyes differ a little.
2. Measured face outline and eye numbers against section 2 and 3 (scratch measure.py).
3. Lit renders from eight angles beside Synbios and the source face (angles.py, prev2.py), and the full model
   beside the character's art.
4. Polygon count against the base's and 483 (makepack warns).
5. Beetle: the pack in a slot, battle 301, both combat scenes run, the head read at the opening close-up.

## Not yet studied

- Field and battle sprites, portraits, and bodies: no rules yet.
- Julian's jagged hair hem (points all round the shell's edge) and the disc's hand-placed hair masses.
- Long hair and hoods against a disc reference (Masqurin's ponytail part, Grace's hood).
- Older faces (Edmund, Arthur) and non-human heads: the rules above are for young humans and elves.
- The heads still to model, surveyed from the art (Work/roster/head_survey.md, 4 Nov): of 155 characters from
  outside SF3, 63 young faces with headwear (headbands, hoods, open and closed helms, hats, circlets, mitres,
  turbans), 24 old faces or facial hair (moustaches to waist-long beards), 34 non-human heads (birds, beasts,
  dragons, robots, kyantol muzzles), 14 with the face hidden, 15 young faces with hair only, 5 on the base's own
  head. Each new kind needs its rules studied on the disc's own examples first (Edmund, Arthur, Hagane, the
  birdmen, Frank) before it is made.
