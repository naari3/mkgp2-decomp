# docs/sweeps: automated sweep logs

The logs of the unattended matching tools (autopipe, shapesweep, regfix,
leversweep, the grind queue snapshot, one-off detector reports) were removed
on 2027-01-01: every function matches, so they only recorded what had been
tried on functions that have matched since. Git has them:
`git show b221139036:docs/sweeps/<path>`.

`leversweep/anchor_detect.md` stays because docs/matching_rules.md cites it.

The tools still write here by default (`tools/autopipe.py`, `shapesweep.py`,
`leversweep.py`, `regfix.py`, `shapediag_replay.py`, the `*_detect.py`
reports). Commit a result only when a page cites it.
