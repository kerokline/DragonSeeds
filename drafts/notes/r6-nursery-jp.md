# JP port of Nursery_MakeDragon (round 6)
US 0x800D1F18 -> JP 0x800CF88C (0x1444 bytes). PORTED, commit e62bbbc on match/r6-nursery.
Whole JP body under VERSION_JP. 12 diffs at first compile -> 6 (BACK-cancel store order) -> 0 (volatile read in name-category loop 1).
Scripts: t.sh/t2.sh (compile+compare), var.sh NAME OLD NEW (variant test), chk.py (map check).
