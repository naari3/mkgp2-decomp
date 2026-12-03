#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import os
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "GNLJ82",  # 0 — Mario Kart Arcade GP2 (Triforce, JP)
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.3"
config.objdiff_tag = "v3.6.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
# Genuine Metrowerks MSL C++ headers (CodeWarrior for GameCube 2.5), fetched
# by tools/fetch_msl.py into build/msl_cw25 (not committed).  Units that use
# real std::deque / Metrowerks::cdeque etc. append these to extra_cflags.
cflags_msl_cpp = [
    "-i build/msl_cw25/MSL_C++/MSL_Common/Include",
    "-i build/msl_cw25/MSL_C/MSL_Common/Include",
    "-i build/msl_cw25/MSL_C/PPC_EABI/Include",
    "-i build/msl_cw25/MSL_C/MSL_Common_Embedded/Include",
    "-i build/msl_cw25/MSL_C/MSL_Common_Embedded/Math/Include",
]

cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# MetroTRK flags (pikmin2's TRK build; self-contained headers)
cflags_trk = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",
    "-i src/TRK_MINNOW_DOLPHIN/include",
    "-i src/TRK_MINNOW_DOLPHIN/include/stl",
    "-use_lmw_stmw on",
    "-str reuse,readonly",
    "-common off",
    "-inline deferred",
    "-sdata 0",
    "-sdata2 0",
]

# MSL_C flags (match zeldaret/tp's MSL build)
cflags_msl = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-common off",
    "-char signed",
    "-func_align 4",
    "-inline deferred,auto",
    "-DMSL_USE_INLINES=1",
    "-i include/MSL_C",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

config.linker_version = "GC/1.3.2"

# Per-lib compiler (mwcceppc) versions. `config.linker_version` above is only
# the final linker (mwldeppc); each lib picks its own compiler below.
mw_version_init = "GC/1.0"      # confirmed against __check_pad3 prologue
mw_version_init_sdk = "GC/2.7"  # tentative: memset/__fill_mem/memcpy in .init use stwu-first prologue (newer CW)
mw_version_hsd  = "GC/1.3.2"    # SSBM uses GC/1.2.5n but mkgp2 prologue is stwu-first / lr@0x24 = newer CW


# HSD sysdolphin objects compiled verbatim from doldecomp/melee sources.
# Headers are vendored read-only under libs/melee (melee commit 24e685d5),
# mirroring melee's own include layout; do not edit them, keep per-TU deltas
# in the .c files instead.
cflags_hsd_melee = [
    "-nowraplines",
    "-cwd source",
    "-Cpp_exceptions off",
    "-proc gekko",
    "-fp hardware",
    "-align powerpc",
    "-nosyspath",
    "-fp_contract on",
    "-multibyte",
    "-enum int",
    "-nodefaults",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-RTTI off",
    "-str reuse",
    "-maxerrors 1",
    "-O4,p",
    "-inline auto",
    "-DNDEBUG=1",
    "-DMUST_MATCH",
    "-i libs/melee/src",
    "-i libs/melee/libs/doldecomp_include",
    "-i libs/melee/src/MSL",
    "-i libs/melee/libs/dolphin_include",
    "-i libs/melee/src/sysdolphin/baselib",
    f"-i build/{config.version}/include",
]


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": objects,
    }


# Dolphin SDK flags (mirrors doldecomp/dolsdk2004 release build flags)
cflags_dolphin = [
    "-nodefaults",
    "-proc gekko",
    "-fp hard",
    "-Cpp_exceptions off",
    "-enum int",
    '-pragma "cats off"',
    "-O4,p",
    "-inline auto",
    "-char unsigned",
    "-I-",
    "-i include",
    "-i include/libc",
    "-ir src/dolphin",
    f"-i build/{config.version}/include",
    "-D__GEKKO__",
    "-DRELEASE",
]


