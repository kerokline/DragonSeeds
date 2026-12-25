/*
 * The purpose tags of the disc-data objects (docs/native-data.md, "Tags").
 *
 * Each DISC_INIT(name, TAG) has one tag from this list. A tag is the assumed
 * purpose of the object. It is not a proof, and a later pass can change it
 * without a change to the bytes. The native build has one
 * JSON file for each tag, with the objects of all images.
 *
 * tools/native/gendata.py reads this list. A tag that is not here is an error.
 * To add a tag, add one line: capital letters, digits and `_`, then what it is
 * for. Use UNKNOWN when the purpose is not known. Do not guess.
 *
 * No C file includes this file.
 */
DISC_TAG(UNKNOWN,   "The purpose is not known.")
DISC_TAG(TEXT,      "Glyph text that the player reads, and the tables of its lines.")
DISC_TAG(NAMES,     "Glyph text that is a list of names or words: dragons, gear, months.")
DISC_TAG(STRING,    "ASCII or Shift-JIS strings of the program: messages, save titles.")
DISC_TAG(FILES,     "File names on the disc, and the tables that select a file.")
DISC_TAG(SPRITE,    "Sprite and picture rectangles, and texture places.")
DISC_TAG(LAYOUT,    "Places on the screen: menus, windows, panels, cursors.")
DISC_TAG(ANIMATION, "Frame lists and movement steps.")
DISC_TAG(COLOR,     "Colors and color tables.")
DISC_TAG(MODEL,     "3D data: points, faces, cameras, lights, effects.")
DISC_TAG(STATS,     "Game rules in numbers: dragons, gear, prices, chances, growth.")
DISC_TAG(AI,        "The choices of an opponent.")
DISC_TAG(SOUND,     "Tables that select or set sound and music.")
DISC_TAG(INPUT,     "Button and pad tables.")
DISC_TAG(FUNCTIONS, "Tables of functions, for example the steps of a mode.")
DISC_TAG(MODE,      "Words that select a mode of the game or its first step.")
DISC_TAG(FLAGS,     "Masks that select bits of a word of flags.")
DISC_TAG(MEMORY,    "Buffers and fixed addresses in PS1 memory.")
DISC_TAG(STATE,     "Work variables: the game changes them.")
DISC_TAG(LIBRARY,   "Tables of the PsyQ library that the game C reads.")
