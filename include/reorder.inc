# The Makefile gives this file to the assembler before each file of
# REORDER_FILES. Those files skip maspsx, so this file does one of its jobs:
# ASPSX writes `move` as `addu d, s, $zero`, and GNU as writes it as `or`.
.macro move d, s
    addu \d, \s, $zero
.endm