def SdkLib(
    lib_name: str,
    objects: List[Object],
    revision: int = 2,
    extra_cflags: List[str] = [],
) -> Dict[str, Any]:
    # SDK_REVISION selects the dolsdk2004 variant: 1 = May 21 2004 build (OS in this game)
    return {
        "lib": lib_name,
        "src_dir": "src",
        "mw_version": "GC/1.2.5n",
        "cflags": [*cflags_dolphin, f"-DSDK_REVISION={revision}", *extra_cflags],
        "progress_category": "sdk",
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# TUs that include the genuine Metrowerks MSL C++ headers (std::deque, list,
# vector; docs/notes/msl_cpp.md). The headers are not in the repo: without
# build/msl_cw25 (python3 tools/fetch_msl.py, then rerun configure) these TUs
# are left out of the build and the target objects are linked instead, so
# main.dol stays OK and only their functions are missing from the report.
HAVE_MSL_CPP = os.path.isfile("build/msl_cw25/MSL_C++/MSL_Common/Include/deque")
_msl_skipped = []


def MslObject(status, name, **options):
    if HAVE_MSL_CPP:
        return Object(status, name, **options)
    _msl_skipped.append(name)
    return Object(NonMatching, name, source="_no_msl_headers/" + name, **options)


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    {
        "lib": "init",
        "mw_version": mw_version_init,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "init/__check_pad3.c"),
            Object(Matching, "init/__start.c"),
            Object(Matching, "init/debug_bba.c"),
            Object(Matching, "init/__ppc_eabi_init.c"),
        ],
    },
    {
        "lib": "init_sdk",
        "mw_version": mw_version_init_sdk,
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "init/__init_hardware.c"),
            Object(Matching, "init/__flush_cache.c"),
            Object(Matching, "init/memset_returning_dst.c"),
            Object(Matching, "init/memcpy_bytewise.c"),
            Object(Matching, "init/__exception.s"),
            Object(Matching, "init/OSResetSystem_NoArgs.c"),
            Object(Matching, "init/memset.c"),
            Object(Matching, "init/__fill_mem.c"),
            Object(Matching, "init/memcpy.c"),
        ],
    },
    {
        "lib": "sysdolphin",
        "mw_version": mw_version_hsd,
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "sysdolphin/baselib/util.c"),
            Object(Matching, "sysdolphin/baselib/id.c"),
        ],
    },
    {
        "lib": "sysdolphin_melee",
        "mw_version": mw_version_hsd,
        "cflags": cflags_hsd_melee,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "sysdolphin/baselib/pobj.c"),
            Object(Matching, "sysdolphin/baselib/jobj.c"),
            Object(Matching, "sysdolphin/baselib/displayfunc.c"),
            Object(Matching, "sysdolphin/baselib/initialize.c"),
            Object(Matching, "sysdolphin/baselib/video.c"),
            Object(Matching, "sysdolphin/baselib/dobj.c"),
            Object(Matching, "sysdolphin/baselib/tobj.c"),
            Object(Matching, "sysdolphin/baselib/tobj_reset_nm.c"),
            Object(Matching, "sysdolphin/baselib/tobj_reset_consts.c"),
            Object(Matching, "sysdolphin/baselib/tobj_anim.c"),
            Object(Matching, "sysdolphin/baselib/tobj_nm.c"),
            Object(Matching, "sysdolphin/baselib/tobj_mtx_pool_nm.c"),
            Object(Matching, "sysdolphin/baselib/state.c"),
            Object(Matching, "sysdolphin/baselib/state_render.c"),
            Object(Matching, "sysdolphin/baselib/state_color.c", mw_version="GC/2.7"),
            Object(Matching, "sysdolphin/baselib/state_cache.c"),
            Object(Matching, "sysdolphin/baselib/tev.c"),
            Object(Matching, "sysdolphin/baselib/mobj.c"),
            Object(Matching, "sysdolphin/baselib/lobj.c"),
            Object(Matching, "sysdolphin/baselib/lobj_nm1.c"),
            Object(Matching, "sysdolphin/baselib/lobj_constants.c"),
            Object(Matching, "sysdolphin/baselib/cobj.c"),
            Object(Matching, "sysdolphin/baselib/cobj_constants.c"),
            Object(Matching, "sysdolphin/baselib/aobj.c"),
            Object(Matching, "sysdolphin/baselib/fobj.c"),
            Object(Matching, "sysdolphin/baselib/spline.c"),
            Object(Matching, "sysdolphin/baselib/mtx.c"),
            Object(Matching, "sysdolphin/baselib/objalloc.c"),
            Object(Matching, "sysdolphin/baselib/robj.c"),
            Object(Matching, "sysdolphin/baselib/list.c"),
            Object(Matching, "sysdolphin/baselib/random.c"),
            Object(Matching, "sysdolphin/baselib/bytecode.c"),
            Object(Matching, "sysdolphin/baselib/shadow.c"),
            Object(Matching, "sysdolphin/baselib/wobj.c"),
            Object(Matching, "sysdolphin/baselib/fog.c"),
            Object(Matching, "sysdolphin/baselib/archive.c"),
            Object(Matching, "sysdolphin/baselib/hash.c"),
            Object(Matching, "sysdolphin/baselib/texp.c"),
            Object(Matching, "sysdolphin/baselib/texp_compile.c"),
            Object(Matching, "sysdolphin/baselib/texpdag.c"),
            Object(Matching, "sysdolphin/baselib/texpdag_nm1.c"),
            Object(Matching, "sysdolphin/baselib/texpdag_merge_nm.c"),
            Object(Matching, "sysdolphin/baselib/texpdag_range.c"),
            Object(Matching, "sysdolphin/baselib/texpdag_nm2.c"),
            Object(Matching, "sysdolphin/baselib/texpdag_tail.c"),
            Object(Matching, "sysdolphin/baselib/debug.c"),
            Object(Matching, "sysdolphin/baselib/class.c"),
            Object(Matching, "sysdolphin/baselib/quatlib.c"),
            Object(Matching, "sysdolphin/baselib/memory.c"),
            Object(Matching, "sysdolphin/baselib/perf.c"),
            Object(Matching, "sysdolphin/baselib/object.c"),
        ],
    },
    {
        # zlib 1.2.1 (inflate only), linked after HSD
        "lib": "zlib",
        "mw_version": mw_version_hsd,
        "cflags": [*cflags_hsd_melee, "-i src/zlib", "-O0,s", "-inline off", "-Cpp_exceptions on"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "zlib/adler32.c"),
            Object(Matching, "zlib/crc32.c"),
            Object(Matching, "zlib/zutil.c"),
            Object(Matching, "zlib/inflate.c"),
            Object(Matching, "zlib/inftrees.c"),
            Object(Matching, "zlib/inffast.c"),
        ],
    },
    {
        "lib": "game_extab",
        "mw_version": "GC/1.3.2",
        "cflags": [*cflags_base, "-Cpp_exceptions on"],
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/KartItem_FindRearTarget_v1.cpp"),
            Object(Matching, "game/KartItem_FindRearTarget_v2.cpp"),
            Object(Matching, "game/KartItem_FindRearTarget_v3.cpp"),
            Object(Matching, "game/DrawNamCamImage.c", extra_cflags=["-use_lmw_stmw on", "-i include/libc"]),
            Object(Matching, "game/GameBoot_Init.cpp", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/ItemSelectChoiceInit.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/KartChoiceSelect.cpp", extab_padding=b""),
            Object(Matching, "game/KartChoiceRequest.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,noauto", "-rostr"]),
            Object(Matching, "game/KartChoiceChildDraw.cpp", extab_padding=b""),
            Object(Matching, "game/KartChoiceChildDtor.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/KartChoiceFinish.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr", "-sym on"]),
            Object(Matching, "game/TripletFaderOwner.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/CountdownOwner.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/TaskBucketsCast.cpp", extab_padding=b""),
            Object(Matching, "game/TaskBuckets.cpp", extab_padding=b""),
            Object(Matching, "game/JointTracks.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-rostr", "-inline deferred", "-RTTI on"]),
            Object(Matching, "game/fn_8023F5B4.cpp", extab_padding=b""),
            # 1 TU = 1 dtk reversed-extab group bundle (6 functions).
            # Phase 1b: held as Matching with all 6 fns as asm_fn + manually
            # emitted extab/extabindex (via __declspec(section ".extab_user")
            # + tools/postprocess_extab_user.py rename). The extab_padding
            # kwarg routes this TU through the mwcc_sjis_extab build rule so
            # the postprocess hook runs.
            Object(Matching, "game/Flow_TransitionTo.cpp"),
            Object(Matching, "game/DebugOverlay_Dispatch.cpp", extab_padding=b""),
            Object(Matching, "game/MainGameLoop.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/FlowDispatcher_Dtor.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/FlowDispatcher_ScopedTimer.c", extab_padding=b"\x00\x00", extra_cflags=["-lang=c++", "-sym on"]),
            Object(Matching, "game/HeapStats.c", extra_cflags=["-Cpp_exceptions on", "-sym on"], extab_padding=b""),
            Object(Matching, "game/AnimStatePool.c", extab_padding=b""),
            Object(Matching, "game/CoinSystem_UpdateAll.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/CoinSystem_Init.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CardTaskManager_RenderOverlay.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on"]),
            Object(Matching, "game/Rand_RangeFloat.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/Rand_RangeFloatMax.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/ItemObjectManager_RenderImpl.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/ItemObjectManager_PerFrameUpdate.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/RaceContextSlotGet.c"),
            Object(Matching, "game/Items.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CardData_InitDefaults.c"),
            Object(Matching, "game/STLContainer.cpp", extab_padding=b"\x02\x55", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.0"),
            Object(Matching, "game/OperationClock.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFootEffect_Tick.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFootEffect_Spawn.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/SceneDrawList.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/RaceContextSlot.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/RaceContextSlotDriver.c"),
            Object(Matching, "game/ItemObjectManager_TickActiveItems.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/JumpDistanceMode_InitTimerDisplay.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/JumpDistanceMode_HandlePhysics.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-lang=c++"]),
            Object(Matching, "game/JumpDistanceMode_UpdateGameplay.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-lang=c++"]),
            Object(Matching, "game/BombItem_Tick.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/BombItem_Update.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/BombItem_TickActive.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/SpriteSlot_SetJointScaleByName.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/SpriteSlot_SetJointVisibilityByName.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/SpriteSlot_SetTransform.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/SpriteSlot_SetAnimFrameAndApplyScale.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/SpriteSlot_RegisterDraw.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/SpriteSlot_SetMatrixSourceEnabled_WithReseed.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/SpriteSlot_InitLoop.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/SpriteSlot_TickAnim.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/BtMode_RenderFrame.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/clItemBoxResponder_DebrisArray_Dtor.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/clItemBoxResponder_DebrisParticle_Dtor.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/clItemBoxResponder_Rebind.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/clItemBoxResponder_DrawDebris.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/clItemBoxResponder_DrawDebrisParticle.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/clItemBoxResponder_TickDebris.c"),
            Object(Matching, "game/clItemBoxResponder_SpawnDebris.c", mw_version="GC/2.6", extab_padding=b"\x00\x00"),
            Object(Matching, "game/clItemBoxResponder.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/KartAudioChannel.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SoundVolumePan_Update.c"),
            Object(Matching, "game/KartAudioChannel_Set24WithSeStop.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/KartAudioChannel_PlayColorMatchSE.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/KartAudioChannel_StopSE8a.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/KartAudioChannel_PlayJumpSE.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/VfxEffect_InitVariantAndResetPos.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/VfxEffect_UpdateTwoChildSpinAndSound_Helper.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/VfxEffect_UpdateChildPosScaleAlpha_Helper.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/VfxEffect_UpdateChildVisScale_Helper.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/VfxEffect_UpdateChildSpinMatrix_Helper.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Backup_Shutdown.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/Backup_ClearAll.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/Backup_ClearBookkeeping.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/Backup_GetMinutesSinceBoot.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/card.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Backup_ClearHiScores.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Backup_LoadFromMemoryOrInit.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Backup_PublishShadowCopy.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Backup_PublishShadowCopy_Inline.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/SoundMgr_PlaySE_WithChannel.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/SoundMgr_StopSE_OrSpecial.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/SoundMgr_CountActiveSEInstances.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/SoundMgr_PlaySE_Positional.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/clGameBattle.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/clFlowKart_SetupTextLayout.cpp", extab_padding=b""),
            Object(Matching, "game/clFlowKart_Init.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-lang=c++", "-RTTI on", "-inline deferred,noauto"]),
            Object(Matching, "game/CardRW_ErrorDisplay.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/HUD_RegisterOverlay.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/HUD_Init.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/HUD_FrameUpdate.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/DisplayStruct_Init.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartDriver_New_Full.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/VfxSlotMgrShutdown.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/VfxSlotMgr.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
                    Object(Matching, "game/auto_800A8F4C_block.c", extab_padding=b"\x00\x00", extra_cflags=["-sym on"]),
            Object(Matching, "game/auto_ONKARTHIT_block.c", mw_version="GC/2.6", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/InputCmdDetect.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/InputCmdLeaf.c"),
            Object(Matching, "game/CObjLineBuffer.c"),
            Object(Matching, "game/CObjProject.c", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on"]),
            Object(Matching, "game/CObjProjectPoint.c", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on"]),
            Object(Matching, "game/CObj_GlobalProjPushFrame.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/CObjViewport.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CObjLinePath.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CObjCached.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CObjUnproject.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartDriver_BuildJoint12EulerTransform.c", extab_padding=b"\x00\x00"),
        ],
    },
    {
        "lib": "game",
        "mw_version": "GC/1.3.2",
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/TEXLoadPalette.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/OSAlloc_Game.c"),
            Object(Matching, "game/CardPrinterChecker_States.c", extra_cflags=["-str reuse,readonly"]),
            Object(Matching, "game/ReplayRandCursor.c"),
            Object(Matching, "game/RaceContextArray.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/RaceContextArrayInit.cpp", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/1.3.2"),
            Object(Matching, "game/EffectSmokeRing3.cpp", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on"]),
            Object(Matching, "game/EffectCompoundRing.cpp", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on"]),
            Object(Matching, "game/EffectKartAura.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EffectKartAuraCompound.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-i src/game"]),
            Object(Matching, "game/KartItemAudio.c"),
            Object(Matching, "game/KartItemAudio_PlaySEByItemId.c"),
            Object(Matching, "game/SoundObj_PlaySE.c"),
            Object(Matching, "game/WrapInRange.c"),
            Object(Matching, "game/InputCmdSamples.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Vtable_CallSlot2.cpp"),
            Object(Matching, "game/ObjectBase.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/LinkedNode_GetField10_OrFallback.c"),
            Object(Matching, "game/clNormal3D_Tree.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/NoopRenderHook_Pending_80064d28.c"),
            Object(Matching, "game/Allocator_DestroyEntry_Noop.c"),
            Object(Matching, "game/PlayStats_ShutdownStub.c"),
            Object(Matching, "game/PlayStats_Clear.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TEXBindPaletteEntry.c", extab_padding=b"", extra_cflags=["-i src"]),
            Object(Matching, "game/Object_JObjUpdate.c"),
            Object(Matching, "game/Object_SetJObjRotation.c"),
            Object(Matching, "game/Object_GetJObjRotation.c"),
            Object(Matching, "game/Object_ReleaseAnimResource.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Scene_Draw.cpp"),
            Object(Matching, "game/SceneRoleRender.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,noauto", "-rostr"]),
            Object(Matching, "game/MObj1.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/MObj.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Object_Color.c", extab_padding=b""),
            Object(Matching, "game/Object_SetByte48.c"),
            Object(Matching, "game/Object_GetJObjPositionVec.c"),
            Object(Matching, "game/fn_80253DF0.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PathFollower_FindNearestWaypoint.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CSParts_PlayTrack0.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CSParts_PlayTrack1.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CardSetupFlowDraw.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-use_lmw_stmw on", "-i src/game"]),
            Object(Matching, "game/CardPrintFlowRender.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-i src/game"]),
            Object(Matching, "game/CardPrintFlowErrors.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-i src/game"]),
            Object(Matching, "game/CardPrintFlowLifetime.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-i src/game"]),
            Object(Matching, "game/CardPrintConfig.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SceneRoleTransitions.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,auto", "-rostr"]),
            Object(Matching, "game/ContinueSceneTick.cpp", extab_padding=b"\xC7\x02", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ContinueSceneDraw.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CreditHud_Load.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CreditHud_Draw.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PathFollower_AdvanceWaypoint.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PathFollower_SetWaypointIndex.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/HomingTarget_Draw.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80089C30.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8023D8F8.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/LampTester_Draw.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80169DF0.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80241C04.c"),
            Object(Matching, "game/CardCreditFlow.cpp", mw_version="GC/1.3.2", extab_padding=b"\xC7\x02" * 2, extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on"]),
            Object(Matching, "game/SpritePairOwner.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpritePairOwnerTick.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpritePairOwnerLife.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartVariantBindings.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemAliasSpriteDraw.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemAliasSprite.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpritePairOwnerFade.c"),
            Object(Matching, "game/BattleContinueSceneTimer.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/ContinueSceneTimer.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnCardRenewFadeLength.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clMrrDisp2.cpp", mw_version="GC/1.3.2", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-use_lmw_stmw on", "-inline deferred,noauto"]),
            Object(Matching, "game/fn_80244524.cpp", extab_padding=b"\x00\x00" * 3, extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,noauto", "-rostr"], mw_version="GC/2.6"),

            Object(Matching, "game/clCSSceneNextRaceBTTimer.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/CardSession_GetEjectError.c"),
            Object(Matching, "game/ShadowTree_Counts.c"),
            Object(Matching, "game/fn_80253EB8.c"),
            Object(Matching, "game/fn_8021A7BC.c"),
            Object(Matching, "game/fn_80253F2C.c"),
            Object(Matching, "game/CreditHud_SetActiveSlot.c"),
            Object(Matching, "game/PathFollower_GetPath.c"),
            Object(Matching, "game/PathFollower_GetCursor.c"),
            Object(Matching, "game/PathFollower_RequestPath.c"),
            Object(Matching, "game/LampTester_Select.c"),
            Object(Matching, "game/fn_80190658.c"),
            Object(Matching, "game/miyazakiconsole/DbgMenu_SetCallback.c"),
            Object(Matching, "game/fn_80245700.c"),
            Object(Matching, "game/fn_8023D2B4.c"),
            Object(Matching, "game/fn_80230400.c"),
            Object(Matching, "game/fn_802300C8.c"),
            Object(Matching, "game/fn_801DC510.c"),
            Object(Matching, "game/clCSPartsYNWindow.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/ItemObject_NullTick.c"),
            Object(Matching, "game/ItemSpawner_TimedRemapAndSpawn.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ISESlot_TickIfActiveNotBattle6.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/BananaPositionData_Init.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/DebugTextOutput.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemUse_Gateway.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/JObj_SetScale.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Vec3_Normalize_SafeXZY.c"),
            Object(Matching, "game/Vec3_ToYawPitch.c", mw_version="GC/2.7"),
            Object(Matching, "game/CalcSoundDirection.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/InitGlobalTimer.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ServiceMode_UpdateScheduleGate.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/DVDFile_LoadSync.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/FileLoader_LoadBin.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Math_Segment2DIntersect.c"),
            Object(Matching, "game/Vec3_ToPitch.c", mw_version="GC/2.7"),
            Object(Matching, "game/EffectSpeed_TickAndGet.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/JObj_SetRotationQuat.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clModelM_Construct.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CourseObjectManager_Init.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Scene3D_SetupProjection.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpeedBoost_Apply.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemObject_AllocFromPool.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/AudioChannel_DtorWithSeStop.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Profiler_DrawBar.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Object_DtorWithGXSync.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ResolveJointByName.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/dtor_80060024.cpp", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"], extab_padding=b""),
            Object(Matching, "game/extlib.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/KartItem_RenderCb_Mode7_Post.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Mtx4x4_TransposeTo4x3.c", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemObject_GetByteAt0xEC.c"),
            Object(Matching, "game/Vec3_Subtract_DestFirst.c", mw_version="GC/2.6"),
            Object(Matching, "game/DrawEffect_ApplyScaleAndIntensity.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/IsAudioMutedItem.c"),
            Object(Matching, "game/KartItem_RenderCb_Mode6_Post.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_RenderCb_Mode5_Post.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_RenderCb_Mode3_Post.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_RenderCb_DefaultCycle_Post.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemStateGuard_PruneIfDeadAndReport.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/BackupBuffer_InitAsTexture.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_IsAtStartSlot.c"),
            Object(Matching, "game/PlayStats_LoadOrInitForBoot.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/model_jobj_ClassInit.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/RandSeedDebug_SetEnable.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectState_ReleaseAndClear.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/InputObj_TickAndDispatch.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Object_CopyFieldsRotPosScale.c"),
            Object(Matching, "game/SpriteSlot_SetScale.c"),
            Object(Matching, "game/SpriteSlot_SetTranslateDxDy.c"),
            Object(Matching, "game/VfxSlot_SetUVScroll.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/VfxSlot_SetMatrixSourceEnabled.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/VfxSlot_SetScaleUniform.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/VfxSlot_SetRotationXYZFromVec.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/VfxSlot_SetPositionFromVec.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/VfxSlot_SetAnim.c"),
            Object(Matching, "game/VfxSlot_Release.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/VfxSlot_RegisterDraw.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/VfxSlot_Render.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/VfxSlot_TickAnim.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/VfxSlot_BindResource.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/VfxSlot_BindResourceEx.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/VfxSlot_ResolveJoint.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/VfxSlot_SetScaleVec3.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/VfxSlot_SetRotationZ.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/VfxSlot_SetRotationXYZ.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpriteSlot_SetScaleXYZ.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpriteSlot_SetRotationQuat.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpriteSlot_Render.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Vec3_Magnitude_Wrapper.c"),
            Object(Matching, "game/Mtx_Copy.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Vec3_ToYaw.c", mw_version="GC/2.7", extab_padding=b""),
            Object(Matching, "game/Vec3_Scale.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Vec2.c", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/JointByName.c"),
            Object(Matching, "game/TaRecord.c"),
            Object(Matching, "game/TaRecord_InsertResult.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Tachometer.c", extab_padding=b"\x00\x00", extra_cflags=["-i src/game"]),
            Object(Matching, "game/ParticleBurst.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/KartTireFX.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/clDrawManager.cpp", extab_padding=b"\xC6\x02\xC6\x02\xC6\x02\xC6\x02", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on"]),
            Object(Matching, "game/ItemEffectState_Init.c"),
            Object(Matching, "game/ItemEffectMgr_TickPickLowestTimer.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemEffectState_DefaultInit.c"),
            Object(Matching, "game/HeartCompoundItem.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/CarrotItemEffect_Update.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/CarrotItemEffect_Render.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CarrotItemEffect_AddDraw.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/TwinSpriteOverlay.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/clMiyoshiCardCreate.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/BiribiriLand.c", extab_padding=b"\x00\x00", extra_cflags=["-RTTI on", "-rostr"]),
            Object(Matching, "game/CardSave_Tick.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/CardSave_Tick_PollCleaningResult.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/CardSave_Tick_CaptureAndStart.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/card_save_trigger.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/CardPrintJob_TickFontTransfer.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CardPrintJob_KickFontTransfer.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_PrintReceipt.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_BuildRetryReceiptLine.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_ReceiptTables.c"),
            Object(Matching, "game/PowItem.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ShellItem.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TornadoItem.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/TornadoFlight.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/StarItem.c", extab_padding=b""),
            Object(Matching, "game/MukadeItem.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clFlowCup.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-lang=c++", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/clFlowRound.c", extab_padding=b"\x00\x00", extra_cflags=["-lang=c++", "-use_lmw_stmw on", "-Cpp_exceptions on", "-inline deferred", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clFlowRoulette.cpp", mw_version="GC/2.6", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/ObjectTree_BlendOrCopy.c", extab_padding=b""),
            Object(Matching, "game/ObjectTree_BlendOrCopy_Timed.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ObjectTree_BlendQuatLerp.c", extab_padding=b""),
            Object(Matching, "game/clNormal3D.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Object_SetField8_10_14.c"),
            Object(Matching, "game/clNormal3D_Exec.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Object_DriveAnimAndSkin.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Normal3DScale.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Object_AnimBinding.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Normal3DLoad.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Normal3DFlatten.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clRomLifecycle.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-lang=c++"]),
            Object(Matching, "game/FileLoader_Open.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clRomOverlay.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpriteAnimParamBlock.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpriteAnimHandleFlush.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpriteAnimHandleDestroy.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpriteAnimHandleCtor.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpriteGroupCreate.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/VolumeCalibration.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemHitRegistry.c"),
            Object(Matching, "game/ItemAliasLocalizedVariant.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemSelectAllowed.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/ItemLocalizedName.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemDescriptorField4.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemLocalizedAsset.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemHitBurst.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item.c", mw_version="GC/2.6", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Frame.c", extab_padding=b"\x00\x00", extra_cflags=["-lang=c++", "-Cpp_exceptions on"]),
            Object(Matching, "game/TransparentDraw.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/TripleBladeRing.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TripleBladeRing_SetWorldYaw.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TripleBladeRing_Update.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Vec3_ScaleXZ.c", mw_version="GC/2.6"),
            Object(Matching, "game/TornadoEffect.c", mw_version="GC/2.6", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-i src/game"]),
            Object(Matching, "game/ItemStateGuard_IsActive.c"),
            Object(Matching, "game/CarBodyDamage.cpp", mw_version="GC/2.0", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", "-sym on"]),
            Object(Matching, "game/TwoSubDtor_Pending_80064f58.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_Stub_Returns0.c"),
            Object(Matching, "game/KartEffectFadeTransit_Tick.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartEffectFadeTransit_GetActiveValue.c"),
            Object(Matching, "game/KartEffectFadeTransit_Dtor.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartEffectFadeTransit_Init.c"),
            Object(Matching, "game/KartItem_FlushRender.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_RenderCb_Mode7_Pre.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_RenderCb_DefaultCycle_Pre.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_RenderCb_Mode3_Pre.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_RenderCb_Mode5_Pre.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_RenderCb_Mode6_Pre.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_RenderCb_Mode2or4_Pre.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_RenderCb_Modes.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectState_HasContent.c"),
            Object(Matching, "game/EffectSteering.c", extab_padding=b"", extra_cflags=["-lang=c++", "-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline noauto", "-sym on"]),
            Object(Matching, "game/EffectActor_BindKartTargetPair.c"),
            Object(Matching, "game/KartShellRibbonDraw.c", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/DebrisArray_DrawForward.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/DebrisArrayDraw.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/DebrisArray.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/DemoFlow_ResetTwoFlags.c"),
            Object(Matching, "game/ItemObject_RaycastWallStub.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemObject_SetByte18c.c"),
            Object(Matching, "game/PreloadItemResources.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PreloadEffectResources.c", extra_cflags=["-Cpp_exceptions on"]),
            # group2 batch (0x8009B98C..0x801077C8)
            Object(Matching, "game/ISE_ScaleColumnDirectionByMagnitude.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Unknown_DeleteIfFlag_800a5188.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/VSModeIntro.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),  #g2
            Object(Matching, "game/AnimState_Reset.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/AnimState_New.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_SetFlagsByte.c"),  #g2
            Object(Matching, "game/DrawEffect_Free.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_SpawnWithDescriptor.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/DrawEffect_SpawnByType.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_SpawnDirect.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/VfxLaughInner_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/CharaPop12_SpawnAll.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/KartShellRibbon_DrawCb.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/SpawnRisingTextAndBurst.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_SetFloat110.c"),  #g2
            Object(Matching, "game/DrawEffect_Cb_DualBurstSpawner_2x4.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/EffectItem4SpawnSubFlamePair_Tick.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_RalySmokeSpawner_4Wheel.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartVfx4B_StubInit.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_ItemBoxBurstFlash_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_ItemBoxBurstSpawner.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_UVScroll_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartHaloPlate_Init.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_TrailDot_Spawn.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DbgScene_InitAnimSlotArray.cpp", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),  #g2
            Object(Matching, "game/DbgScene_CopyMatrix3x4Transpose.c"),  #g2
            Object(Matching, "game/Mtx_TransposeToMtx44.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Vec3_HorizontalYawTo.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Vec3_PitchTo.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Vec3_HorizontalDistance.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Vec3_DistanceSqrt.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Mtx44_TransformVec3.c"),  #g2
            Object(Matching, "game/Mtx44_GetZAxisScale.c", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/1.3"),
            Object(Matching, "game/Mtx44_FromEulerXYZTrans.c", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/2.0"),
            Object(Matching, "game/BuildOrientationFromYaw.c"),  #g2
            Object(Matching, "game/Mtx44_GetTranslation_RowMajor.c"),  #g2
            Object(Matching, "game/Mtx44_GetYawOfPosZ.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Mtx44_GetTranslation_ColMajor.c"),  #g2
            Object(Matching, "game/ItemClassTable.c"),
            Object(Matching, "game/ItemModelTables.c"),
            Object(Matching, "game/ItemAliasTable_LookupSlotIndex.c"),  #g2
            Object(Matching, "game/ItemObject_GetGroundTypeAt.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/KartItem_QueryEffectStateFromIse.c"),  #g2
            Object(Matching, "game/ItemObject_Tick_AwaitInitThenFree.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartShadow_TwoSlot.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/DrawEffect_SpawnWithMatrix.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/DrawEffect_KartWheel_TripleChildSpawn.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/DrawEffect_KartImpactRing_AdvanceByVfxDelta.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/KartFadeInEffect_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_BurstSpawner_Bind6Then4or5.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/AnimState_GetTotalWeight.c"),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartFlatBurst_Spawner.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_SmokePuff_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/HandOverItem_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Mtx44_GetYawOfPosZ_Padded.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/CourseInteractMover_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartSparkleSpray_Spawner.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemRes_LookupDatPathByKey.c"),  #g2
            Object(Matching, "game/DrawEffect_TickAndCull.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Mtx44_GetPitchOfNegX_Lean.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Mtx44_GetPitchOfPosZ.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_KartItemTrail_ExplodeAndPropagate.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartItemTrail_SpawnerSwarm.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/AngleStepForward_OrSnap.c"),  #g2
            Object(Matching, "game/Mtx44_Scale_Uniform.c"),  #g2
            Object(Matching, "game/DrawEffect_Splatter_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx86_BoostRingCenter_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Vec3_OrthoProjectThenScaleByLen.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/BombExplosion_InitOrDestroy.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/EffectVfx16_StarItemBurst_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/VfxLaugh_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/KartItem_ApplyEffectToTarget.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ZlibInflate_BufferToBuffer.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-i src/zlib"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_MatrixSourced_Bind63.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_KartImpactRing_SpawnFromVfx.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_CircleFlare_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_SparkDescend_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/KartBurstShard_SpawnSet.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/Mtx44_GetPitchOfNegX.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Mtx44_GetPitchOfPosZ_Padded.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartTwoPlaneRing_Tick.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/Mtx44_GetYawPitchOfPosZ.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Kind2426_FastDrop.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/Terrain_FlagsToTypeId.c"),  #g2
            Object(Matching, "game/Terrain_FlagsToTypeId_nm1.c"),  #g2
            Object(Matching, "game/Terrain_FlagsToTypeId_nm2.c"),  #g2
            Object(Matching, "game/ItemObject_CheckPairCollision.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartVfx_Bind1_Damage.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartVfx_Bind6_YawZ.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_CheckKartCollision.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx82_FieldItemDropPuff_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/KartShellRibbon_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartTrail_Bind3E.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartRotatingSparkle_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartFlatBurst_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/fn_80105CC4.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/Terrain_FlagsToDebugString.c", extra_cflags=["-Cpp_exceptions on", "-str reuse,readonly"]),  #g2
            Object(Matching, "game/Effect_KartGlow_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Mtx44_Translate.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx15_StarItemAura_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/KartBurstShard_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemTable_PopulateAliasedSlots.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_TryAcquireTarget.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartImpactRing_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_SpawnWithAlias.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/KartImpactRingItem_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/KartAttachedSpin_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartVfx_Bind4or5_Variant.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_KartDustRing_Update.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/RisingTextSprite_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx134_KartHitBurst_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_BurstSpawner_30Frame.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/ItemObject_ChainShell_BoundOrbit_Sub.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_ReleaseCallbackResources.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/HitMessageOverlay.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", "-sym on"], mw_version="GC/2.6"),  #g2
            Object(Matching, "game/DrawEffect_KartSpark_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Mtx44_Inverse_GaussJordan.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Kind3b_Dossun.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/VfxBannerSequence_Tick.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/FinalLapCoinJump_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_WheelSpark_Bind4D.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_WaraiBukuro_SettleOnGround.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartFire_WithSE99.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/KartFx_DispatchByStateBits.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/EffectVfx7F_PulseFan_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartSparkleSpray_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Kind28_BananaTrioSpawner.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx88_DustHelix_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_SealMissile_BounceSettle.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/CharaPop12_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Boomerang_ReturnAndAcquireTargetTick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx84_85_BoostChargeRing_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/GameMode_TitleSelect.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-sym on"]),  #g2
            Object(Matching, "game/RankLog.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,noauto", "-use_lmw_stmw on", "-sym on"]),
            Object(Matching, "game/DbgMenu.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on"], extab_padding=b""),  #g2
            Object(Matching, "game/ShadowAreaMgr.cpp", mw_version="GC/2.6", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on"]),  #g2
            Object(Matching, "game/EffectVfx13or14_MushroomDust_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx6D_KartSmokeSpark_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx72_ItemStarAura_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx83_ItemWingBurst_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx4E_TextSplash_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx1C_DriftSparkRing_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx9_DriftSpark_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx13_14_84_85_BoostSpark_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_MutekiStar_VfxA.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_MutekiStar_VfxB.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartItemStatus_Bind0C.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartItem_Bind6E_3Phase.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartWheel_DualSpawn.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/DrawEffect_KartWheel_TripleChildUpdate.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_RalySmokeVariant_Tick.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartWheelSmokeOrbital_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/DrawEffect_Cb_KartItemTrail_4Phase.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/GabyouTripleParent_Update.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/ShellPilePiece_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ShellPile_Spawn.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/ItemObject_TickHornBlastShockwave.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Kind29_LightAttachment.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Kind28_BananaTrioChild.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Kind27_TimedDrop.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Kind2c_Horn.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Teresa_TrackToKart_Sub.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/ItemObject_Teresa_GrabAndArc_Sub.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Kind2b_Teresa.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/ItemObject_ChainShell_GrabAndArc_Sub.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Kind2d_ChainShellPair.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Dispatch24To29.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Dispatch1eTo23.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Dispatch16To1d.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_DispatchcTo15.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_DispatchShellGroup.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Dossun_State2_Drop.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Dossun_State1And2_HeldOrFly.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/GreenShell_State1_Held.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Kind3dTo3f_GreenShell.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/Enraku_State1_Held.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Kind40_Enraku.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/KuppaShell_State1_Held.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_Tick_Kind41_KuppaShell.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Boomerang_LaunchAndTickStateMachine.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/BoomerangItem_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/BombExplosion_UpdateShockwaveVfx.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/HandOverItem_HandToHandTick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/fn_80100284.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_Tick_KinokoNoKona.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_SealMissile_ClampOn.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/Item_SealMissile_ClampOn59.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_SealMissile_Flight.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_Tick_SealMissile.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_KartPart_HeldThrown.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_Tick_KartPart.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/Item_WaraiBukuro_ClingToKart.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_WaraiBukuro_HeldThrown.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_Tick_WaraiBukuro.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_FireBall_HeldThrown.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_Tick_FireBall.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/fn_80107040.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/clGame.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/AnimState_Step.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/ItemCollision_Check.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/ItemHit_Dispatch.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/EffectVfx29_30_Item4SubFlame_Tick.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/EffectVfx55_HornBlastTrio_Tick.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/KartPair3ArmUpdate.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/clGameMain.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/RaceScene_RenderPass.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/RaceScene_RenderFrame.cpp", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/TaMode_FrameUpdate.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred,auto", "-RTTI on"]),
            Object(Matching, "game/EffectItemChainIndicator_Tick.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/ItemObject_WriteVectors.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemTracker.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clFlowItem.cpp", mw_version="GC/2.6", extab_padding=b"\xc7\x02" * 7, extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/LapBannerScene.c"),
            Object(Matching, "game/FinalLapBanner_Init.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SeqMenuScene.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-lang=c++", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/FinalLapCoinJump_SetEnable.c"),
            Object(Matching, "game/ShadowBillboard_Lerp.c", mw_version="GC/2.6"),
            Object(Matching, "game/ShadowBillboard_Setters.c", mw_version="GC/2.6"),
            Object(Matching, "game/ShadowBillboard.c", mw_version="GC/2.6", extab_padding=b"", extra_cflags=["-sym on"]),
            Object(Matching, "game/Jyugemu_ReverseFlag.c"),
            Object(Matching, "game/Jyugemu_Flag_SetKartDriver.c"),
            Object(Matching, "game/Jyugemu_Flag_Render.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/Jyugemu_Flag_Tick.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Jyugemu_Flag_Dtor.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/Jyugemu_Flag_Ctor.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-lang=c++"]),
            Object(Matching, "game/Jyugemu_ReverseFlag_Tick.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Jyugemu_ReverseFlag_Dtor.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/Jyugemu_ReverseFlag_Ctor.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Jyugemu_ReverseFlag_Enable.c"),
            Object(Matching, "game/CreditMgr.c", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-sym on"]),
            Object(Matching, "game/TEXPaletteAccessors.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CardTaskPrintJob_IsSuccess.c"),
            Object(Matching, "game/CardPrinterChecker_StartCleaning.c"),
            Object(Matching, "game/CardTaskPrintJob_IsRunning_Thunk.cpp"),
            Object(Matching, "game/CardTaskPrintJob_InitStateVector.c"),
            Object(Matching, "game/CardPrinterChecker_Draw.c", extab_padding=b""),
            Object(Matching, "game/CardRW_GetSubState.c"),
            Object(Matching, "game/CardSaveData_Parser.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CardUnpackLegacy.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/InputCmdLifetime.cpp", extab_padding=b"\xc6\x02", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_GetResponsePayload.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_ForceFail.c"),
            Object(Matching, "game/card_send_track_data.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], extab_padding=b""),
            Object(Matching, "game/PcbIdToIpAndModify.c"),
            Object(Matching, "game/PcbIdToIp.c"),
            Object(Matching, "game/Sci2Card_SendCmds.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/OperationClockState.c"),
            Object(Matching, "game/PlayStats_Accumulate.c"),
            Object(Matching, "game/PlayStats_Counters.c"),
            Object(Matching, "game/PlayStats_Session.c"),
            Object(Matching, "game/PlayStats_CopyStatsBlock.c", mw_version="GC/2.6"),
            Object(Matching, "game/clCGameDemoWC_Stubs.c"),
            Object(Matching, "game/clCGameDemoWC/Dtor.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,auto", "-rostr"]),
            Object(Matching, "game/Debug.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ServiceButton_Handler.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Camera.c"),
            Object(Matching, "game/Game_Shutdown.c", extra_cflags=["-Cpp_exceptions on", "-lang=c++"]),
            Object(Matching, "game/BootDispatcher.cpp", mw_version="GC/2.6", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Profiler.c"),
            Object(Matching, "game/Cleanup_DtorMinimal.cpp", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/Profiler_RecordFrame.c"),
            Object(Matching, "game/MetricsTable.c", extab_padding=b""),
            Object(Matching, "game/LObjList.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SceneModel_Init.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_Tick.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/MemoryManager_Alloc.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/MemoryManager_TimedFree.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/MemoryManager_New.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SceneFlow.c"),
            Object(Matching, "game/card_eject.c"),
            Object(Matching, "game/Sci2Card_Status.c"),
            Object(Matching, "game/SceneRender.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/Camera_Create.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/ClRomTable_PurgeAll.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/clRomAccessors.c"),
            Object(Matching, "game/clRomDtor.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Archive.c"),
            Object(Matching, "game/CollisionFile_FixupPointers.c"),
            Object(Matching, "game/Terrain_GetGroundHeight.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Terrain_GetGroundHeight_nm1.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Terrain_RaycastWall.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Terrain_FindTriangleAtPosition.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Math_SegmentIntersection2D.c"),
            Object(Matching, "game/Terrain_WallSegmentTest.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Collision.c"),
            Object(Matching, "game/Terrain_StepAndResolve.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Terrain_WallEdgeTest.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/StrPcb_988.c"),
            Object(Matching, "game/StrPcb.c"),
            Object(Matching, "game/StrPcb_Tick.c", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/StrPcb_Control.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/StrPcb_WaitForState1.c", mw_version="GC/1.3", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/StrPcb_Commands.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/StrPcb_Lifetime.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/StrPcb_Lifetime_get.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/StrPcb_Lifetime_nm1.cpp", mw_version="GC/1.3", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred", "-sym on"]),
            Object(Matching, "game/StrPcb_RegisterAtExitCleanup.cpp", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/PcbConn_MarkDisabled.c"),
            Object(Matching, "game/PcbConn_RecycleIfOver.c"),
            Object(Matching, "game/Clamp.c"),
            Object(Matching, "game/NoOpStubs_38f54.c"),
            Object(Matching, "game/Allocator_Deallocate.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Stub_NoOp_38f80.c"),
            Object(Matching, "game/InputMgr_GetPlayer.c"),
            Object(Matching, "game/QuadFrame_FromPackedCorners.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/QuadFrame_FromCornerPtrs.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/InputMgr.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/DMAChannelManager_Init.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-lang=c++", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemObjectManager_Init.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clInputJAMMA.cpp", extab_padding=b"", extra_cflags=["-RTTI on", "-rostr", "-inline deferred", "-Cpp_exceptions on"]),
            Object(Matching, "game/JvsInputStubs.c", extab_padding=b"", extra_cflags=["-lang=c++", "-RTTI on", "-rostr", "-inline deferred", "-Cpp_exceptions on"]),
            Object(Matching, "game/JvsInputMetrics.cpp", extab_padding=b""),
            Object(Matching, "game/ItemRes_Thunk.c"),
            Object(Matching, "game/dtor_8024F40C.c"),
            Object(Matching, "game/ItemEffectBus.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Sci2Card_PollAndAdvanceState.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CardSession_OnServiceTriggerAbort.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CardRegister_Session_Tick.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CardRegister_KickoffArm.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_WaitPingStatus.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_BeginSpace.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_WaitCleaningComplete.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_BeginReset.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_WaitResetComplete.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_BeginCleaning.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CardSession_PollFsmStatus.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CardSavedata_LoadShadow_TriggerUnused.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/PathCursor_ResetToPath.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/PathCursor_Free.c"),
            Object(Matching, "game/PathCursor_InitFromPath.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/CourseEnvironment.cpp", extra_cflags=["-sym on", "-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], extab_padding=b""),
            Object(Matching, "game/PathManager_Lookups.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PathManager_RefreshFinishPositions.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PathManager_UpdateAll.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Race_CompareKartProgress.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Path_ResetCursorForKart.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PathManager_RegisterCarObject.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/PathParticipantArray_Dtor.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PathManager_Init.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/dtor_8006178C.c"),
            Object(Matching, "game/dtor_80064CD4.c"),
            Object(Matching, "game/LakituStart_Dtor.c"),
            Object(Matching, "game/JObj_IsForwardDotBelowThreshold.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/JObj_SetExpressionByIndex.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/AnimState_UpdateEquipped.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SetAnimState.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemHandler_Star.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_TickEffectStage_a.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemHandler_Shell.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_TickEffectStage_b.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_TickStunStateMachine.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_TickTrailingFx.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/RenderObj_CleanupItem.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_BroadcastParamToCarAndISE.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItem_Fields.c"),
            Object(Matching, "game/KartItem_RankSlot.c"),
            Object(Matching, "game/TexMgr_Init.c"),
            Object(Matching, "game/GetCourseSectionType.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemUnlockGridResolve.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemUnlockGrid.c"),
            Object(Matching, "game/InitRumbleController.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/HUD_SetRacePosition.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/HUD_SetTotalLaps.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/HUD_SetCurrentLap.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/IsCardValid.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PCBCheckRecv.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-sym on"], extab_padding=b""),
            Object(Matching, "game/PCBCheckProcess.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/GetTextureByIdAndLang.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/AssocTree_FreeAll.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/AssocTree.c", mw_version="GC/2.6"),
            Object(Matching, "game/ItemDisplay_Stop.c"),
            Object(Matching, "game/ItemDisplay_Destroy.c"),
            Object(Matching, "game/ItemDisplay_GetOrCreate.c"),
            Object(Matching, "game/ItemSelect.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemBox_ProcessPickup.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemSelect_DrawUIHelperIfActive.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemSelect_Pending.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/clItemBox_StepFn_Debris.c"),
            Object(Matching, "game/clItemBox_StepFn_Bobbing.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/clItemBox_StepFn_PopOut.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/clItemBox_ResetTimer_IsPickedUp.c"),
            Object(Matching, "game/clItemBox.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-inline deferred"]),
            Object(Matching, "game/clItemBoxManager.cpp", extab_padding=b"", mw_version="GC/2.0", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/MJObj_ColorFloat.c", extab_padding=b""),
            Object(Matching, "game/MJObj_InitMember.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/MJObj_SetColor.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], extab_padding=b""),
            Object(Matching, "game/DisplayBuffer_GetByIndex.c"),
            Object(Matching, "game/TexMgr_Apply.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Effect.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/KartFx.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/KartFxDustPiece.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxDust.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxBoost.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/KartFxBoostFlame.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-i src/game"]),
            Object(Matching, "game/KartFxJump.cpp", extra_cflags=["-Cpp_exceptions on", "-i src/game"]),
            Object(Matching, "game/KartFxJumpSpawner.cpp", extra_cflags=["-Cpp_exceptions on", "-i src/game"]),
            Object(Matching, "game/KartFxLand.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxFlash.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxAuxAccel.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxSlot60.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxDriftParticle.cpp", extra_cflags=["-Cpp_exceptions on", "-i src/game"]),
            Object(Matching, "game/KartFxDrift.cpp", extra_cflags=["-Cpp_exceptions on", "-i src/game"]),
            Object(Matching, "game/KartFxHorn.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxDriftSparkParticle.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxChargeIcon.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxDispatchA.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/KartFxDispatchE.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/KartFxDispatchD.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/KartFxRingRay.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxExhaustRay.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxBurnout.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxRing.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartFxDispatchB.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EffectTwoChild8F.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EffectChild35.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EffectFourSpark.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EffectChild3C.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EffectSparkSprayInit.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EffectKartAttach59.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectInit7E.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectBurst8F.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectSpinBurst.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectKartWaveGlow.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectDustBurst4.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EffectHitFlash.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectExplosionPiece.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectKartOrbitSpark.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectStarBurst.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectSparkPlain.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectCluster16.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EffectKartJoint15.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectDrift7A.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectSpark72.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectDrift79.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectExplosionCompound.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectKartJoint12.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EffectInit5F.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectVfxRenderHook.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectVfx.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectSeC2.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectInit25.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/VfxSpritePopup.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectInit31.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectInit76.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectChildPair.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectPlaceE4.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EffectAnim5A.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectDustScatter.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectYawPitch.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CoinJumpFx.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CelebPop17Update.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CelebPop17Spawn.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CoinJumpFxSpawn.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EffectKartTrail3A.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectUvScroll.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectRotatePair.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectVariant77.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectSparkSprayPlace.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectSparkSprayCompound.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/NokoNoko_CountDefeated.c"),
            Object(Matching, "game/NokoNoko_Update.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/NokoNoko_InitEntity.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/NokoNoko_FindNearest.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/NokoNoko_CheckHitAndKill.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/NokoNoko_Render.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/NokoNoko_Init.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/FigureSlot_Tick.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clFlowNamcam.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/clFlowFigure_Unlocks.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/NokoNoko.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartMovement_SetPosition.c"),
            Object(Matching, "game/TrampolineTo_801ba110.c"),
            Object(Matching, "game/AcError_LogIfError.c"),
            Object(Matching, "game/NamCam_LoadImage.c"),
            Object(Matching, "game/Asset_LoadAndDecompressByType.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/NamCam_GetImageHandle.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/NamCam_TickShutdownCountdown.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/NamCam_End.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/NamCam_Init.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/ISESlot_Update.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ISESlot_Deactivate.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ISESlot_Lifecycle.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/WarpZoneVector_Insert.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr", "-inline noauto,deferred", "-sym on"]),
            Object(Matching, "game/WarpDashMgr_Init.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/WarpZone_Dtor.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/clFlow.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "ui/UI_PlaySeToggle.c"),
            Object(Matching, "ui/UISoundClSound4D.c"),
            Object(Matching, "ui/UI_PlaySeDecide.c"),
            Object(Matching, "game/CarObject_SetReverse.c"),
            Object(Matching, "game/CoinEvent.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CoinEvent_PlaySE_0x13.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/DebugOverlay_KartPhysicsForLocalPlayer.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartMovement.c"),
            Object(Matching, "game/KartDriver_New_Empty.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/GetItemDataEntry_Bounded.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemUseStats.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PathCursor.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/PathCursor_FindNearest.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartMovement_GetVelocityMagnitude.c"),
            Object(Matching, "game/KartItem_TriggerStateAction.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartMovement_CanReceiveItem.c"),
            Object(Matching, "game/KartItem_CancelAndQueueDefault.c"),
            Object(Matching, "game/LakituStart.c"),
            Object(Matching, "game/LakituStart_UpdateCountdown.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ObjectChain_RenderInZRange.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/LakituStart_Init.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Object_RenderJObjIfWithinRange.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/GlobalTimer.c"),
            Object(Matching, "game/Rand.c"),
            Object(Matching, "game/Rand_RangeInt.c"),
            Object(Matching, "game/ItemObjectManager_Controls.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/JumpDistanceMode_PredictLanding.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/JumpDistanceMode_CopyKartMovement.c"),
            Object(Matching, "game/BombItem_DropAndSpawnExplosionTick.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/SpriteSlot_SetRotationQuatFromVec.c", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/SpriteSlot_SetPositionFromVec.c", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/SpriteSlot_Destroy.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/SpriteSlot_Container_Free.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/SpriteSlot_InitNonLoop.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/clItemBoxResponder_CmdGroup.c"),
            Object(Matching, "game/Rand_RangeIntMax.c"),
            Object(Matching, "game/RivalRun_PathFollowerInit.c"),
            Object(Matching, "game/RivalRun.c", mw_version="GC/2.6", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/EggItem.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/GabyouItemFlight.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/GabyouItemHit.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/GabyouItemImpact.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/GabyouItemReturn.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/GabyouItemFall.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/GabyouItemTick.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/GabyouItemActive.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/GabyouItemHeld.cpp", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/GabyouItemUpdate.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/GabyouItemDispatch.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/GabyouTripleChild.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/TaruItem_OnGroundDriftTick_25.c", extab_padding=b""),
            Object(Matching, "game/TaruItem_Tick_HeldAndHoming_25.c", extab_padding=b""),
            Object(Matching, "game/TaruItem_Dispatch_25.c", extab_padding=b""),
            Object(Matching, "game/ReverseChallenge.cpp", extab_padding=b"\x00\x00", extra_cflags=["-i src/game", "-Cpp_exceptions on", "-RTTI on", "-inline deferred,noauto", "-rostr"]),
            Object(Matching, "game/OnchiSpeaker_State2_Active.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/OnchiSpeaker_State2_Flight.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/OnchiSpeaker_State1_Held.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/ItemObject_Tick_Kind3c_OnchiSpeaker.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/BananaTriple_StuckOnDriverTick.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/BananaTriple_OnImpactTick.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/BananaTriple_Tick_HeldAndHoming.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/BananaTriple_Dispatch.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/VBlank.c"),
            Object(Matching, "game/Matrix4Translation.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Matrix4RotZ.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Matrix4Leaf.c"),
            Object(Matching, "game/Matrix4RotXY.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Matrix4Multiply.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PCBCommBroadcast.c", extra_cflags=["-lang=c++", "-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CardCreate_Page.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/CoinSystem_RemoveCoins.c"),
            Object(Matching, "game/DVDLoad_Stats.c"),
            Object(Matching, "game/DVDLoad_ReadFileTimed.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/BananaField_Render.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/BananaField_CheckCollision.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/BananaField_TestHitBox.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/DVDLoad_DrawDoneCallback.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/DVDLoad_AsyncStop.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/DVDLoad_AsyncStart.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/DVDLoad_OpenAllocReadRelocSync.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/DVDLoad_ReadChunkHandle.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/DVDLoad_WaitIfSamePage.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/FUN_8007e344.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TransitionEffect.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-i include/libc", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on"]),
            Object(Matching, "game/DVDLoad_RecordOpStart.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PcbConn_GetStateName.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PcbListener_GetStateName.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PcbListenerAccept.c"),
            Object(Matching, "game/TCPListen_Poll.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PcbListenerLifetime.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TCPConn_LogError.c"),
            Object(Matching, "game/TCPConnRecv.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/PcbConn_TryReceiveAck.c"),
            Object(Matching, "game/TCPConnSend.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/TCPConn.c"),
            Object(Matching, "game/TCPConnEnqueue.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TCPConn_Reset.c"),
            Object(Matching, "game/TCPConnPoll.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/TCPConnCloseInit.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PcbConn_Close.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TCPConnLeaf.c"),
            Object(Matching, "game/TCPConn_AllocTxBuffer.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/main.c"),
            Object(Matching, "game/clMenuInput.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/AddCoinsFromExtraStage.c"),
            Object(Matching, "game/GetKartParamBlock.c"),
            Object(Matching, "game/NokoNokoChallenge_TransitionToResult.c"),
            Object(Matching, "game/MiniGame.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-lang=c++", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/CoinChallenge.cpp", mw_version="GC/2.6", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            # group6 (0x801FC1E0..0x8024D764) TUs
            Object(Matching, "game/UISeHelpers.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnCardT01.cpp", extab_padding=b"\xC7\x02" * 4, extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,noauto", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnCardT02.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnCardFadeLength.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnCardT0Interface.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clCardErrCheck.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnCardErr.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnCardT0Interface_m2.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnSetting.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/clFloatCntSchedule.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnBackTask.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-use_lmw_stmw on", "-inline deferred,auto", "-rostr", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnLabel.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            MslObject(Matching, "game/clMnPopup.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,noauto", "-rostr", *cflags_msl_cpp], mw_version="GC/2.6"),
            Object(Matching, "game/clMnTaskInterface.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline noauto", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnYesNoWindow.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,auto", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnYesNoManager.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/anon_80207E3C.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/anon_80207E3C_nm1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/anon_80207E3C_tail.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/anon_80208E30.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/anon_80208E30_nm1.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/anon_80208E30_exact2.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/CardReward.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/CardReward_nm1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/CardRewardSnapshot.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/CardReward_nm2.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/CardReward_nm2_tail.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/clYokome.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-RTTI on", "-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"], mw_version="GC/2.6"),
            Object(Matching, "game/ItemDisplay.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/ItemDisplay_m1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/ItemShowcase.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/ItemShowcase_nm1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnSystem01Battle.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,noauto", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/ContinueScene.cpp", extab_padding=b"\xC7\x02" * 2, extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/BattleContinueScene.cpp", extab_padding=b"\xc7\x02" * 3, extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,auto", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/ContinueScene_nm1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/ContinueScene_tail.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/RoundResult.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/RoundResult_nm1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/ItemBanner.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnSystem01Single.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnSystem01.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,noauto", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clMnSystem.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,noauto", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clFlowFigureBT.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clFlowEntryBT.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            MslObject(Matching, "game/clTimeupDisp.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clCTaskManager.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto", *cflags_msl_cpp]),
            Object(Matching, "game/CardSession_Reset.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CardSession.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clCGameDemoDN.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"], mw_version="GC/2.6"),
            Object(Matching, "game/clCGameDemoYI.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"], mw_version="GC/2.6"),
            Object(Matching, "game/clCGameDN.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"], mw_version="GC/2.6"),
            Object(Matching, "game/ScoreDisplay.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/2.6"),
            Object(Matching, "game/clRaceCountNum.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"], mw_version="GC/2.6"),
            Object(Matching, "game/clCoinDisp.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-RTTI on", "-inline deferred,noauto", "-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/CoinReward.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/CoinMilestoneTable.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/TextRow_SetAlpha.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/TextRow_Layout.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/TextRow_AddText.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/TextRow_Draw.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/clCpop.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/CoinReward_fader.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/CreditHud_Update.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/2.6"),
            Object(Matching, "game/CreditHud.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/2.6"),
            Object(Matching, "game/clCrsDisp.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"], mw_version="GC/2.6"),
            Object(Matching, "game/FlashFx.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSOrgKartModel.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred,auto", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/FlashFx_nm1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/2.6"),
            Object(Matching, "game/FlashFx_m1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSPartsContPlayerBT.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSSceneAccoladeTA.cpp", extab_padding=b"\xc7\x02", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSSceneChangeSingle.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"], mw_version="GC/2.6"),
            MslObject(Matching, "game/csSceneCoinMilage.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto", "-sym on", *cflags_msl_cpp], mw_version="GC/2.6"),
            Object(Matching, "game/clCSSceneGetRace.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSSceneNextRaceBT.cpp", extab_padding=b"\xC7\x02", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSSceneNextRaceBT_nm1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSSceneNextRaceBT_tail.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSSceneNextRaceGP.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clDNBress.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"], mw_version="GC/2.6"),
            Object(Matching, "game/clDNFlash.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"], mw_version="GC/2.6"),
            Object(Matching, "game/DNLensflare.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clDNStartCamera.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"], mw_version="GC/2.6"),
            Object(Matching, "game/clDNStartDino.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"], mw_version="GC/2.6"),
            Object(Matching, "game/EnemyFace.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/EnemyFace_queue.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/EnemyFace_exact1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/EnemyFace_nm1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/EnemyFace_exact2.cpp", extab_padding=b"\x00\x00", extra_cflags=["-RTTI on", "-rostr", "-inline deferred,noauto", "-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/EnemyFace_nm4.cpp", extab_padding=b"\x00\x00", extra_cflags=["-RTTI on", "-rostr", "-inline deferred,noauto", "-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/EnemyFace_exact5.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/EnmyFaceEffect.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"], mw_version="GC/2.6"),
            Object(Matching, "game/EName3D.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-inline deferred", "-Cpp_exceptions on", "-RTTI on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/ENo3D.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-use_lmw_stmw on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/FaceEffect.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-use_lmw_stmw on", "-rostr", "-inline deferred"], mw_version="GC/2.6"),
            Object(Matching, "game/FAllDisp.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-use_lmw_stmw on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/TimerDisp.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/FlowCardCheck.cpp", extab_padding=b"\x00\x00", extra_cflags=["-RTTI on", "-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred,auto", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/FlowCardCheck_hooks.cpp", extra_cflags=["-RTTI on", "-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/ObjGroup.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CoinBonus.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/KartAlertPanel.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/RacePopups.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/SpeedHud.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"], mw_version="GC/2.6"),
            Object(Matching, "game/TitleNameHudUpdate.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,noauto", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/HudManager.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/HudManagerHide.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/HudManagerModes.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/HudManagerDisp.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/HudManagerLap.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/HudManagerLife.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/HudFind.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/ItemViewer.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"], mw_version="GC/2.6"),
            Object(Matching, "game/acLib.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/acLib_nm1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            Object(Matching, "game/acLib_tail.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"], mw_version="GC/2.6"),
            # group6-end
            Object(Matching, "game/NokoNokoChallenge.c", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/SuikaBallObj_Render.c"),
            Object(Matching, "game/Sprite_Destroy.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpriteSystem_EnsureInit.c"),
            Object(Matching, "game/Scene3D_GetCameraPos.c"),
            Object(Matching, "game/LUT_Sin12Bit.c"),
            Object(Matching, "game/LookupSin.c", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/LookupCos.c", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/FrameUpdate.c", extra_cflags=["-use_lmw_stmw on"], mw_version="GC/1.3.2"),
            Object(Matching, "game/Cosf_LUT_Wrap.c"),
            Object(Matching, "game/Sinf_LUT_Wrap.c"),
            Object(Matching, "game/LUT_Sine.c"),
            Object(Matching, "game/LUT_Cosine.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/Item_GetDescriptor.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_GetDescriptorField0.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemSelectChildSpriteDraw.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemSelectChildSpriteMethods.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemSelectChildSpriteUpdate.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemSelectChildSpriteDtor.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemSelectChildSpriteCtor.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PathFollower_EnsureGlobalAlloc.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/GetEnemyParam.c", extab_padding=b"\x00\x00", extra_cflags=["-lang=c++", "-Cpp_exceptions on"]),
            Object(Matching, "game/clLineManager.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on"]),
            Object(Matching, "game/JObj_Visibility.c"),
            Object(Matching, "game/CourseBgm_Free.c"),
            Object(Matching, "game/CourseBgm_Load.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/EffectSpeedAction_SpeedScale_Dtor.cpp", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,auto", "-rostr", "-sym on"], extab_padding=b""),
            Object(Matching, "game/clNormal3D_Construct.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/cLNormal3DWrap_Mgr_GetPeakActiveCount.c"),
            Object(Matching, "game/cLNormal3DWrap.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline noauto,deferred", "-sym on"]),
            Object(Matching, "game/FreeMediaBuffers.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            # Phase 3a-small: 11-fn dtk reversed-extab group bundle (no extab
            # entries, just .text). All 11 fns initially asm_fn; promote to
            # matched 1 fn at a time via sub-agent dispatch.
            Object(Matching, "game/auto_801223E8_block.c"),
            Object(Matching, "game/Archive_GetCurrent.c"),
            Object(Matching, "game/ItemAlias.c"),
            Object(Matching, "game/KartDriver_Dtor.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/KartDriver_InitFull.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
        ],
    },
    {
        # .text 0x801077C8..0x8015A6E4 (coins / minigame objects / sprites)
        "lib": "game_801077C8",
        "mw_version": "GC/1.3.2",
        "cflags": [*cflags_base, "-Cpp_exceptions on"],
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/csAnim.c", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/csAnim_Reset.c"),
            Object(Matching, "game/KartPreview.c", extab_padding=b"\x00\x00", extra_cflags=["-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/PreviewModel.c", extab_padding=b"\x00\x00", extra_cflags=["-sym on", "-inline deferred", "-RTTI on", "-rostr"]),
            Object(Matching, "game/clCSPartsPedal.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,noauto", "-sym on"]),
            Object(Matching, "game/RenderTargetSingleton.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/CourseTables.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/OrthoCam.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/ZoneList.c", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.7"),
            Object(Matching, "game/ZoneList_Attract.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.7"),
            Object(Matching, "game/LogoAnim.c", extab_padding=b"\x00\x00", extra_cflags=["-RTTI on", "-rostr", "-inline deferred", "-sym on"]),
            Object(Matching, "game/PushPrompt.c", extab_padding=b"\x00\x00", extra_cflags=["-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/ResultFx.c", mw_version="GC/2.6", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/ConfettiField.c", mw_version="GC/2.6", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/ResultFxScene.c", mw_version="GC/2.6", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/PodiumPose.c", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/CSPartsResultRank.c", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr", "-sym on"]),
            Object(Matching, "game/CSPartsResultStage.c", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/CSPartsResultTimeNum.c", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/ResourceSlot.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/SpriteHandlePool.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Item_Tick_Hou2.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_Unibo.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80107B00.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_EiyoDrink.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_Magnet.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_MameDrink.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8010829C.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Pump_Held.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_Pump.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80115474.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80119F80.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80112BE4.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80113500.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/fn_801092B0.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_Bero.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80111124.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_Tick_GunyaGummi.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8010AA54.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_KannsyakuDama.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_Triple.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_BossGaraga.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8011C008.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/fn_8011562C.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_GunyaGummi_SquashOnLanding.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_NiseMarioCoin_Held.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8010EA84.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8010BF20.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/fn_8010DA90.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_HanakusoBakudan.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_GunyaGummi_ReboundOffKart.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_Tick_Bagubaguti.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_PrincessBird.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_RarryX.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Resource_LoadTexUV.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_Tick_UsaMimi.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8011C20C.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8011CC34.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80113114.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8010B664.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_NiseMarioCoin.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8011D118.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8010BA74.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_BikuuriBall.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_GunyaGummi_Thrown.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8010EC6C.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80113F30.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_NezumiBakudan.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80115894.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_BikuuriBall_HeldThrown.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8011A184.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8011B244.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80108B04.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80108484.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80114400.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_NazoNoTamago_HeldThrown.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_BikuriHako_Fly.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_BikuriHako.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_PetitMonster_HeldThrown.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_PetitMonster.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_8010A384.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_BossGaraga_HeldThrown.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/fn_80107C74.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Kumo_HeldThrown.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_Kumo.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_ItemFuuinMisile_HeldThrown.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_ItemFuuinMisile.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Pooka_HeldThrown.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_Pooka.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_NazoNoTamago.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_PrincessBird_HeldThrown.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_HigeMissile.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_Tick_OjamaFrame.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_Kamen.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_TibikkoGusuri.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/fn_8011AD98.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/fn_8012491C.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ChallengeGoalCamera_dtor.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ChallengeGoalCamera_Update.c"),
            Object(Matching, "game/ChallengeGoalCamera_Init.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SuikaBallObj_Init.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ChallengeDemoShell.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,auto", "-rostr"]),
            Object(Matching, "game/ChallengeDemoObj.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,auto", "-rostr"]),
            Object(Matching, "game/ChallengeDemoTornado.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/ChallengeDemoUra.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,noauto", "-rostr"]),
            Object(Matching, "game/ChallengeDemo_Create.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/dtor_8012A5AC.c"),
            Object(Matching, "game/KartPreview_Draw.c"),
            Object(Matching, "game/KartPreview_dtor.c"),
            Object(Matching, "game/KartPreviewAnim.c"),
            Object(Matching, "game/KartPreview_StartPose.c"),
            Object(Matching, "game/KartPreview_Clear.c"),
            Object(Matching, "game/SpriteHandle.cpp", mw_version="GC/2.6", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-sym on"]),
            Object(Matching, "game/clCSSceneAttract.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSResultChallenge.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSResultGP.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/RaceHudResultTA.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSSceneAccolade.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,noauto", "-rostr"]),
            Object(Matching, "game/SceneLists.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/fn_80157DE0.cpp", extab_padding=b"\x02\x55", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSSceneCardBrowse.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/clCSPartsTARanking.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/clCSPartsWindowArrow.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"], mw_version="GC/2.6"),
            Object(Matching, "game/CourseObjects_801375D8.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/1.3"),
            Object(Matching, "game/CourseObjects_80138CE4.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/NokoNoko_801287F8.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/KartPreview_Update.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/KartPreview_ctor.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CGameCoin_8012BF5C.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/SuikaBall_801313D0.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,noauto", "-rostr"]),
            Object(Matching, "game/CoinSystem_TimedUpdate.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CoinSystem_Shutdown.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_Kumo_FollowKart.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Item_Tick_SuperStar.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Item_Pump_MountedAimFire.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Item_GunyaGummi_BounceInPlace.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Item_GunyaGummi_Held.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Item_NezumiBakudan_CircleOnGround.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/Item_NiseMarioCoin_FloatSine.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/fn_801193F4.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/SuikaBallObj_UpdatePhysics.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/clCGameDemoKP.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,noauto", "-rostr"]),
        ],
    },
    {
        # .text 0x801A9D58..0x801FC1E0 (Voice / clFlow / AI / KartPhysics / KartController).
        "lib": "game_ai",
        "mw_version": "GC/1.3.2",
        "cflags": [*cflags_base, "-Cpp_exceptions on"],
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/EnemyItemTable.c"),
            Object(Matching, "game/EnemyItemTable_Release.c"),
            Object(Matching, "game/EnemyItemTable_Get.c"),
            Object(Matching, "game/fn_801DB928.c"),
            Object(Matching, "game/fn_801DB95C.c"),
            Object(Matching, "game/PathFollower_GetWaypointAhead.c"),
            Object(Matching, "game/PathFollowerCooldown.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], mw_version="GC/2.6"),
            Object(Matching, "game/PathFollower_ReleaseGlobalAlloc.c"),
            Object(Matching, "game/fn_801DC630.c"),
            Object(Matching, "game/fn_801DC664.c"),
            Object(Matching, "game/AIItemSlot.c"),
            Object(Matching, "game/AIItemSlot_SetPosition.c"),
            Object(Matching, "game/PathRule.c"),
            Object(Matching, "game/GroupBonusRule.c"),
            Object(Matching, "game/fn_801DD8E4.c"),
            Object(Matching, "game/fn_801DDA8C.c"),
            Object(Matching, "game/fn_801DE7B0.c"),
            Object(Matching, "game/fn_801DE7DC.c"),
            Object(Matching, "game/fn_801DE810.c"),
            Object(Matching, "game/clLiveTest.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clFlowEntry.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clFlashViewer.cpp", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"], extab_padding=b""),
            Object(Matching, "game/PlayerData_FromLegacyCard.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PlayerData_ResolveUnlockedIdByIndex.c"),
            Object(Matching, "game/clPlaneHitManager.cpp", mw_version="GC/2.6", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on"]),
            Object(Matching, "game/PlayerData_RecordCupClear.c", mw_version="GC/2.6", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/PlayerData_RefreshAllCupsComplete.c"),
            Object(Matching, "game/PlayerProgress_MarkCourseVisited.c", mw_version="GC/2.6"),
            Object(Matching, "game/PlayerProgress_MarkCourseCompleted.c", mw_version="GC/2.6"),
            Object(Matching, "game/PlayerData_SetMissGp.c"),
            Object(Matching, "game/PlayerData_RecordRoundClear.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.5"),
            Object(Matching, "game/PlayerData_Construct.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/PlayerData_Reset.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PlayerData_HasItem.c", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/KartInfoPanel_Draw.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/FKDrawView_SetAlpha.c"),
            Object(Matching, "game/FKDrawView_SetLayer.c"),
            Object(Matching, "game/CourseUiTables.c"),
            Object(Matching, "game/FlowPanel_SetText.c"),
            Object(Matching, "game/FlowPanel_SetPos.cpp"),
            Object(Matching, "game/FlowPanel_Open.cpp", mw_version="GC/2.6", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/FlowPanel_SetLayer.c"),
            Object(Matching, "game/FlowPanel_Destroy.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/LampTester_Update.cpp", extab_padding=b""),
            Object(Matching, "game/clAdjustment.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/StatusOutput_Update.c"),
            Object(Matching, "game/PcbLink_Destroy.c"),
            Object(Matching, "game/PcbLink_GetInstance.cpp", extab_padding=b""),
            Object(Matching, "game/DisplayContext_Flush.c"),
            Object(Matching, "game/TextRenderer_DrawEntry.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/PathFollower_Init.cpp", extab_padding=b""),
            Object(Matching, "game/PathFollower_Update.cpp", extab_padding=b""),
            Object(Matching, "game/DisplayContext_Dtor.c"),
            Object(Matching, "game/DisplayContext_Init.c"),
            Object(Matching, "game/PathData_GetByContext.c"),
            Object(Matching, "game/clEnemyParam4Player_Release.c"),
            Object(Matching, "game/clEnemyParam4Player_Get.cpp", extab_padding=b""),
            Object(Matching, "game/clEnemyParam_Release.c"),
            Object(Matching, "game/clEnemyThink.cpp", mw_version="GC/2.6", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on"]),
            Object(Matching, "game/dtor_801DC460.cpp", extab_padding=b"\x00\x00"),
            Object(Matching, "game/NamCamTexture_ctor.c"),
            Object(Matching, "game/TextRenderer_GetInstance.c"),
            Object(Matching, "game/TexMgr_SetAlign.c"),
            Object(Matching, "game/TexMgr_SetTextureW.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TexMgr_SetTexture.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TextDraw_ReleaseLargeGlyphs.cpp", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TextDraw_ReleaseNormalGlyphs.cpp", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TexMgr_SetAngle.c"),
            Object(Matching, "game/CupRoundTable_GetInstance.c"),
            Object(Matching, "game/clFlowTitle_PollEntry.cpp"),
            Object(Matching, "game/clFlowTitle.cpp", extab_padding=b"", extra_cflags=["-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/fn_801DA700.c"),
            Object(Matching, "game/fn_801C3108.c"),
            Object(Matching, "game/CupRoundTable_Destroy.c"),
            Object(Matching, "game/HeapBuffer_Destroy.c"),
            Object(Matching, "game/CollisionFile_Load.cpp", mw_version="GC/1.3", extab_padding=b""),
            Object(Matching, "game/clMnCardT0.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/clMnCardT00.cpp", extab_padding=b"", extra_cflags=["-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clFlowChara.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/clFlowCourse.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr", "-inline deferred", "-RTTI on", "-sym on"], mw_version="GC/2.6"),
            Object(Matching, "game/clSpriteViewer.cpp", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"], extab_padding=b""),
            Object(Matching, "game/fn_801DC774.c"),
            Object(Matching, "game/clEnemyParam4Player.c"),
            Object(Matching, "game/G2DLoad.cpp", extab_padding=b"", extra_cflags=["-rostr","-RTTI on","-Cpp_exceptions on","-use_lmw_stmw on","-inline deferred"], mw_version="GC/2.6"),
            Object(Matching, "game/TextRenderer_Draw.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clFlowBtPlease.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-i include/libc", "-sym on"]),
            Object(Matching, "game/AI_CalcLapSpeedBonus.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CupTile_StateChange.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/GXSavedState_Restore.c"),
            Object(Matching, "game/PathFollower_dtor.cpp", extab_padding=b""),
            Object(Matching, "game/clEnemyRunInterface.cpp", mw_version="GC/2.6", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/clTPLLoad.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/ModelBank_GetInstance.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemModelSet_GetInstance.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ModelBank_Destroy.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/PathFollower_GetWaypointIndex.c", mw_version="GC/2.6"),
            Object(Matching, "game/clEnemyItemDegu.cpp", extab_padding=b"", extra_cflags=["-RTTI on", "-inline deferred,noauto", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/PlayerData_GrantSpecialItems.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/GroupBonusRule_Find.c"),
            Object(Matching, "game/clFlowFigure.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/LateralOffset_GetMagnitude.c"),
            Object(Matching, "game/AI_GetHitCooldown.c"),
            Object(Matching, "game/AI_CalcDistanceSpeedBonus.c"),
            Object(Matching, "game/PathRule_FindNext.c"),
            Object(Matching, "game/AI_CheckItemSuppression.c"),
            Object(Matching, "game/AI_RollItemUseProbability.c"),
            Object(Matching, "game/PathVariant_Select.c"),
            Object(Matching, "game/RivalAvoidance_CalcPattern.c"),
            Object(Matching, "game/fn_801DD934.c"),
            Object(Matching, "game/clEnemyParam_FillItemListIds.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/fn_801DD1B0.c"),
            Object(Matching, "game/AI_CheckTargetInRange.c"),
            Object(Matching, "game/AI_GetItemList.c"),
            Object(Matching, "game/PlayerData_CupRank.c"),
            Object(Matching, "game/PlayerData_AllCupsCleared3rd.c", mw_version="GC/1.2.5n"),
            Object(Matching, "game/card_unpack.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/PlayerData_ReadCardVersion.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PlayerData_LoadFromCard.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/card_pack.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/PlayerData_GrantItem.c"),
            Object(Matching, "game/GetCoinMilage.c"),
            Object(Matching, "game/GlyphLookup.c"),
            Object(Matching, "game/ThinkBoxCreate.cpp", extab_padding=b"", extra_cflags=["-sym on", "-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/CardCharTable.c"),
            Object(Matching, "game/CardCharLookup.c", mw_version="GC/2.6"),
            Object(Matching, "game/CardCharLookup_tail.c"),
            Object(Matching, "game/fn_80245704.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/2.6"),
            Object(Matching, "game/clMslDisp.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/fn_801F6574.c"),
            Object(Matching, "game/clNameDisp.cpp", mw_version="GC/2.6", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/clRecDisp.cpp", mw_version="GC/2.6", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on"]),
            Object(Matching, "game/RaceDigitListInsert.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/RaceDigitListInit.cpp"),
            Object(Matching, "game/RaceDigitListErase.cpp", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/2.6"),
            Object(Matching, "game/HudResultFlow.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,noauto", "-rostr"]),
            Object(Matching, "game/HudAlternate.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,noauto", "-rostr"]),
            Object(Matching, "game/RaceFloatListInsert.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/RaceDigitPositions.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/RaceHudTransition.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/HudFlow.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/RaceHudDraw.cpp", extab_padding=b"\xC6\x02\xC6\x02", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,noauto", "-rostr"]),
            Object(Matching, "game/DisplayBuffersReset.c", extra_cflags=["-lang=c++"]),
            Object(Matching, "game/OverlayViewSetup.cpp"),
            Object(Matching, "game/clEzMenu.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-sym on"], mw_version="GC/2.6"),
            MslObject(Matching, "game/NamCamFlow.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/clEzTop.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on"]),
            Object(Matching, "game/CardSlotFlag.cpp"),
            Object(Matching, "game/LapDispControls.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/RankDispControls_tail.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/TexMgr_ApplyAlign.c"),
            Object(Matching, "game/FlowPanel_Draw.cpp", extab_padding=b""),
            Object(Matching, "game/FlowPanelUpdate.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/FlowPanelCtor.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/DrawText.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/FlowPanel_Close.cpp", extab_padding=b""),
            Object(Matching, "game/AttractJoinInput.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clFlowEntry_Poll.cpp"),
            Object(Matching, "game/clFlowClass_TickConfirm.cpp", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/clFlowClass.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/KartInfoPanel.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/ItemModelSet_Destroy.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/clFlowTaPlease.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            MslObject(Matching, "game/clFlowGpPlease.cpp", extab_padding=b"", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,noauto", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/ItemInfoPanel_SetItem.c"),
            MslObject(Matching, "game/clEnemyHitPosture.cpp", extab_padding=b"\x02\x55" * 40, extra_cflags=["-use_lmw_stmw on", "-rostr", "-RTTI on", "-inline deferred", "-sym on", *cflags_msl_cpp], mw_version="GC/2.6"),
            MslObject(Matching, "game/clFlowCard.cpp", extab_padding=b"\xC7\x02" * 6, extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto", *cflags_msl_cpp], mw_version="GC/2.6"),
        ],
    },
    {
        "lib": "game_g4",
        "mw_version": "GC/1.3.2",
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/clCSSceneCourceAdj.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,noauto", "-rostr"]),
            Object(Matching, "game/clCSSceneEnding_Draw.cpp"),
            Object(Matching, "game/clCSSceneEnding_Update.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clCSSceneNextRace.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/PtrVector_ConstructFill.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"], mw_version="GC/2.5"),
            Object(Matching, "game/clCSPartsPlayDemo.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/clCSScenePlayDemo.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline noauto", "-use_lmw_stmw on"]),
            Object(Matching, "game/clCSSceneCardBrowse_Create.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clCSSceneTest.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/Sound_80167310.cpp"),
            Object(Matching, "game/Sound_801674AC.cpp"),
            Object(Matching, "game/Rumble.cpp"),
            Object(Matching, "game/mapeffect/PointListConstruct.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/RumbleUpdate.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/RumbleShutdown.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CourseMarker.cpp", extab_padding=b"\x00\x00", extra_cflags=["-sym on", "-inline deferred", "-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/clDKFallSound.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/mapeffect/clDKOstrich.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/mapeffect/Cave16ACtor.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred"]),
            Object(Matching, "game/SceneFog.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapeffect/WeatherSystem_Update.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "sound/SoundMgr_Front.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "sound/SoundMgr_Weather.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "sound/SoundMgr_PointSetMgr.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "sound/SoundMgr_PointSetNew.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemBox_8016CC04.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", "-use_lmw_stmw on"]),
            Object(Matching, "game/clKPCandle.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/mapeffect/clKPChara.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/Scene_8016EACC.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/DebrisBurst.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/mapeffect/EffectFA_Draw.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/mapeffect/EffectFA_Update.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapeffect/EffectFA_Ctor.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clKPSekizou.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clKPThunder.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clKPTrap.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,auto"]),
            Object(Matching, "game/LensFlare.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/LavaSplash.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/HomingMarker.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/HomingMarkerUpdate.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/HomingTarget_Update.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/HomingTargetRef_Draw.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/FloatClampWrap.cpp"),
            Object(Matching, "game/ZoneVisibilityUpdate.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/mapobject/DistanceSwitchUpdate.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ZoneVisibility.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ShadowTreeFree.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ShadowTreeClone.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ShadowCaster.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapeffect/mapeffect.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-sym on"]),
            Object(Matching, "game/mapobject/DistanceSwitchList_Destroy.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapobject/fn_8017A68C.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/mapobject/fn_8017AA80.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapobject/fn_8017AB28.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapobject/fn_8017AC54.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapobject/fn_8017ACBC.c"),
            Object(Matching, "game/mapobject/fn_8017ACF4.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapobject/clModelGroup_Dtor.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/mapobject/fn_8017B1C0.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapobject/clModelGroup_Append.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapobject/clModelGroup_Ctor.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/mapobject/clModelM_Ctor.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapobject/clModelM_Update.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapobject/clModelM_Draw.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapobject/clModelPR_Draw.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapobject/clModelP_Draw.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapobject/clMiyazaki.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,auto", "-use_lmw_stmw on", "-i include/libc", "-rostr"]),
            Object(Matching, "game/miyazakiconsole/DbgMenu_Draw.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/miyazakiconsole/DbgConsole_Flush.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/DbgConsole_Clear.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/DbgConsole_Free.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/DbgConsole_Init.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/MenuItem_Dtor.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/Menu_Clear.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/DbgMenu_AddItem.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/Menu_Dtor.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/DbgMenu_OpenPopup.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/DbgMenu_DeleteChildren.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/miyazakiconsole/DbgMenu_Update.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/DbgMenu_CloseAll.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/DbgMenu_Push.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/curveutil/Curve_QuadBezier.c"),
            Object(Matching, "game/curveutil/Curve_SinArcPoint.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mobjclass/AdjustColorMObj_SetupTev.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mobjclass/AdjustColorMObj_Load.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mobjclass/AdjustColorMObj_InitClass.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/DbgMenu_ReadInput.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/DbgMenu_Pop.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/debugdraw/DebugDraw_ScreenFill.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/debugdraw/DebugDraw_Quad.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/debugdraw/DebugDraw_Line.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/debugdraw/DebugDraw_Point.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mobjclass/JObjTree_SetAdjustColorAlpha.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/mobjclass/MObjDefaultClass_Restore.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mobjclass/MObjDefaultClass_Override.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mobjclass/fn_80182644.c"),
            Object(Matching, "game/mobjclass/MObjBuffer.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/mobjclass/TObjTranslate.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mobjclass/DObjsTranslate.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mobjclass/JObjTree_TranslateTObjs.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/dlistutil/DList_SetSequentialIndices.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/dlistutil/DList_SetIndices.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/dlistutil/DList_GetIndices.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/dlistutil/DList_CountVertices.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/dlistutil/DList_GetWorldFaces.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/dlistutil/DList_GetWorldQuad.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/dlistutil/DList_SetupVtxLayout.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/dlistutil/fn_80184928.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/dlistutil/DList_GetWorldQuads.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/dlistutil/JObjTree_GetBounds.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/dlistutil/DObj_GetBoundingSphere.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/dlistutil/DObj_ExtendBounds.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/dlistutil/DList_CountFaces.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakishare/LUT_CosineDeg.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objview/clMRAirShip.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/objview/clMRLightHouse.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/objview/clMRPukupuku.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-use_lmw_stmw on"]),
            Object(Matching, "game/nokonoko/NokoNoko_Shutdown.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/nokonoko/BBox_HideAll.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/nokonoko/BBox_FreeEntries.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/bbox/BBox_Insert.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/bbox/BBox_Clear.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/bbox/BBox_SetBounds.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/bbox/BBox_Ctor.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/bbox/ShadowSet_Ctor.c"),
            Object(Matching, "game/bbox/clPacnflower.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/bitread/TaPassword_GetDir.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/bitread/TaPassword_GetType.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/bitread/TaPassword_GetStage.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/bitread/TaPassword_GetClass.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/bitread/TaPassword_GetRecord.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/bitread/TaPassword_GetName.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/bitread/TaPassword_GetChara.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Float_Abs.c"),
            Object(Matching, "game/misc3d/fn_8018D64C.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objview/fn_8018D6F0.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objview/fn_8018D7CC.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objview/fn_8018D82C.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/objview/clRBBubble.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/objview/clRBShootingStar.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/zprobe/dtor_8018F088.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/zprobe/ZProbe_Register.c"),
            Object(Matching, "game/zprobe/ZProbe_SampleAll.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objview/clRipple.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/objtable/ZoneTable_FindContaining.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objtable/fn_80190660.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objtable/fn_80190720.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/clStream_setVolume.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/clStream_IsPlaying.c"),
            Object(Matching, "game/clsound/clStream_StopAll.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/clStream_stop.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/clStream_fade.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/ClSound_Update3DVoice.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/ClSound_PlayBgmStream.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clsound/ClSound_UpdateVoices.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clsound/ClSound_SetAttractMode.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/clSound_setAttractVolume.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/ClSound_SetGameVolume.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/clSound_setSystemVolume.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/ClSound_InitSoundSystem.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clstream/ClStream_UpdateAll.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clsound/ClSound_DrawDebugEvents.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/ClSound_Update.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clstream/SoundHeap_Free.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clstream/SoundHeap_Alloc.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clstream/ClampU8.c"),
            Object(Matching, "game/clstream/ClStream_FillCallback.c"),
            Object(Matching, "game/clstream/ClStream_IsActive.c"),
            Object(Matching, "game/clstream/ClStream_SetVolume.c"),
            Object(Matching, "game/clstream/ClStream_SetAttractMode.c"),
            Object(Matching, "game/clstream/ClStream_SetBus1Volume.c"),
            Object(Matching, "game/clstream/ClStream_SetBus0Volume.c"),
            Object(Matching, "game/clstream/ClStream_SetAttractVolume.c"),
            Object(Matching, "game/clstream/ClStream_SetGameVolume.c"),
            Object(Matching, "game/clstream/ClStream_Shutdown.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objview/fn_80198F84.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objview/Item_Tick_MameBlock.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objview/clWCSnow.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/objview/clWCYukinko.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/objview/fn_80198ABC.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/kartmove/KartMovement_SetReverse.c"),
            Object(Matching, "game/kartmove/KartMovement_CalcMaxSpeed.c"),
            Object(Matching, "game/kartmove/KartMovement_RotateByYaw.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/kartmove/fn_8019ADF4.c", extab_padding=b"", mw_version="GC/2.7"),
            Object(Matching, "game/kartmove/KartMovement_CalcCurrentSpeed.c", mw_version="GC/2.7"),
            Object(Matching, "game/kartmove/KartMovement_CalcSpeedWithCoinBonus.c", mw_version="GC/2.7"),
            Object(Matching, "game/kartmove/KartMovement_GetWheelDrop.c"),
            Object(Matching, "game/kartmove/KartMovement_SetTravelProgress.c"),
            Object(Matching, "game/kartmove/KartMovement_UpdateSuspension.c"),
            Object(Matching, "game/kartmove/KartMovement_PhysicsStep.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/kartmove/KartMovement_ApplyYaw.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/kartmove/fn_8019A9BC.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/kartmove/KartMovement_UpdateGroundContact.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/sprite/SpriteAnim_SampleTree.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/sprite/SpriteAnim_DrawFrames.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/sprite/SpriteAnim_GetName.c"),
            Object(Matching, "game/sprite/SpriteAnim_IsPlaying.c"),
            Object(Matching, "game/sprite/SpriteAnim_GetLength.c"),
            Object(Matching, "game/sprite/SpriteAnim_GetTime.c"),
            Object(Matching, "game/sprite/SpriteAnim_SeekEnd.c"),
            Object(Matching, "game/sprite/Sprite_SetAnimTime.c"),
            Object(Matching, "game/sprite/SpriteAnim_IsLooping.c"),
            Object(Matching, "game/sprite/SpriteAnim_SetFlag.c"),
            Object(Matching, "game/sprite/SpriteAnim_Sample.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SpriteAnim_Draw.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SpriteAnim_IsPlaying2.c"),
            Object(Matching, "game/sprite/Sprite_AdvanceAnim.c"),
            Object(Matching, "game/sprite/SpriteAnim_FindParam.c"),
            Object(Matching, "game/sprite/Sprite_SetAnimParam.c"),
            Object(Matching, "game/sprite/SpriteAnim_Release.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SpriteAnim_Preload.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SpriteAnim_Load.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SpriteSystem_End.c"),
            Object(Matching, "game/sprite/SpriteSystem_Begin.c"),
            Object(Matching, "game/sprite/SprFile_Relocate.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SprSlot_Commit.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SprSlot_SetColorOffset.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SprSlot_SetColor.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SprSlot_SetUV.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SprSlot_SetScale.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SprSlot_SetPos.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SprSlot_ClearAll.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SpriteAnimData_Free.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SpriteAnimData_Preload.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SpriteAnimData_Load.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SpriteSystem_ReleaseResources.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SprMgr_global.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Backup_IsCardRwAvailable.c"),
            Object(Matching, "game/misc3d/Backup_GetRegion.c"),
            Object(Matching, "game/objview/DObjGetNext.c"),
            Object(Matching, "game/objview/DObjGetMObj.c"),
            Object(Matching, "game/bitread/TaPassword_ClearSavedText.c"),
            Object(Matching, "game/bitread/TaPassword_GetSavedText.c"),
            Object(Matching, "game/bitread/TaPassword_GetText.c"),
            Object(Matching, "game/bitread/TaPassword_Build.c"),
            Object(Matching, "game/objview/clPCGrass.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/objview/clPCFruit.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clstream/ClStream_FadeOut.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/ClSound_Shutdown.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clstream/ClStream_Stop.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clstream/ClStream_PlayStereo.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clstream/ClStream_Init.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clstream/ClStream_PlayMono.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/objview/clWater.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/misc3d/Draw2D_Sprite.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_SpriteAlpha.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/2.0"),
            Object(Matching, "game/misc3d/Draw2D_WTextF1Alpha.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/fn_801678FC.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_WTextF0Alpha.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_TextF1Alpha.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_TextF0Alpha.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_TextF1ScaledAlpha.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_TextF1ScaledRGBA.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_TextF1RGBA.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_TextF0RGBA.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_SpriteRGBA.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_SpriteScaledRGBA.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_SpriteScaledAlpha.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/2.0"),
            Object(Matching, "game/misc3d/Draw2D_SpriteScaledRotAlpha.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"], mw_version="GC/2.0"),
            Object(Matching, "game/misc3d/Draw2D_TimeRGBA.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/misc3d/Draw2D_SpriteRotated.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_SpriteScaled.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_TextF1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_TextF0.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_TextF1Scaled.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_WTextF1.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Draw2D_WTextF0.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objview/clWCBlossom.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/kartmove/KartMovement_SetMatrix.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/kartmove/KartMovement_SetRotation.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/kartmove/KartMovement_TryJump.c"),
            Object(Matching, "game/kartmove/KartMovement_SyncPrevMatrices.c"),
            Object(Matching, "game/sprite/SprSlot_Create.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/sprite/Sprite_SetupAnim.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/Sprite_InitWithAnim.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SpriteAnim_Create.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/Sprite_CreateWithParams.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/sprite/SprFile_RelocateNodes.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/mapeffect/PointList_FindWithinRadiusXZ.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapeffect/MapEffectFA_Dtor.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/mapobject/HSD_DObjGetNext.c"),
            Object(Matching, "game/mapobject/clModel_ListAppend.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objview/clRBSatellite.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/mapeffect/WeatherSystem_Command.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapeffect/WeatherSystem_Init.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Time_GetClockDigit.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objtable/fn_801903D0.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objview/clSea.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"], mw_version="GC/2.6"),
            Object(Matching, "game/objview/dtor_8018A0A8.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clstream/ClStream_FillChunk.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/resultscene/resultscene.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-RTTI on", "-inline deferred", "-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/resultscene/resultscene_init.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/resultscene/resultscene_nm1.cpp", extab_padding=b"\xc7\x02" * 2, extra_cflags=["-rostr", "-RTTI on", "-inline deferred,noauto", "-Cpp_exceptions on", "-use_lmw_stmw on"], mw_version="GC/2.6"),
            Object(Matching, "game/kartmove/carobject.cpp", mw_version="GC/2.6", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/voice/RaceVoice.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/kartmove/DebugOverlay_KartPhysics.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-str reuse,readonly"]),
            Object(Matching, "game/kartmove/KartMovement_CollisionUpdate.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/kartmove/KartMovement_OrientFromCorners.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/bitread/TaPassword_Clear.c"),
            Object(Matching, "game/bbox/BBox_EnsureChild.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/DbgConsole_Printf.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/miyazakiconsole/DbgMenu_DrawAll.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            # g4-end
        ],
    },
    {
        "lib": "resource",
        "mw_version": "GC/1.3.2",
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "resource/ResourceLoading.c"),
        ],
    },
    {
        "lib": "util",
        "mw_version": "GC/1.3.2",
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "util/bitpack_read.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "util/bitpack.c", extab_padding=b"\x00\x00"),
        ],
    },
    {
        "lib": "sound",
        "mw_version": "GC/1.3.2",
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "sound/ISESlot.c"),
            Object(Matching, "sound/ISESlot_StopEffect.c"),
            Object(Matching, "sound/SoundMgr_PlaySE.c"),
            Object(Matching, "sound/SoundCtrl_SetVolume.c"),
            Object(Matching, "sound/MediaBoard_PollCompletion.c"),
            Object(Matching, "sound/SoundChannels.c"),
            Object(Matching, "sound/SoundObj_PlaySE_Direct.c"),
        ],
    },
    SdkLib(
        "dolphin_base",
        [
            Object(Matching, "dolphin/base/PPCArch.c"),
        ],
    ),
    SdkLib(
        "dolphin_db",
        [
            Object(Matching, "dolphin/db/db.c"),
        ],
    ),
    SdkLib(
        "dolphin_os",
        [
            Object(Matching, "dolphin/os/OS.c"),
            Object(Matching, "dolphin/os/OSAlarm.c"),
            Object(Matching, "dolphin/os/OSArena.c"),
            Object(Matching, "dolphin/os/OSAudioSystem.c"),
            Object(Matching, "dolphin/os/OSCache.c"),
            Object(Matching, "dolphin/os/OSContext.c"),
            Object(Matching, "dolphin/os/OSError.c"),
            Object(Matching, "dolphin/os/OSExec.c"),
            Object(Matching, "dolphin/os/OSFont.c"),
            Object(Matching, "dolphin/os/OSInterrupt.c"),
            Object(Matching, "dolphin/os/OSLink.c"),
            Object(Matching, "dolphin/os/OSMessage.c"),
            Object(Matching, "dolphin/os/OSMemory.c"),
            Object(Matching, "dolphin/os/OSMutex.c"),
            Object(Matching, "dolphin/os/OSReboot.c"),
            Object(Matching, "dolphin/os/OSReset.c"),
            Object(Matching, "dolphin/os/OSResetSW.c"),
            Object(Matching, "dolphin/os/OSRtc.c"),
            Object(Matching, "dolphin/os/OSSemaphore.c"),
            Object(Matching, "dolphin/os/OSSync.c"),
            Object(Matching, "dolphin/os/OSThread.c"),
            Object(Matching, "dolphin/os/OSTime.c"),
        ],
        revision=1,
    ),
    SdkLib(
        "dolphin_mtx",
        [
            Object(Matching, "dolphin/mtx/mtx.c"),
            Object(Matching, "dolphin/mtx/mtxvec.c"),
            Object(Matching, "dolphin/mtx/mtx44.c"),
            Object(Matching, "dolphin/mtx/vec.c"),
            Object(Matching, "dolphin/mtx/quat.c"),
        ],
        extra_cflags=["-char signed"],
    ),
    SdkLib(
        "dolphin_vi",
        [
            Object(Matching, "dolphin/vi/vi.c"),
        ],
    ),
    SdkLib(
        "dolphin_demo",
        [
            Object(Matching, "dolphin/demo/DEMOPuts.c"),
        ],
        extra_cflags=["-char signed"],
    ),
    SdkLib(
        "dolphin_pad",
        [
            Object(Matching, "dolphin/pad/Pad.c"),
        ],
    ),
    SdkLib(
        "dolphin_ai",
        [
            Object(Matching, "dolphin/ai/ai.c"),
        ],
    ),
    SdkLib(
        "dolphin_ar",
        [
            Object(Matching, "dolphin/ar/ar.c"),
            Object(Matching, "dolphin/ar/arq.c"),
        ],
    ),
    SdkLib(
        "dolphin_dsp",
        [
            Object(Matching, "dolphin/dsp/dsp.c"),
            Object(Matching, "dolphin/dsp/dsp_debug.c"),
            Object(Matching, "dolphin/dsp/dsp_task.c"),
        ],
    ),
    SdkLib(
        "dolphin_si",
        [
            Object(Matching, "dolphin/si/SIBios.c"),
            Object(Matching, "dolphin/si/SISamplingRate.c"),
        ],
    ),
    SdkLib(
        "dolphin_dvd",
        [
            Object(Matching, "dolphin/dvd/dvdlow.c"),
            Object(Matching, "dolphin/dvd/dvdfs.c"),
            Object(Matching, "dolphin/dvd/dvd.c"),
            Object(Matching, "dolphin/dvd/dvdqueue.c"),
            Object(Matching, "dolphin/dvd/dvderror.c"),
            Object(Matching, "dolphin/dvd/dvdidutils.c"),
            Object(Matching, "dolphin/dvd/dvdFatal.c"),
            Object(Matching, "dolphin/dvd/fstload.c"),
        ],
        extra_cflags=["-char signed"],
    ),
    {
        # Old THP video decoder (custom THPFileInfo layout, predates the
        # dolsdk2004 THPDec.c); built with the base flags and GC/1.2.5.
        "lib": "thp",
        "mw_version": "GC/1.2.5",
        "cflags": [*cflags_base, "-fp_contract off"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "thp/THPDec.c"),
        ],
    },
    SdkLib(
        "dolphin_exi",
        [
            Object(Matching, "dolphin/exi/EXIBios.c", extra_cflags=["-schedule off"]),
            Object(Matching, "dolphin/exi/EXIUart.c"),
        ],
    ),
    SdkLib(
        "dolphin_gx",
        [
            Object(Matching, "dolphin/gx/GXInit.c"),
            Object(Matching, "dolphin/gx/GXFifo.c"),
            Object(Matching, "dolphin/gx/GXAttr.c"),
            Object(Matching, "dolphin/gx/GXMisc.c"),
            Object(Matching, "dolphin/gx/GXGeometry.c"),
            Object(Matching, "dolphin/gx/GXFrameBuf.c"),
            Object(Matching, "dolphin/gx/GXLight.c"),
            Object(Matching, "dolphin/gx/GXTexture.c"),
            Object(Matching, "dolphin/gx/GXBump.c"),
            Object(Matching, "dolphin/gx/GXTev.c"),
            Object(Matching, "dolphin/gx/GXPixel.c"),
            Object(Matching, "dolphin/gx/GXDisplayList.c"),
            Object(Matching, "dolphin/gx/GXTransform.c"),
            Object(Matching, "dolphin/gx/GXPerf.c"),
        ],
        revision=0,
    ),
    {
        "lib": "MSL_C",
        "mw_version": "GC/2.7",
        "cflags": cflags_msl,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "MSL_C/string.c"),
            Object(Matching, "MSL_C/GCN_mem_alloc.c", extra_cflags=["-str nopool"]),
            Object(Matching, "MSL_C/abort_exit.c"),
            Object(Matching, "MSL_C/ansi_fp.c"),
            Object(Matching, "MSL_C/arith.c"),
            Object(Matching, "MSL_C/critical_regions.gamecube.c"),
            Object(Matching, "MSL_C/ctype.c"),
            Object(Matching, "MSL_C/mem.c"),
            Object(Matching, "MSL_C/mem_funcs.c"),
            Object(Matching, "MSL_C/printf.c"),
            Object(Matching, "MSL_C/rand.c"),
            Object(Matching, "MSL_C/scanf.c"),
            Object(Matching, "MSL_C/signal.c"),
            Object(Matching, "MSL_C/strtoul.c"),
            Object(Matching, "MSL_C/float.c"),
            Object(Matching, "MSL_C/math/e_acos.c"),
            Object(Matching, "MSL_C/math/e_asin.c"),
            Object(Matching, "MSL_C/math/e_atan2.c"),
            Object(Matching, "MSL_C/math/e_exp.c"),
            Object(Matching, "MSL_C/math/e_fmod.c"),
            Object(Matching, "MSL_C/math/e_log.c"),
            Object(Matching, "MSL_C/math/e_pow.c"),
            Object(Matching, "MSL_C/math/e_rem_pio2.c"),
            Object(Matching, "MSL_C/math/k_cos.c"),
            Object(Matching, "MSL_C/math/k_rem_pio2.c"),
            Object(Matching, "MSL_C/math/k_sin.c"),
            Object(Matching, "MSL_C/math/k_tan.c"),
            Object(Matching, "MSL_C/math/s_atan.c"),
            Object(Matching, "MSL_C/math/s_copysign.c"),
            Object(Matching, "MSL_C/math/s_cos.c"),
            Object(Matching, "MSL_C/math/s_floor.c"),
            Object(Matching, "MSL_C/math/s_frexp.c"),
            Object(Matching, "MSL_C/math/s_ldexp.c"),
            Object(Matching, "MSL_C/math/s_modf.c"),
            Object(Matching, "MSL_C/math/s_sin.c"),
            Object(Matching, "MSL_C/math/s_tan.c"),
            Object(Matching, "MSL_C/math/w_acos.c"),
            Object(Matching, "MSL_C/math/w_asin.c"),
            Object(Matching, "MSL_C/math/w_atan2.c"),
            Object(Matching, "MSL_C/math/w_exp.c"),
            Object(Matching, "MSL_C/math/w_fmod.c"),
            Object(Matching, "MSL_C/math/w_log.c"),
            Object(Matching, "MSL_C/math/w_pow.c"),
            Object(Matching, "MSL_C/math_ppc.c"),
            Object(Matching, "MSL_C/mbstring.c"),
            Object(Matching, "MSL_C/alloc.c"),
            Object(Matching, "MSL_C/wmem.c"),
            Object(Matching, "MSL_C/wctype.c"),
            Object(Matching, "MSL_C/wprintf.c"),
            Object(Matching, "MSL_C/wstring.c"),
        ],
    },
    DolphinLib(
        "dolphin_stubs",
        [
            Object(Matching, "dolphin/amcstubs/AmcExi2Stubs.c"),
            Object(Matching, "dolphin/odenotstub/odenotstub.c"),
            Object(Matching, "dolphin/odemustubs/odemustubs.c"),
        ],
    ),
    {
        # zeldaret/tp's odemuexi2; this build used -inline deferred (reverse function order)
        "lib": "odemuexi2",
        "mw_version": "GC/1.2.5n",
        "cflags": [
            *cflags_base,
            "-use_lmw_stmw on",
            "-str reuse,pool,readonly",
            "-common off",
            "-inline deferred",
            "-i include/libc",
        ],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "odemuexi2/DebuggerDriver.c"),
        ],
    },
    {
        # Triforce JVS/AM libraries (no reference source); built -O2
        "lib": "triforce",
        "mw_version": "GC/1.2.5n",
        "cflags": [*cflags_dolphin, "-DSDK_REVISION=2", "-O2"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "triforce/jvsio.c"),
            Object(Matching, "triforce/dvdlow_data.c", extra_cflags=["-O4,p", "-inline noauto"]),
            Object(Matching, "triforce/dvdlow.c", extra_cflags=["-O4,p", "-inline noauto"]),
            Object(Matching, "triforce/dvdlow_nm1.c", extra_cflags=["-O4,p", "-inline noauto"]),
            Object(Matching, "triforce/jvsio_access.c"),
            Object(Matching, "triforce/dikey.c", extra_cflags=["-O4,p", "-inline noauto"]),
            Object(Matching, "triforce/random.c", extra_cflags=["-O4,p", "-inline noauto"]),
            Object(Matching, "triforce/random_nm1.c", extra_cflags=["-O4,p", "-inline noauto"]),
            Object(Matching, "triforce/dvdcmd.c", extra_cflags=["-O4,p", "-inline noauto"]),
        ],
    },
    {
        # Triforce AM baseboard libraries built with a newer compiler
        "lib": "triforce_am",
        "mw_version": "GC/1.3.2",
        "cflags": [*cflags_dolphin, "-DSDK_REVISION=2", "-inline noauto"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "triforce/amexi.c"),
            Object(Matching, "triforce/amboot.c"),
            Object(Matching, "triforce/ambackup.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/ambackup_nm1.c", extra_cflags=["-use_lmw_stmw on"], mw_version="GC/1.3"),
            Object(Matching, "triforce/ambackup_access.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/ambackup_nm2.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/ambackup_load_header.c", extra_cflags=["-use_lmw_stmw on"], mw_version="GC/1.3"),
            Object(Matching, "triforce/ambackup_shutdown.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/ambackup_nm3.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amcoin.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amcoin_nm1.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amcoin_tail.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amcoin_nm2.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amcoin_state.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amcoin_tables.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_nm1.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_m2.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_nm2.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_m3.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_nm3.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/AmJvs_GetCoin.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_m4.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_nm4.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_m5.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_nm5.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_m6.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_nm6.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_m7.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_nm7.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amjvs_m8.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amnet.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amnet_nm3.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amnet_io_exact.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amnet_setup_nm.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amnet_reset.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amnet_init.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amsock.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amsrv.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amsrv_nm1.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amsrv_m1.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amsrv_tail.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_nm1.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_m2.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_nm2.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_m3.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_nm3.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_m4.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_nm4.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_m5.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_nm5.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_m6.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_nm6.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_m7.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_nm7.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_m8.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket_nm8.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amuart.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amuart_state.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amsys.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/jvsboot.c", extra_cflags=["-str reuse,readonly"]),
        ],
    },
    {
        "lib": "TRK_MINNOW_DOLPHIN",
        "mw_version": "GC/2.6",
        "cflags": cflags_trk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "TRK_MINNOW_DOLPHIN/mainloop.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/nubevent.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/nubinit.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/msg.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/msgbuf.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/serpoll.c", extra_cflags=["-sdata 8"]),
            Object(Matching, "TRK_MINNOW_DOLPHIN/usr_put.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/dispatch.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/mutex_TRK.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/notify.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/flush_cache.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/mem_TRK.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/mpc_7xx_603e.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/main_TRK.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/dolphin_trk_glue.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/targcont.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/target_options.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/UDP_Stubs.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/CircleBuffer.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/MWTrace.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/MWCriticalSection_gc.cpp"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/dolphin_trk.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/msghndlr.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/support.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/targimpl.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/ddh/main.c", extra_cflags=["-sdata 8"]),
            Object(Matching, "TRK_MINNOW_DOLPHIN/gdev/main.c", extra_cflags=["-sdata 8"]),
        ],
    },
    {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": [*cflags_runtime, "-i src/Runtime.PPCEABI.H/include"],
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(Matching, "Runtime.PPCEABI.H/global_destructor_chain.c"),
            Object(Matching, "Runtime.PPCEABI.H/__init_cpp_exceptions.cpp"),
            Object(Matching, "Runtime.PPCEABI.H/__va_arg.c", mw_version="GC/2.6", extra_cflags=["-inline deferred"]),
            Object(Matching, "Runtime.PPCEABI.H/CPlusLibPPC.cp", mw_version="GC/2.6", extra_cflags=["-inline deferred"]),
            Object(Matching, "Runtime.PPCEABI.H/ptmf.c", mw_version="GC/2.6", extra_cflags=["-inline deferred"]),
            Object(Matching, "Runtime.PPCEABI.H/MWRTTI.cpp", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on", "-inline deferred", "-RTTI on"], extab_padding=b"\x00\x00"),
            Object(Matching, "Runtime.PPCEABI.H/MWRTTI_bad_cast.cpp", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on", "-inline deferred", "-RTTI on"], extab_padding=b"\x00\x00"),
            Object(Matching, "Runtime.PPCEABI.H/runtime.c", mw_version="GC/2.6", extra_cflags=["-inline deferred"]),
            Object(Matching, "Runtime.PPCEABI.H/NMWException.cpp", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on", "-inline deferred"], extab_padding=b""),
            Object(Matching, "Runtime.PPCEABI.H/Gecko_ExceptionPPC.cpp", mw_version="GC/2.6", extra_cflags=["-Cpp_exceptions on", "-inline deferred", "-RTTI on", "-str nopool"], extab_padding=b"\x02\x55"),
        ],
    },
    {
        # MusyX sound library (hand-decompiled; built like the game code)
        "lib": "musyx",
        "mw_version": "GC/1.3.2",
        "cflags": [
            *cflags_base,
            "-i include/musyx_libc",
            "-i include/libc",
            "-DMUSY_TARGET=1",
            "-DMUSY_VERSION_MAJOR=2",
            "-DMUSY_VERSION_MINOR=0",
            "-DMUSY_VERSION_PATCH=2",
        ],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "musyx/runtime/seq.c", extra_cflags=["-fp_contract off"]),
            Object(Matching, "musyx/runtime/synth.c", extra_cflags=["-fp_contract off"]),
            Object(Matching, "musyx/runtime/synthdata.c"),
            Object(Matching, "musyx/runtime/synthvoice.c"),
            Object(Matching, "musyx/runtime/synth_ac.c"),
            Object(Matching, "musyx/runtime/synth_adsr.c"),
            Object(Matching, "musyx/runtime/synth_dbtab.c"),
            Object(Matching, "musyx/runtime/synth_vsamples.c"),
            Object(Matching, "musyx/runtime/s_data.c"),
            Object(Matching, "musyx/runtime/hw_dspctrl.c"),
            Object(Matching, "musyx/runtime/hw_volconv.c", extra_cflags=["-fp_contract off"]),
            Object(Matching, "musyx/runtime/snd3d.c", extra_cflags=["-fp_contract off"]),
            Object(Matching, "musyx/runtime/seq_api.c"),
            Object(Matching, "musyx/runtime/snd_synthapi.c"),
            Object(Matching, "musyx/runtime/stream.c"),
            Object(Matching, "musyx/runtime/synthmacros.c"),
            Object(Matching, "musyx/runtime/snd_init.c"),
            Object(Matching, "musyx/runtime/snd_math.c", extra_cflags=["-fp_contract off"]),
            Object(Matching, "musyx/runtime/snd_midictrl.c"),
            Object(Matching, "musyx/runtime/snd_service.c"),
            Object(Matching, "musyx/runtime/hardware.c", extra_cflags=["-fp_contract off"]),
            Object(Matching, "musyx/runtime/hw_aramdma.c"),
            Object(Matching, "musyx/runtime/hw_dolphin.c"),
            Object(Matching, "musyx/runtime/hw_memory.c"),
            Object(Matching, "musyx/runtime/reverb_fx.c"),
            Object(Matching, "musyx/runtime/reverb.c", extra_cflags=["-fp_contract off"]),
            Object(Matching, "musyx/runtime/chorus_fx.c"),
        ],
    },
    {
        # Data-only TUs generated by tools/autodata.py (docs/notes/autodata.md):
        # initialised data that no other source file defines yet. The list is
        # the directory content, so adding or dropping a unit needs no edit here.
        # .rodata/.data units keep every object out of the small-data sections,
        # .sdata/.sdata2 units keep every object in them (some are larger than 8 bytes).
        "lib": "autodata",
        "mw_version": "GC/1.3.2",
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(
                Matching,
                "game/autodata/" + p.name,
                extra_cflags=["-sdata 4096", "-sdata2 4096"] if p.name.startswith("sdata") else ["-sdata 0", "-sdata2 0"],
            )
            for p in sorted(Path("src/game/autodata").glob("*.c"))
        ],
    },
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

def _inject_sdata2_postprocess(config: ProjectConfig) -> None:
    """Append a post-compile step to MWCC rules in build.ninja.

    Rewrites anonymous local sdata2 symbols (@N) to named externals when their
    bytes match a known global from the shared sdata2 pool. No-op for objects
    that contain no matching anonymous local sdata2 symbols, so it can be
    applied to all C/C++ compile rules safely.

    Workaround: dtk-template provides no per-object post-compile hook. The
    `custom_build_steps` mechanism (PR encounter/dtk-template#27) runs at phase
    boundaries, not per-file, so we patch the rule commands directly here.
    """
    build_ninja = Path("build.ninja")
    if not build_ninja.exists():
        return

    # The target .o (built by dtk via asm at build/<ver>/obj/<src>.o) is the
    # source of truth for which sda21 reloc target name a given .text offset
    # expects. The script auto-derives target path from $out by substituting
    # 'src' -> 'obj' in the path.
    hook = ' && $python tools/postprocess_sdata2.py $out $out'
    marker = "postprocess_sdata2.py"

    rules = ("mwcc_sjis", "mwcc_sjis_extab", "mwcc", "mwcc_extab")
    text = build_ninja.read_text(encoding="utf-8")
    lines = text.splitlines(keepends=True)

    def _is_cmd_start(s: str) -> bool:
        return s.lstrip().startswith("command = ")

    i = 0
    while i < len(lines):
        line = lines[i]
        if line.startswith("rule ") and line[5:].strip() in rules:
            # Find command block (may span multiple continuation lines ending in " $")
            j = i + 1
            while j < len(lines) and not _is_cmd_start(lines[j]):
                j += 1
            if j >= len(lines):
                i += 1
                continue
            # j is the first line of command; collect until non-continuation
            k = j
            while k < len(lines) and lines[k].rstrip("\r\n").endswith(" $"):
                k += 1
            # k is the last command line (no trailing " $")
            block = "".join(lines[j:k + 1])
            if marker in block:
                i = k + 1
                continue
            last = lines[k].rstrip("\r\n")
            lines[k] = last + hook + "\n"
            # Prepend `cmd /c` if missing (Windows needs it for `&&`)
            if sys.platform == "win32" and "cmd /c " not in lines[j]:
                lines[j] = lines[j].replace("command = ", "command = cmd /c ", 1)
            i = k + 1
            continue
        i += 1

    build_ninja.write_text("".join(lines), encoding="utf-8")


def _no_source_edge_yet(text: str, tu: str) -> bool:
    """True when build.ninja has no compile edge for `tu` at all.

    That is the first configure after a unit was added or renamed: the objects
    dtk split writes (and with them the unit list) are still the old ones.
    Ninja then runs SPLIT and regenerates build.ninja, and that second
    configure sees the edge. Asserting here instead made every CI run fail
    after a unit in one of the lists below was renamed (2026-12-02), because
    CI starts from a cached build directory.
    """
    name = tu.rsplit("/", 1)[-1]
    return f"/{name}.o: " not in text and f"\\{name}.o: " not in text


def _inject_jvs_metrics_ctor_bridge() -> None:
    """Use symbol-only ctor bridging for this EH-free three-member TU.

    The existing extab rule runs `dtk extab clean`, which rejects objects with
    no extab section. Clone the normal SJIS rule without changing compilation
    flags, then apply only the existing per-TU symbol-name bridge.
    """
    build_ninja = Path("build.ninja")
    text = build_ninja.read_text(encoding="utf-8")
    # The first configure after adding a split has no source edge yet. Ninja
    # runs SPLIT and regenerates this file before compiling the new object.
    if "JvsInputMetrics.o:" not in text:
        return
    start = text.index("rule mwcc_sjis\n")
    end = text.index("\nrule ", start + 1)
    rule = text[start:end]
    rule = rule.replace("rule mwcc_sjis\n", "rule mwcc_sjis_ctor_bridge\n", 1)
    hook = " && $python tools/postprocess_sdata2.py $out $out"
    assert hook in rule
    rule = rule.replace(hook, " && $python tools/postprocess_extab_user.py $out" + hook, 1)
    # EH-free TUs that only need the symbol renames (no `dtk extab clean`).
    for tu in ("JvsInputMetrics", "CoinReward_fader"):
        target = f"build build\\GNLJ82\\src\\game\\{tu.replace('/', chr(92))}.o: mwcc_sjis_extab"
        if sys.platform != "win32":
            target = f"build build/GNLJ82/src/game/{tu}.o: mwcc_sjis_extab"
        if _no_source_edge_yet(text, tu):
            continue
        assert target in text, target
        text = text.replace(target, target.replace("mwcc_sjis_extab", "mwcc_sjis_ctor_bridge"), 1)
    # Plain (no extab_padding) TUs that only need the symbol renames, e.g. to
    # give an anonymous initializer literal the global name another TU uses.
    for tu in ("triforce/jvsio", "game/clItemBox_StepFn_Debris"):
        target = f"build build\\GNLJ82\\src\\{tu.replace('/', chr(92))}.o: mwcc_sjis "
        if sys.platform != "win32":
            target = f"build build/GNLJ82/src/{tu}.o: mwcc_sjis "
        if _no_source_edge_yet(text, tu):
            continue
        assert target in text, target
        text = text.replace(target, target.replace("mwcc_sjis ", "mwcc_sjis_ctor_bridge "), 1)
    text = text[:start] + rule + "\n" + text[start:]
    build_ninja.write_text(text, encoding="utf-8")


def _inject_kartfx_chargeicon_data_alignment() -> None:
    """Preserve the original four-byte alignment of this owned jump table.

    The TU has only native text, one jump table and plain EH8/index12, with
    no common/BSS or weak lifetime objects. MWLD's .comment alignment would
    otherwise round the table to eight bytes. No code/data/EH bytes change.
    """
    build_ninja = Path("build.ninja")
    text = build_ninja.read_text(encoding="utf-8")
    target = "build build\\GNLJ82\\src\\game\\KartFxChargeIcon.o: mwcc_sjis_extab"
    if sys.platform != "win32":
        target = "build build/GNLJ82/src/game/KartFxChargeIcon.o: mwcc_sjis_extab"
    if target not in text:
        return
    start = text.index("rule mwcc_sjis_extab\n")
    end = text.index("\nrule ", start + 1)
    rule = text[start:end].replace("rule mwcc_sjis_extab\n", "rule mwcc_sjis_chargeicon\n", 1)
    hook = " && $python tools/postprocess_sdata2.py $out $out"
    assert hook in rule
    rule = rule.replace(hook, hook + " && $python tools/postprocess_data_alignment.py $out", 1)
    text = text.replace(target, target.replace("mwcc_sjis_extab", "mwcc_sjis_chargeicon"), 1)
    text = text[:start] + rule + "\n" + text[start:]
    build_ninja.write_text(text, encoding="utf-8")


# TUs whose owned .data (switch jump tables) sits at a four-byte boundary in
# the target. MWLD's .comment alignment would round it to eight bytes, so the
# .comment section is dropped and .data alignment pinned to 4. Text/data bytes
# and relocations stay native.
DATA_ALIGN4_TUS = [
    "game/autodata/data_803F776C",
    "game/autodata/data_803F9C3C",
    "game/autodata/data_8048E34C",
    "game/autodata/data_80490B14",
    "game/autodata/data_804EE79C",
    "game/clGame",
    "game/clFlow",
    "game/VoiceIntro_PushForRaceMode",
    "game/fn_801B1D5C",
    "game/clFlowEntry",
    "game/ItemBox_ProcessPickup",
    "game/HudFlow",
    "game/PreloadEffectResources",
    "game/TaMode_Init",
    "game/anon_80218F40_nm1",
    "game/HudManager",
    "game/clFlowFigureBT",
    "game/clFlowEntryBT",
    "game/anon_801FD924_nm1",
    "game/anon_801FD924_tail",
    "sysdolphin/baselib/mobj",
    "game/CardSetupFlowUpdate",
    "game/ContinueSceneTick",
    "game/fn_80108B04",
    "game/ItemUseStats",
    "game/RenderObj_UseItem",
    "game/AcError_LogIfError",
    "game/fn_801FAFFC",
    "game/KartItem_RenderCb_Modes",
    "game/Item_Tick_GunyaGummi",
    "game/ItemObject_Tick_DispatchcTo15",
    "game/mapeffect/WeatherSystem_Init",
    "game/RankDispUpdate",
    "game/LapDispUpdate",
    "game/fn_801FAB88",
    "game/fn_801F52A8",
    "game/autodata/data_8048E40C",
    "game/autodata/data_804EC9B4",
    "game/EnemyFace_nm4",
]


def _inject_data_align4_tus() -> None:
    build_ninja = Path("build.ninja")
    text = build_ninja.read_text(encoding="utf-8")
    sep = "\\" if sys.platform == "win32" else "/"
    hook = " && $python tools/postprocess_sdata2.py $out $out"
    for base_rule in ("mwcc_sjis", "mwcc_sjis_extab"):
        new_rule = base_rule + "_align4"
        users = []
        for tu in DATA_ALIGN4_TUS:
            obj = ("build/GNLJ82/src/" + tu + ".o").replace("/", sep)
            # Long paths make the ninja writer wrap after "obj: $".
            for target in ("build " + obj + ": " + base_rule + " ",
                           "build " + obj + ": $\n    " + base_rule + " "):
                if target in text:
                    users.append(target)
        if not users:
            continue
        start = text.index("rule " + base_rule + "\n")
        end = text.index("\nrule ", start + 1)
        rule = text[start:end].replace("rule " + base_rule + "\n", "rule " + new_rule + "\n", 1)
        assert hook in rule
        rule = rule.replace(hook, hook + " && $python tools/postprocess_data_alignment.py $out", 1)
        for target in users:
            text = text.replace(target, target.replace(base_rule + " ", new_rule + " "), 1)
        text = text[:start] + rule + "\n" + text[start:]
    build_ninja.write_text(text, encoding="utf-8")


# Same as DATA_ALIGN4_TUS, for TUs that also carry weak inline copies
# (e.g. shared dtors). Dropping .comment would lose MWLD's weak flags, so
# only the .data alignment inside .comment and the section header is pinned.
DATA_ALIGN4_WEAK_TUS = [
    "game/mapobject/clMiyazaki",
    "game/fn_80244524",
    "game/SceneRoleTransitions",
    "game/ContinueScene",
    "game/clMrrDisp2",
    "game/KartPreview",
    "game/clCSSceneNextRace",
    "game/clCSSceneAccolade",
    "game/TransitionEffect",
    "game/ItemViewer",
    "game/clCoinDisp",
    "game/clCardErrCheck",
    "game/clMnSystem01Battle",
    "game/clMnSystem01Single",
    "game/ENo3D",
    "game/CardSetupFlowDraw",
    "game/clMnSystem01",
]


def _inject_data_align4_weak_tus() -> None:
    build_ninja = Path("build.ninja")
    text = build_ninja.read_text(encoding="utf-8")
    sep = "\\" if sys.platform == "win32" else "/"
    hook = " && $python tools/postprocess_sdata2.py $out $out"
    for base_rule in ("mwcc_sjis", "mwcc_sjis_extab"):
        new_rule = base_rule + "_align4w"
        users = []
        for tu in DATA_ALIGN4_WEAK_TUS:
            obj = ("build/GNLJ82/src/" + tu + ".o").replace("/", sep)
            # Long paths make the ninja writer wrap after "obj: $".
            for target in ("build " + obj + ": " + base_rule + " ",
                           "build " + obj + ": $\n    " + base_rule + " "):
                if target in text:
                    users.append(target)
        if not users:
            continue
        start = text.index("rule " + base_rule + "\n")
        end = text.index("\nrule ", start + 1)
        rule = text[start:end].replace("rule " + base_rule + "\n", "rule " + new_rule + "\n", 1)
        assert hook in rule
        rule = rule.replace(hook, hook + " && $python tools/postprocess_data_align4_keep_comment.py $out", 1)
        for target in users:
            text = text.replace(target, target.replace(base_rule + " ", new_rule + " "), 1)
        text = text[:start] + rule + "\n" + text[start:]
    build_ninja.write_text(text, encoding="utf-8")


# TUs whose .sdata2 (short string literals) starts on a 4-byte boundary in
# the target: MWCC emits the section 8-aligned, so pin it to 4 (keeping
# .comment, whose section-symbol entry carries the alignment for MWLD).
SDATA2_ALIGN4_TUS = [
    "game/Terrain_FlagsToDebugString",
    "game/ENo3D",
    "game/DrawEffect_Cb_WheelSpark_Bind4D",
    "sysdolphin/baselib/tobj_mtx_pool_nm",
]


def _inject_sdata2_align4_tus() -> None:
    build_ninja = Path("build.ninja")
    text = build_ninja.read_text(encoding="utf-8")
    sep = "\\" if sys.platform == "win32" else "/"
    hook = " && $python tools/postprocess_sdata2.py $out $out"
    for base_rule in ("mwcc_sjis", "mwcc_sjis_extab", "mwcc_sjis_extab_align4w"):
        new_rule = base_rule + "_s2align4"
        users = []
        for tu in SDATA2_ALIGN4_TUS:
            obj = ("build/GNLJ82/src/" + tu + ".o").replace("/", sep)
            target = "build " + obj + ": " + base_rule + " "
            if target in text:
                users.append(target)
        if not users:
            continue
        start = text.index("rule " + base_rule + "\n")
        end = text.index("\nrule ", start + 1)
        rule = text[start:end].replace("rule " + base_rule + "\n", "rule " + new_rule + "\n", 1)
        assert hook in rule
        rule = rule.replace(hook, hook + " && $python tools/postprocess_sdata2_trim.py $out && $python tools/postprocess_data_align4_keep_comment.py $out .sdata2", 1)
        for target in users:
            text = text.replace(target, target.replace(": " + base_rule + " ", ": " + new_rule + " "), 1)
        text = text[:start] + rule + "\n" + text[start:]
    build_ninja.write_text(text, encoding="utf-8")


# TUs whose extab table starts on a 4-mod-8 address in the target: MWCC gives
# the table symbol 8-byte alignment in .comment, which makes MWLD pad 4 bytes
# before it and shifts every later extab entry. Pin the extab section and its
# symbols to 4 (keeping .comment).
EXTAB_ALIGN4_TUS = [
    "game/resultscene/resultscene",
]


def _inject_extab_align4_tus() -> None:
    build_ninja = Path("build.ninja")
    text = build_ninja.read_text(encoding="utf-8")
    sep = "\\" if sys.platform == "win32" else "/"
    hook = " && $python tools/postprocess_sdata2.py $out $out"
    for base_rule in ("mwcc_sjis_extab",):
        new_rule = base_rule + "_etbalign4"
        users = []
        for tu in EXTAB_ALIGN4_TUS:
            obj = ("build/GNLJ82/src/" + tu + ".o").replace("/", sep)
            target = "build " + obj + ": " + base_rule + " "
            if target in text:
                users.append(target)
        if not users:
            continue
        start = text.index("rule " + base_rule + "\n")
        end = text.index("\nrule ", start + 1)
        rule = text[start:end].replace("rule " + base_rule + "\n", "rule " + new_rule + "\n", 1)
        assert hook in rule
        rule = rule.replace(hook, hook + " && $python tools/postprocess_data_align4_keep_comment.py $out extab syms", 1)
        for target in users:
            text = text.replace(target, target.replace(": " + base_rule + " ", ": " + new_rule + " "), 1)
        text = text[:start] + rule + "\n" + text[start:]
    build_ninja.write_text(text, encoding="utf-8")

def _inject_autodata() -> None:
    """Data-only TUs (tools/autodata.py): drop .comment and pin the section
    alignment of the units listed in src/game/autodata/align4.txt, so MWLD
    places each section exactly where the original data sits."""
    build_ninja = Path("build.ninja")
    text = build_ninja.read_text(encoding="utf-8")
    sep = "\\" if sys.platform == "win32" else "/"
    prefix = "build " + ("build/GNLJ82/src/game/autodata/").replace("/", sep)
    hook = " && $python tools/postprocess_sdata2.py $out $out"
    base_rule, new_rule = "mwcc_sjis", "mwcc_sjis_autodata"
    if prefix not in text:
        return
    start = text.index("rule " + base_rule + "\n")
    end = text.index("\nrule ", start + 1)
    rule = text[start:end].replace("rule " + base_rule + "\n", "rule " + new_rule + "\n", 1)
    assert hook in rule
    rule = rule.replace(hook, " && $python tools/postprocess_autodata.py $out", 1)
    out = []
    for line in text.split("\n"):
        if line.startswith(prefix):
            line = line.replace(": " + base_rule + " ", ": " + new_rule + " ", 1)
        out.append(line)
    text = "\n".join(out)
    start = text.index("rule " + base_rule + "\n")
    text = text[:start] + rule + "\n" + text[start:]
    build_ninja.write_text(text, encoding="utf-8")


if args.mode == "configure":
    if _msl_skipped:
        print("MSL C++ headers missing (python3 tools/fetch_msl.py): "
              f"{len(_msl_skipped)} TUs use the target objects")
    # Write build.ninja and objdiff.json
    generate_build(config)
    _inject_sdata2_postprocess(config)
    _inject_jvs_metrics_ctor_bridge()
    _inject_kartfx_chargeicon_data_alignment()
    _inject_data_align4_tus()
    _inject_data_align4_weak_tus()
    _inject_sdata2_align4_tus()
    _inject_extab_align4_tus()
    _inject_autodata()
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
