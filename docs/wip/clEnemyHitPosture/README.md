# clEnemyHitPosture: generating the rename / order tables

Kept for the next merge of a template-heavy TU (docs/notes/msl_cpp.md).

1. Compile the unit by hand (the ninja command line with the postprocess
   removed) to get the raw object.
2. Write the target order of the object's mangled function names (normal
   functions in address order, then the weak ones in target order, then
   `__sinit`) to a JSON `{src: [names]}`.
3. `python3 -I genmap.py raw.o renames.json orders.json mangled_order.json`
   pairs functions with the target names by that order, data objects with
   symbols.txt by position per section, sdata2 literals with the pool by
   value, and extab/extabindex entries with `@etb_/@eti_` through the DOL's
   extabindex. The std RTTI / string externs and the dropped weak copies are
   specific to this unit; edit them for another one.
4. `install.py` replaces the old units' keys in tools/extab_user_renames.json
   and tools/extab_order.json by text surgery (never json.dump the whole
   file) and writes tools/text_order.json.
