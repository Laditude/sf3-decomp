# S3 art style guide

The rules new art must follow to sit beside Scenario 3's own. Every rule here was measured on the disc or set by
the project owner; the measurements, what was tried and why, are in `docs/HEAD_STYLE.md` (the technique log). When
a rule changes, change it here and log the reason there. Numbers are given in the units named with them; "face
units" are fractions of the distance from the eye line to the chin (U), across from the face's middle.

Scope so far: combat models (the 3D battle scenes), mostly their heads. Field sprites, portraits and bodies are
listed under Not yet studied; nothing here should be applied to them without measuring them first.

## 1. Combat models: budget and construction

- **Polygons: 512 is the defender model limit.** A combat model over 512 polygons (every part, the weapon too)
  crashes the scene the moment it is attacked (measured 13 Nov: 512 ran, 513 crashed; RANDOMIZER.md "The combat
  polygon limits, measured"). Attacking, up to 704 ran, but every unit is attacked sooner or later, so a model
  stays at 512 or fewer; no model on the disc passes 512. makepack still holds new packs to their base's total or
  483, whichever is larger, until that budget is raised. **Textures: 0x1C000 bytes a model** (a combat side's
  room; past it the last textures draw with other texels, a lower half gone, Medion on Kate's rig). A head part is 93 to 106 polygons (Synbios 94 to 97,
  Julian 104, Medion 96); aim at the base's own head.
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
- **Each eye inside one polygon.** On every disc face each eye lies in one face polygon, no edge across it, so its
  texels are one regular grid (Medion's: one quad from the face's middle to its side across the eye band). An
  eye split over two or three polygons, triangles among them, meets their differently slanted grids along its lid
  in teeth a texel high, which read as lashes. New heads take the layout whose eye polygon holds the eye under
  their hair (Medion's for all nine so far: a small weight of Medion in "face" gives its layout while keeping
  the face's shape; Synbios's put an edge through the eye's outer part, Marky's set the eyes high and far out
  into the side hair), paint the eye where the copied face's own sits in it, and keep the temples' hairline
  above the eyes (row 2), or its points cut the eye's polygon.
- **Draw order.** Locks of fringe that hang in front of the face sort by their nearest corner (sort byte 0xC1),
  so they draw over the forehead.

## 2. Head proportions

- **Size** (Synbios, front-on): face 3.0 units wide at the eye line, 1.9 from the eye line to the chin, 4.2 from
  the top of the hair to the chin. Skull defaults 3.2 x 3.9 x 3.5 (width, top to chin, depth); eye line at 0.53 of
  the height.
- **The head ends at the chin.** The body's collar or scarf supplies the neck. Place a head by its chin on the
  host's chin; any neck is a stub (0.3 units) hidden in the collar. No long or thin necks. The host body's own
  neck piece stays and shows under the chin when the camera looks up: colour it as the character's neck or
  collar (Synbios P2's black choker read as a hole in Max's neck). Where the head tilts back in combat, the stub
  wide and long enough to fill the collar's opening (Max's 0.4 of the width, 0.8 units down: at 0.32 and 0.3 the
  background showed between his chin and chest).
- **Centred on the body.** The head goes where the host's face was: its chin on the host's chin, across at the
  middle of the host's face (its textured polygons), not of its lowest part: a host's hair swept to one side
  (Synbios P2's) put Max's and Deanna's promoted heads 0.35 units off their necks.
- **A host head hanging hair or a beard below its chin** misleads the chin's place (its lowest point in front is
  the beard's tip, or among long hair the hair's ends behind the neck): set the chin by hand at the body's neck
  (makepack "chin": Gort's and Gyan's dwarf packs, Obright's, Mae's and Earnest's unpromoted packs, whose heads
  landed behind their necks, Eric's and Jaro's a unit and more low). Compare each pack head's anchor with the
  bottom of its textured face before building on it.
