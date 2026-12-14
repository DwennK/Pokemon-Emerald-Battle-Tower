"""Repeatable walks in real keypad frames on the two coastal maps."""

WEST = 'u45 18 l77 18 u101 18'
EAST = 'u45 18 r77 18 u101 18'
RECEPTION = WEST + ' l157 18 u42 145'
SELECTION = WEST + ' r61 18 u41 145'
STADIUM_DOOR = WEST + ' l69 18 u41 145'
STADIUM = STADIUM_DOOR + ' l53 18 u47 20 a 90'
BRIDGE = 'l245 18'
STAIRS = 'u21 16'
GARDEN = WEST + ' ' + BRIDGE + ' ' + STAIRS
FANG = GARDEN + ' u38 145 u44 21 a 120'
GALLERY = EAST + ' r85 18 d85 18 r37 18 u31 145 u6 18 l14 16 a 80'
ARENA = EAST + ' r165 18 d85 18 r101 18 u48 150 u34 17 a 90'
TOWER_DOOR = 'u58 150 u22 14 l19 17 u17 19 a 90'
TOWER = EAST + ' r165 25 ' + TOWER_DOOR

# Departures from indoor checkpoints, with a cold boot between awards.
TO_TOWER = 'r52 18 d55 145 d8 16 r373 18 ' + TOWER_DOOR
TO_GARDEN = 'r23 16 d47 155 d32 16 l549 20 u43 145 u44 21 a 120'
TO_MOON = 's 24 d d d d d a 85 r a 185 d64 138 d16 18 r181 18 u41 145 l53 18 u47 20 a 90'
