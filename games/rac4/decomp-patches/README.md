# rac4-decomp patches (INTEGRATION TEST ONLY - branch og-decomp-integration, not for main)

`files/` holds matched functions from the public decomp repo (hdglifezach/openrac-deadlocked, `matched/*.c`, top level
only) placed where rac4-decomp lays them out (docs/WORKFLOW.md: `src/core/<ADDR>.c` below 0x163B80, `src/game/<ADDR>.c`,
`src/overlays/shared/LNN_<ADDR>.c` for `common` overlay functions, `src/overlays/lNN_<level>/LNN_<ADDR>.c` for one-level
ones), each with `#include "common.h"` added where it had none (as rac4-decomp's tools/try_func.py does).

`files/include/vu0.h` is rac4-decomp's newer header (97e47a65), which 27 of the matched files include; the pinned
decomp (4a7372f) does not have it.

The test copies these into games/rac4/decomp by hand (the decomp copy there is not a git checkout, so
tools/sources.py apply does not run). The full list with status is in work/testteam/DECOMP_INTEGRATION_TEST.md.