- **Skin under the jaw.** Seen from below, every disc head's underside is skin; hair that hangs lower than the jaw
  (Julian's, Justin's, Honesty's, Arthur's, Waltz's) hangs behind the neck. A combat camera low in front sees
  it when the head tilts back.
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
  across the face. The gap between the eyes is a little less than an eye's width. Each eye's middle (lid top to
  its lowest dark or white texel) is about 0.1 U above the eye line (where its whites are: they sit low in the
  eye): Synbios 0.11, Medion 0.12, Marky 0.17, Kate 0.12, Irene 0.10, Masqurin 0.10, Murasame, Syntesis and
  Justin 0.08, Julian 0.07; the eye from about 0.27 above the line to 0.05 below. (New eyes sat centred on the
  line until 5 Nov: 0.1 U low on every head.)
- **Size.** Each eye, lid included, about 0.43 to 0.55 U wide (Marky's 0.66) and 0.28 to 0.40 tall: rounder for
  younger or gentler characters (Medion), narrower for stern ones (Murasame 0.28); the young women's taller
  (Kate 0.40, Pappets 0.46, Marky 0.37, Jade 0.35).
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
- **Make a girl read as one** at the game's size: Marky's face weighted most, the eyes larger and rounder with a
  dark lower lid, thin raised arched brows, a small tinted mouth, blush (Dawn, on a third of Medion's face with
  heavier level brows and a brown mouth, read as a boy).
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
- Colours: any iris colour the character's art gives; the lid near black, tinted toward the hair or skin. Odd
  eyes, one colour each, where the character has them (Odd-Eye: "iris_right").
- **Eyes shut in a grin** (Knuckles's): the painted eye hidden (every colour of it the skin's, no pupil, no shine)
  and an arc drawn over its place ("paint" "line", raised in the middle), thinner than the brow above it. Short
  eyes in the lid colour read as two black bars under the brows.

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
- Nose: two clear tones, no outline: a tan shadow block under the tip and a shaded strip down the side away from
  the light, a lit block on the bridge (Synbios, Medion, Justin, Murasame, Waltz). 0.1 to 0.15 U wide and 0.15 to
  0.2 tall in all, the tip 0.4 to 0.5 U below the eye line. Not a faint smudge or a thin peg on the middle line
  (ours were a third of that until 5 Nov).

### Ears

- Human: a large flat piece each side, angled out and back, at the eye line to the nose, in two halves: the half
  next to the head in the shaded skin (the hollow), set a little forward and out, and the outer half (the rim) in
  the skin. One flat skin quad read as covered over from the side (the owner on Lowe, 9 Nov). Elf: a long
  two-triangle blade (a light and a shaded half), length and rise per character.

### Hair

- **Trace each character's own hair from the art, lock by lock** (the owner, 30 Nov: "relying on hairstyle
  templates"; Palsis's centre parting squaring off the sides of his hair). Read the art's head close-up for the
  parting, where each mass of hair goes (up off the parting, over the forehead's corners, out at the temples,
  straight down), its outline from the front and side, and its length, then lay each mass as a clump along that
  path (headmodel "clumps": a strip along a spine of [deg, y, out] points, a roof along it where it is seen close,
  flat where it hangs; [x, y, out, "f"/"b"] points for hair combed straight back). Long hair is all clumps with no
  shell under it ("shell": false: the disc's hair is its outside only). The shell, curtains and locks below remain
  for short hair under the clumps and for heads not yet traced.
- **Hair is solid masses, not strands** (the owner, 1 Dec: the clumps read as long strands with bits missing). Lay
  each mass of hair as one sheet (headmodel "masses": columns of points from root to tip side by side, joined into
  quads), its locks shown by "facet" ridges and a jagged end, not by separate strips with gaps between. Clumps stay
  for a few loose wisps and short tufts. The masses set the hairline: the skull's hair cells under them are not
  drawn (free), every one must lie under a mass (hairlab HAIRLAB_BARE draws the uncovered ones magenta), and where
  a mass cannot reach (behind the ears) the hairline ("behind") makes those cells skin. A parting shows skin.
- **Close-cropped** hair is the shell alone, tight (volume about 1.04), no locks; a close-cropped beard one row
  lying on the face (length about 0.06, out 0.02).
- **Inside the polygon room.** A head costs what its base leaves: the base's heaviest weapon sub-model plus the
  head stays within 483 polygons (makepack; Edmund's second weapon adds 72, so his heads have about 100 to 125).
  Ridges (two polygons a step) where hair is seen close, one flat polygon a step where it hangs or lies behind;
  a moustache "flat" and a beard of one row where the room is short.
- A shell over the skull, grown out about 1.14 to 1.24 of the skull's size, faceted so the light breaks into
  ridges running down from the crown (every other column out).
- **A fringe is strands, never a block.** A fringe may fall over the eyes (the owner, 5 Nov: covering them was
  never the fault; a fringe that reads as one solid block across them was), as the disc's do (Jade's and
  Primula's points between the eyes, Arthur's locks across one). Build it of separate pointed strands, broad at
  the root and overlapping there, with gaps between their points, standing off the face (the locks' "out") so the
  eyes show between them from the front and clear behind them from the side. Not the hair shell cut low across
  the eyes, and not one wide flat piece. Where the art's fringe stops above the brows, end it there (Medion's
  lower edge at -0.48 to -0.55 U above the eye line, the parting a shallow point in the middle; longer locks
  beside the eyes, 70 degrees or more from the front, down to the cheeks). Deanna's (5 Nov) is the pattern for
  one swept across an eye: five strands from the parting, each longer than the last, the eye showing through.
- **A thick fringe is a mass of broad clumps** where the art draws one (Max's, Deanna's, Odd-Eye's): the locks
  rooted low on the shell, just above the hairline, so their broad roots cover the forehead and overlap there,
  folded well out and halfway down (headmodel "ridge" 0.24, "swell" 0.45): a mass with a jagged lower edge, gaps
  between its points. Rooted high on the crown, the same locks read as thin strands over a bare forehead.
  **Joined to the hair:** under the clumps a short sheet across the front from just above the hairline, jagged at
  its edge and longer on the side the fringe sweeps to (a curtain "near", "lengths"), so fringe and hair are one
  mass; alone, the clumps hung apart from the hair (Odd-Eye's). **Over any headband:** the clumps folded out past
  the band ("root_out" lifts their ridge) and the fringe drawn over it by its sort (0xC1); the band then shows only
  where the fringe leaves it. The hair round the head full too (volume 1.3 to 1.42 for a puffy head of hair: Max's,
  Odd-Eye's).
- **Every piece grows out of the hair** (the owner's "float", 9 Nov). Locks, curtains and sideburns start inside
  the shell (headmodel TUCK, 0.92 of its distance out), so no gap shows above or beside them from any side. Set on
  the shell's smooth surface, its faceted cells left gaps under them; lifted off it to clear a band, they floated.
  Deeper is not better for everything: a blade's long base trailing back inside the shell showed through the hair
  in the Saturn's sort (Max's back blades), so blades stay just under it (0.97). A piece of another colour than the
  shell (a fringe under a cap, dark sideburns under a bandana) starts right at the shell's edge, or its hidden root
  is drawn over the shell in that colour.
- **Follow the art's fringe, not a pattern** (the owner, 9 Nov: many fringes were the same triangles across the
  forehead; nine heads shared one three-lock set). Read the art's parting, how many locks, their widths, lengths
  and sweep, and whether they end in points or in rounded clumps. **Thick, distinct locks** (Mae's) end blunt and
  rounded ("tip_w" about 0.55, "round" 0.04), folded well out (ridge 0.26 to 0.28): a few big clumps, not a row of
  spikes. **Long strands under a cap** (Hans's): parted in the middle, a narrow blunt end (tip_w 0.25), with a
  longer framing lock outside each. **Messy hair** (Lowe's): five strands of uneven widths and lengths, parted to
  one side.
- **Thicker hair.** Where the art's hair stands off the head, grow the shell further (Max 1.42, Mae and Lowe 1.28
  to 1.3) and fold the fringe's locks further out; flat hair reads as a helmet. (Not yet tried: the hair's lower
  edge standing off the head; it is shared with the face's top edge.)
- **Sideburns lie on the face** (the owner, 9 Nov: hair hung beside the face read as detached chevrons pointing
  down by the ears). Hair down the side of the face in front of the ear (64 to 94 degrees) is a strip from under
  the shell's side edge lying just off the cheek ("sideburns", out 0.03), narrowing a little toward a blunt end
  (tip 0.7 to 0.8), bending once to follow the cheek (rows 2; one flat quad where polygons are short). Long hair
  framing the face is the same strip carried on past the jaw, hanging straight down below it.
- **Combed hair shows its lines** where the art draws them (Hawel's): thin strips in a darker shade lying on the
  shell from the hairline over the crown to the back ("lines"). The one exception to one colour for hair.
- **Bald heads and crests.** A bald scalp is skin (no hairline); a mohawk grows out of it along the middle from the
  brow to the nape, its feet on the scalp, its edge jagged and swept back ("crest"; a tube laid over the scalp
  stood off it in an arch, Sig's first), a headband going round the bare scalp.
- **Buns are the hair's own.** The hair round the head made fuller, a wrap sunk into it, a modest puff out of the
  wrap: one joined shape (Minto's). Tubes stacked on top of the head read as separate shapes, a tower.
- **An updo with loops** (S3's Stella, monster 155, X8PC855): her head is a face with a cage of flat bands over it
  and no scalp, a bun of bands high at the back of the crown. Sylvia wears Stella's own bands (headgear "mesh",
  fitted by the faces' heights and pressed to our head's depth) over a close cap of her hair (volume about 1.08, no
  facets). Built from scratch, loops must close back onto the bun's side (two ribbons, up and out, then down);
  left open or as thin tubes they read as antennae.
- **A flat-top** (Varios's, a short Guile-style cut): the sides short (volume about 1.07, no facets), the crown level
  and its edge stepped in from the side hair (headmodel "flat_top", spread about 0.86), so the walls lean in like
  cropped hair. The edge straight over the side hair, or the top high above the skull, reads as a hat. **A mullet**
  adds long hair behind only: the back hairline at row 7 and a curtain from about 125 to -125 through the back.
- **A tonsure** (Frayja's, Morton's): the crown's first rows bare skin on the skull ("tonsure"), the hair a ring
  round them growing out from the bare edge. Grown at that edge too, the bare crown rose to the ring as a cone.
  Keep the hairline a full head's (front 2) so the face is fitted as usual; the tonsure bares the front rows.
- **Caps and hoods over hair** are the shell in the cap's colour (no facets), the hair below it its own colour:
  fringe locks rooted under the cap's edge, joined by a short sheet ("near" curtain) so they don't read as a tiara
  or a visor, and long hair as a curtain from the ears (Mayfair's, Cynthia's, Khris's, Milo's, as Aaron's pot). A
  tall cylinder cap is a flat-top raised high (Sane's, y -0.42); a mitre the same narrowed (Torasu's). A turban is
  a smooth shell with its edge a shade darker ("rim") and its tail a tube outside the shell (Cray's: inside it the
  tail was buried).
- **The temples stay clear to the eye's outer corner;** side hair covers the ears and the head's sides, not the eye
  band. (headmodel: the temple hairline at row 2 with the front; at row 3 it reached below the eyes' tops.)
- **Spikes are blades:** three-sided pyramids whose base is long and narrow, pointed toward the tip and wide at the
  trailing end, so each sweeps from a broad root to a long point. Even-based cones read as a hedgehog.
- **Back hair** comes down to a point over the nape, angled in toward the neck, hiding it from behind, ending
  about 0.1 to 0.2 U below the chin (Synbios and Medion 1.12 U below the eye line, Julian 1.19, Murasame 1.11).
- Long hair hangs as strips with pointed ends; strands may alternate between two close shades of the hair colour.
  Locks framing the face are sideburns carried on below the jaw (above), in front of the ears (60 to 94 degrees);
  rooted further forward they cut through the cheeks (Dawn's), which the Saturn's sort shows as pieces swapping in
  front and behind as the camera moves.
- **Left and right as the game draws them.** The model's left is +x and the Saturn draws it on the viewer's right
  as the head faces them (Minto's feather in Beetle, 9 Nov). The review renders drew mirror images until then, so
  three heads built to match the art in them were the wrong way round in the game (Minto, Ruburan, Deanna;
  headmodel "mirror": true puts their one-sided parts across). Check a part, a parting or a sweep against the art
  in a render drawn the game's way.
- Silhouette and colour are the character's: follow their art for parting, length, spikes and stray strands.

### Bands and gear

- A headband is painted into the forehead's textures where it crosses the face and built as flat quads only where
  it passes over hair (Julian's); knot tails hang behind. It sits on the forehead above the brows; the fringe may
  fall over it. On a bald head make it quads all round, over the face too ("ring"), the paint under them: with
  no hairline, Medion's temple polygon runs from the crown to the cheek and its texture twists, and the painted
  band broke at the temples (Bill's).
- Rings of gear round the whole head stand off the face; use them for crowns and circlets, not headbands.
- **A jewelled band** (Polnareff's circlet): the band's front painted, its jewels too (a diamond in the middle with
  a lighter facet, smaller round ones either side, scrollwork lines between). Build nothing out of a band the art
  doesn't show standing out: a dark streak beside his circlet was a spike of his hair, and the "feather" built
  there was wrong (the owner, 9 Nov). A band painted across the face shows only below the hairline: for a deep
  one, move the front hairline a row higher (Polnareff's at row 1, the band 0.13 to 0.32), or the shell hides its
  top half.
- **A metal plate on a band** (Max promoted's, the owner, 9 Nov: "a thick white metal section in the front
  middle"): a quad standing off the forehead over the band's middle, taller than the band (1.9 of its height,
  about 20 degrees each side), and a lighter top edge back to the head so it shows thick ("headband" "plate").
  Built, not painted: painted, it has no thickness from the side.
- **Glasses** on a young face are painted: round dark rims a texel or two thick about each eye where it sits, a
  bridge across the nose, arms out to the sides, a small white glint high on each lens (Hawel's). The disc's one
  pair (Unoma's, an old man's) is built frames standing off the face; study it before building a pair.
- **Ornaments in the hair** (a pin through a bun, a feather, a wing on a circlet) are flat two-sided pieces, set
  upright to the camera's usual view: lying level they are edge-on from every side (Minto's pin, Dawn's wing).
  Both sides take the light from the normals stored on one side: face that side toward the front, or the piece
  shows nearly black; a mirrored copy needs its corners reversed (Dawn's second wing faced back). Keep their
  corners convex. Give them drawn detail as the art does (a fin's "paint": a feather's shaft and barbs, a wing's
  feathers with light leading edges), and set them as the art sets them: a wing on a circlet points out and
  back as the ears do (Dawn's), a feather through a bun out to the side (Minto's).
- **A feather is a kite:** root A, tip C, its sides B and D a third of the way up from the root and close to the
  shaft. With B and D halfway it read as a sheet of paper (Hans's, Diane's, 9 Nov). A cap's feather rises from
  the band's side, up, out and back, broad to the front and three-quarter views; barbs a mid grey ("dark").

### Beards, moustaches and big noses

- **A beard is built, one flat colour, over a whole face texture** (Obright's, Donhort's, Unoma's, Campbell's: their
  hair and beard 50 to 70 polygons together). A mass over the lower face from just under the nose in the middle,
  rising to the sideburns by the ears; standing off the face, most at its lower edge; hanging below the chin
  (Obright's 0.47 of the face's height, Donhort's 0.31), widest at the jaw; its lower edge in points (Donhort's
  three, Obright's one) and closed underneath in a darker shade (headmodel "beard"). End it in front of the ears
  where the art shows them. Paint the face's texture under it in its colour: where the Saturn's sort puts a face
  polygon over it, beard shows, not skin.
- **A heavy moustache is built** (Donhort's, Unoma's: blocks off the lip), a fine one painted (Edmund's): a strip
  under the nose, thickest in the middle, its ends pointed, drooping or level ("moustache"); it hides the mouth.
- **A big nose stands off the face** (Donhort's): a dwarf's ball nose a ring of six points on the face, a smaller
  ring out and a tip, in a darker skin or red ("nose_ball"), painted under as a beard.

### Helmets and hoods

- **The disc's closed headgear is a flat-coloured shell over the skull** in place of the hair (Hagane's hood,
  Rogan's beret, Campbell's hat), its detail in textured bands (Hagane's brow plate) and plates beside the face
  (Hagane's cheek guards). Build a helmet as the hair shell in its colour, smooth ("facet" 0), its rim the shell's
  own lowest row of cells ("rim") and painted on across the forehead from above the face's top edge (0.18 of the
  height: from lower, the face's top texel row showed skin between rim and helm). Not a band of flat quads over
  the shell: a quad's straight edge between two heights sinks into the shell where it bulges, and the rim showed
  broken, the helm between its pieces (Gort's, the owner, 5 Nov). Keep the shell's edge at row 2 at the front and
  temples, so the face polygons over the eyes stay whole (at row 3 their edges crossed the eyes: teeth on the
  lids); a helm worn low over the brow is its rim painted lower (Gort's, Gates's, Aaron's: to 0.36).
- Horns, spikes and knobs are cones of five sides; curved horns and a horse-tail plume tubes (gear); a feather
  plume a crest on the helm (Gort's); cheek guards flat two-sided plates beside the face (Gates's, Lloyd's); a
  kettle helm's brim a flat ring (Aaron's).
- **A coif or hood** is the shell down to the jaw at the sides (hairline "side" 7), framing the face within 60
  degrees, the neck stub in its colour ("neck_colour"), and below it the mail falls from the ears to the shoulders:
  a curtain from the shell at ear height round the sides and back, flaring out, and a second under the chin across
  the front (Lemon's). Not in at the neck: following the jaw in and then out in a flared band it read as a
  bonnet (the owner, 8 Nov). No ears.
- **Other things worn as helmets** are built the same way: Aaron's cooking pot upside down is the shell smooth with
  a lighter rim and its three feet standing up on top (cones a third of the way round each), no brim.
- **A kabuto** (Musashi's): the shell in steel with a darker rim and the forehead painted to match. The neck guard
  is a curtain from ear height flaring wide (1.5), in the steel striped with the lacing's colour. The crescent horns
  are tubes from the crest out mostly sideways, a little up and back, tapering. The crest is a short gold cone
  forward, the knob on top a flat red cone sunk into the crown. Painted red across the forehead, it read as a cap.
- **Gear heights are fractions of the head part's box, which runs down the neck:** half a box up is a head's
  height above the crown. Musashi's first horns, given 0.75 upward, stood far above his helmet; out sideways,
  0.15 up at the tips, they sit as the art's do.
- **A pointed soft cap** (Hans's, Diane's archer caps): the cap's band level all round the head (the owner on
  Hans, 9 Nov): as the shell's rim it followed the hairline's rows, high at the front and low behind, and the cap's
  side looked odd. Hans's now: the shell is his hair (pale), the cap a cone over the crown (eight sides, radius
  0.86 of the head's half-width, its tip leaning back) and its band a ring at one height ("band", 0.12 of the box
  high, grown 1.12, wider than the cone's foot), the fringe from under the band. Diane's is still the shell-and-rim
  cap. A cone wider than the head reads as a witch's hat.
- **A mask over the lower face is painted** (Hanzou's cloth mask, Musashi's face guard). Paint goes on after the
  mouth, so a polygon from below the eyes (0.62 of the height) to under the chin hides the mouth. The neck stub
  goes in the mask's colour. A ninja's hood is a coif (hairline side 7, no ears) with a band low over the brow:
  painted at 0.3, below the hood's edge; at 0.22 the hood hid it.
- **A cloth wrap or bandana** is the shell in its colour too, but smooth and close ("facet" 0, volume 1.12),
  a darker hem across the forehead and knot tails behind (a "headband"), and the hair showing below it at the
  sides and back (a curtain hung from its edge, tufts over the ears). Faceted and puffed out like hair it read as
  hair (Randolf's red bandana as red hair, the owner, 5 Nov). Keep a character's wrap when promoted where the art
  has no helm (Jaha's, Randolf's).

### Dwarves

- Head 3.9 x 4.3 x 3.9, scaled 1.12 on the Dwarf body (the modeller's packs: big heads, as their art); a full face
  (Julian's weighted with Medion's, on Medion's layout); small eyes, 0.36 to 0.44 of the half-width across and
  0.09 to 0.12 high (the default 0.54 read as a young human's beside their art; Lloyd's bulging and Paige's
  chibi eyes larger). Ears large and round (Jaha's, Randolf's), pointed where the art has them (Paige's).
- On the Dwarf body the chin goes at y -15.55 for a bare chin, -16.15 for a beard (it falls over the chest): the
  body's collar tops out at -15.64, and the modeller's own heads sat anywhere from -14.2 to -16.3 (makepack
  "chin": Gort's and Gyan's head parts hang a beard below the chin, which chin_anchor takes for it).
- The body leaves 169 polygons for the head (314 of 483): a beard about 24, a moustache 8, a ball nose 12, a horn
  cone 6, a curved horn or plume 12 to 25.

## 4. Face painting

- **Draw on the texel grid.** The disc's faces are pixel art: features built of horizontal and vertical strokes
  and blocks with hard steps between a few colours (black, white, the iris's two or three, the skin's shadow).
  Do not draw smooth shapes and average them down: every edge gets a fringe of blended texels and the face looks
  airbrushed. Gradients only in the skin's faint shading. (headmodel: each feature texel is the colour drawn at
  its middle; a face of flat skin holds about 15 colours.)
- **Features at least a texel or two.** Face textures are 16 texels a unit (26 across and 12 down on the eyes'
  polygons): a brow 0.03 of the head's height or more, a mouth stroke 0.02, a lid bar a third of the eye. Thinner
  marks come and go between texels. (Against the face, the disc's eye polygons carry 25 to 72 texels across a U,
  most 40 to 55: Synbios 25, Murasame 40, Medion 50, Marky 51, Jade 55, Pappets 68; ours 48 to 56.)
- **Edges in level runs.** The disc draws a lid, an eye's outline and a brow as flat runs with upright steps
  between, the longest over the middle (Medion's lid a flat bar stepping down at the ends). A smooth curve on
  the texel grid breaks into teeth a texel high, which read as lashes. Keep the eye's top flat over most of its
  width, stepping down to the corners.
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
   nearest corner; sorted by their middles a face polygon hid Max's fringe), and draw left and right as it does
   (+x on the viewer's right; until 9 Nov they were mirror images). Look from below too (under.py): skin under the
   jaw, nothing hanging in front of the neck. Look from both sides and behind (look.py): no gap under a piece of
   hair, nothing hidden inside the shell showing through it.
0. No face polygon's edge across an eye (scratch eyecross.py); where the art's fringe stops above the brows, its
   tips above them (fringecheck.py); a fringe over an eye seen from both sides (under.py), the eye clear of it;
   the eyes against the disc's on a 0.05 U grid (eyegrid.py; WIRE=tex draws each polygon's texels).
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
- Long hair and hoods against a disc reference (Masqurin's ponytail part, Grace's hood); seen only from below so
  far (it hangs behind the neck).
- Older faces (Edmund, Arthur) and non-human heads: the rules above are for young humans, elves and dwarves;
  beards studied on Obright, Donhort, Unoma and Campbell, helmets on Hagane, Rogan and Campbell (5 Nov). Horns:
  no playable disc head has them; the Dwarf monster's horned helm (its part 19) is not yet studied.
- The heads still to model, surveyed from the art (Work/roster/head_survey.md, 4 Nov): of 155 characters from
  outside SF3, 63 young faces with headwear (headbands, hoods, open and closed helms, hats, circlets, mitres,
  turbans), 24 old faces or facial hair (moustaches to waist-long beards), 34 non-human heads (birds, beasts,
  dragons, robots, kyantol muzzles), 14 with the face hidden, 15 young faces with hair only, 5 on the base's own
  head. Each new kind needs its rules studied on the disc's own examples first (Edmund, Arthur, Hagane, the
  birdmen, Frank) before it is made.
