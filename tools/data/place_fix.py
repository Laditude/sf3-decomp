"""Place names the scene table's text gets wrong (no imports: tools/data/scenefiles.py and tools/text/screenplay_sheet.py
both read it).

20 Nov 2026 (the user, with the maps): S2's scene table names three Anafect-chapter battles after places of other
chapters (location 34-36: the text says Storich Underground Ruins, Aspia Castle Wall and Aspia Castle Gate). By their
maps they are the ruins outside Anafect (CHIKA), Anafect West Plains (AT_BTL) and Edmund's camp (ATBTL2). The disc's
text stays as it is (the save files and the guide show it); the table's place column and the screenplay name the
scenes by their maps. Key: (disc tag, scene file)."""
PLACE_FIX = {('S2', 'X1BTL227.BIN'): 'Ruins outside Anafect', ('S2', 'X1BTL228.BIN'): 'Anafect West Plains',
             ('S2', 'X1BTL229.BIN'): "Edmund's Camp"}
