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
if HAVE_MSL_CPP:
    # Lines where the game's MSL differs from the fetched 2.5 copy
    # (tools/fetch_msl.py REVISION_FIXES); a tree fetched earlier gets them here.
    from tools.fetch_msl import apply_revision_fixes

    apply_revision_fixes()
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
            Object(Matching, "init/__start.c", extra_cflags=["-i src/Runtime.PPCEABI.H/include"]),
            Object(Matching, "init/__ppc_eabi_init.c"),
        ],
    },
    {
        "lib": "init_sdk",
        "mw_version": mw_version_init_sdk,
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "TRK_MINNOW_DOLPHIN/__exception.s"),
            Object(Matching, "init/__mem.c"),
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
            Object(Matching, "sysdolphin/baselib/state.c", mw_version="GC/2.7"),
            Object(Matching, "sysdolphin/baselib/tev.c"),
            Object(Matching, "sysdolphin/baselib/mobj.c"),
            Object(Matching, "sysdolphin/baselib/lobj.c"),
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
            Object(Matching, "sysdolphin/baselib/texp.c", extra_cflags=["-O3,p"]),
            Object(Matching, "sysdolphin/baselib/texpdag.c"),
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
        "mw_version": "GC/2.6",
        "cflags": [*cflags_base, "-Cpp_exceptions on"],
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/DrawNamCamImage.c", extra_cflags=["-use_lmw_stmw on", "-i include/libc"]),
            Object(Matching, "game/ItemSelectChoiceInit.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/KartChoice.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/KartChoiceFinish.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/MapAnim.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-rostr", "-inline deferred", "-RTTI on", "-sym on", *cflags_msl_cpp]),
            # 1 TU = 1 dtk reversed-extab group bundle (6 functions).
            # Phase 1b: held as Matching with all 6 fns as asm_fn + manually
            # emitted extab/extabindex (via __declspec(section ".extab_user")
            # + tools/postprocess_extab_user.py rename). The extab_padding
            # kwarg routes this TU through the mwcc_sjis_extab build rule so
            # the postprocess hook runs.
            Object(Matching, "game/FlowDispatcher.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-rostr", "-lang=c++", "-sym on"]),
            MslObject(Matching, "game/CardTaskManager_RenderOverlay.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on", "-use_lmw_stmw on", *cflags_msl_cpp]),
            Object(Matching, "game/RaceContext.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/Items.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CardData_InitDefaults.c"),
            MslObject(Matching, "game/STLContainer.cpp", extab_padding=b"\x02\x55", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/KartFootEffect.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/SceneDrawList.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/BombItem_Active.c", extab_padding=b"\x00\x00"),
            MslObject(Matching, "game/BtMode_RenderFrame.cpp", extab_padding=b"\x00\x00", extra_cflags=[*cflags_msl_cpp]),
            Object(Matching, "game/Backup.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/SoundMgr_SE.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            MslObject(Matching, "game/clGameBattle.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            Object(Matching, "game/clFlowKart_Init.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-lang=c++", "-RTTI on", "-inline deferred", "-rostr", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/car.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-RTTI on", "-rostr", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/cmd.cpp", extab_padding=b"\xc6\x02", extra_cflags=["-rostr", "-Cpp_exceptions on"]),
            Object(Matching, "game/CObjLineBuffer.cpp"),
        ],
    },
    {
        "lib": "game",
        "mw_version": "GC/2.6",
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/OSAlloc_Game.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CardPrinterChecker_States.c", extra_cflags=["-str reuse,readonly"]),
            Object(Matching, "game/WrapInRange.c"),
            Object(Matching, "game/Vtable_CallSlot2.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ObjectBase.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
                        Object(Matching, "game/clNormal3D.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/texPalette.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/Scene_Draw.cpp", extra_cflags=["-Cpp_exceptions on"]),
            MslObject(Matching, "game/SceneRoleRender.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/clCSPartsWindowArrow.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            MslObject(Matching, "game/CardSetupFlowDraw.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-use_lmw_stmw on", "-i src/game", *cflags_msl_cpp]),
            MslObject(Matching, "game/CardPrintFlow.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-i src/game", *cflags_msl_cpp]),
            MslObject(Matching, "game/SceneRoleTransitions.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,auto", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/ContinueSceneTick.cpp", extab_padding=b"\xC7\x02", extra_cflags=["-Cpp_exceptions on", *cflags_msl_cpp]),
            MslObject(Matching, "game/ContinueSceneDraw.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", *cflags_msl_cpp]),
            Object(Matching, "game/CreditHud.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/HomingTarget_Draw.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/LampTester.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/Backup_Region.cpp", extra_cflags=["-Cpp_exceptions on"]),
            MslObject(Matching, "game/CardCreditFlow.cpp", extab_padding=b"\xC7\x02" * 2, extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/SpritePairOwner.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", *cflags_msl_cpp]),
            Object(Matching, "game/KartVariantBindings.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clMnCardRenewFadeLength.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"]),
            MslObject(Matching, "game/clMrrDisp2.cpp", extab_padding=b"\x00\x00" * 3, extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr", *cflags_msl_cpp]),

            Object(Matching, "game/ShadowTree.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-inline noauto", "-rostr", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/ItemAliasSprite.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clCSPartsYNWindow.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/ItemAlias.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ISESlot.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-inline noauto", "-use_lmw_stmw on"]),
            Object(Matching, "game/CalcSoundDirection.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PathManager.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/model.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/KartAudioChannel.c", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/clItemBoxResponder.cpp", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"], extab_padding=b""),
            Object(Matching, "game/texconfig.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/extlib.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/Mtx4x4_TransposeTo4x3.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemStateGuard.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/SpriteSlot.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/VfxSlot.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Tachometer.c", extab_padding=b"\x00\x00", extra_cflags=["-i src/game", "-inline noauto"]),
            Object(Matching, "game/KartTireFX.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clDrawManager.cpp", extab_padding=b"\xC6\x02\xC6\x02\xC6\x02\xC6\x02", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on"]),
            Object(Matching, "game/ItemEffectState.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/HeartCompoundItem.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/clMiyoshiCardCreate.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),
            MslObject(Matching, "game/BiribiriLand.cpp", extab_padding=b"\x00\x00", extra_cflags=["-RTTI on", "-rostr", "-use_lmw_stmw on", *cflags_msl_cpp]),
            Object(Matching, "game/CardSave_Tick.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            Object(Matching, "game/CardSave_Tick_PollCleaningResult.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/CardSave_Tick_CaptureAndStart.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/card_save_trigger.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CardPrintJob_TickFontTransfer.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CardPrintJob_KickFontTransfer.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_PrintReceipt.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_BuildRetryReceiptLine.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-lang=c++", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/Sci2Card_ReceiptTables.c"),
            Object(Matching, "game/PowItem.c", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on"]),
            Object(Matching, "game/ShellItem.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/TornadoItem.c", extab_padding=b"\x00\x00"),
            Object(Matching, "game/TornadoFlight.c", extra_cflags=["-use_lmw_stmw on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/MukadeItem.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clFlowRound.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-inline deferred", "-RTTI on", "-rostr"]),
            Object(Matching, "game/clFlowRoulette.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/clRom.cpp", extab_padding=b"", extra_cflags=["-rostr", "-use_lmw_stmw on", "-Cpp_exceptions on"]),
            Object(Matching, "game/SpriteAnimParamBlock.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            MslObject(Matching, "game/SpriteGroupCreate.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", *cflags_msl_cpp]),
            Object(Matching, "game/VolumeCalibration.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemHitRegistry.c"),
            Object(Matching, "game/ItemSelectAllowed.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/StarItem.c", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on"], extab_padding=b""),
            Object(Matching, "game/Item.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/TransparentDraw.cpp", extra_cflags=["-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/TornadoEffect.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-rostr", "-inline deferred", "-use_lmw_stmw on"]),
            Object(Matching, "game/CarBodyDamage.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-sym on"]),
            Object(Matching, "game/KartEffectFadeTransit.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/KartItemRender.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-inline deferred", "-rostr", "-i include/libc"]),
            Object(Matching, "game/EffectSteering.c", extab_padding=b"", extra_cflags=["-lang=c++", "-Cpp_exceptions on", "-RTTI on", "-rostr", "-sym on"]),
            Object(Matching, "game/DemoFlow_ResetTwoFlags.c"),
            Object(Matching, "game/PreloadItemResources.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PreloadEffectResources.c", extra_cflags=["-Cpp_exceptions on"]),
            # group2 batch (0x8009B98C..0x801077C8)
            Object(Matching, "game/VSModeIntro.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),  #g2
            MslObject(Matching, "game/DrawEffectPool.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", *cflags_msl_cpp]),
            Object(Matching, "game/DrawEffectKartFx.c", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/DrawEffectSmokeFx.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/DrawEffectHitFx.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/DrawEffectItemFx.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/DrawEffectBurstFx.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/DrawEffectCallbacks.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/DrawEffectCoinFx.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/DbgScene_InitAnimSlotArray.cpp", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),  #g2
            Object(Matching, "game/DbgScene_CopyMatrix3x4Transpose.c"),  #g2
            Object(Matching, "game/Mtx_TransposeToMtx44.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemClassTable.c", extra_cflags=["-rostr"]),
            Object(Matching, "game/ItemModelTables.c", extra_cflags=["-rostr"]),
            Object(Matching, "game/AnimState.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline noauto"]),  #g2
            Object(Matching, "game/ItemRes_LookupDatPathByKey.c", extra_cflags=["-rostr"]),  #g2
            Object(Matching, "game/MathLib.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-inline deferred"]),
            Object(Matching, "game/VfxLaugh.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ZlibInflate_BufferToBuffer.c", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on", "-i src/zlib"]),  #g2
            Object(Matching, "game/Terrain_FlagsToTypeId.c", extra_cflags=["-Cpp_exceptions on", "-rostr"]),  #g2
            Object(Matching, "game/Item_FireBall.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/KartImpactRingItem_Update.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/ItemObject_ChainShellPair.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/HitMessageOverlay.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", "-sym on"]),  #g2
            Object(Matching, "game/SceneTable.c", extra_cflags=["-rostr"]),
            Object(Matching, "game/BoomerangItem.c", extra_cflags=["-rostr", "-Cpp_exceptions on"]),
            Object(Matching, "game/GameMode_TitleSelect.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-sym on"]),  #g2
            Object(Matching, "game/SpecialFaceTables.c"),
            Object(Matching, "game/RankLog.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,noauto", "-use_lmw_stmw on", "-sym on"]),
            Object(Matching, "game/DbgMenu.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on", "-i include/libc"], extab_padding=b""),  #g2
            MslObject(Matching, "game/ShadowAreaMgr.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on", *cflags_msl_cpp]),  #g2
            Object(Matching, "game/ShellPile.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemObject_Tick.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemObject_Tick_Kind2c_Horn.c", extra_cflags=["-Cpp_exceptions on", "-rostr"]),  #g2
            Object(Matching, "game/ItemObject_Teresa.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemObject_Dossun.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemObject_GreenShell.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemObject_Enraku.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ItemObject_KuppaShell.c", extra_cflags=["-rostr", "-Cpp_exceptions on"]),
            Object(Matching, "game/HandOverItem.c", extra_cflags=["-Cpp_exceptions on"]),  #g2
            Object(Matching, "game/Item_KinokoNoKona.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_SealMissile.c", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on"]),  #g2
            Object(Matching, "game/Item_KartPart.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/Item_WaraiBukuro.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_RarryX.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clGame.c", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-lang=c++", "-RTTI on", "-rostr", "-inline deferred", "-sym on"]),
            Object(Matching, "game/clGameMain.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            MslObject(Matching, "game/RaceScene_RenderPass.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr", "-use_lmw_stmw on", *cflags_msl_cpp]),  #g2
            MslObject(Matching, "game/RaceScene_RenderFrame.cpp", extra_cflags=["-Cpp_exceptions on", *cflags_msl_cpp]),  #g2
            MslObject(Matching, "game/TaMode_FrameUpdate.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred,auto", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/ItemTracker.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clFlowItem.cpp", extab_padding=b"\xc7\x02" * 7, extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/LapBanner.c", extab_padding=b"", extra_cflags=["-rostr", "-Cpp_exceptions on", "-inline deferred"]),
            Object(Matching, "game/SeqMenuScene.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-lang=c++", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/ShadowBillboard.c", extab_padding=b"", extra_cflags=["-sym on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/JyugemuFlag.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-Cpp_exceptions on", "-inline deferred"]),
            Object(Matching, "game/JyugemuReverseFlag.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-Cpp_exceptions on", "-inline deferred"]),
            Object(Matching, "game/CreditMgr.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-sym on"]),
            Object(Matching, "game/CardTaskPrintJob_IsSuccess.c"),
            Object(Matching, "game/CardPrinterChecker_StartCleaning.c", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/CardTaskPrintJob_IsRunning_Thunk.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/CardTaskPrintJob_InitStateVector.c"),
            Object(Matching, "game/CardPrinterChecker_Draw.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/CardRW_GetSubState.c"),
            Object(Matching, "game/KartJointData.c", extra_cflags=["-rostr"]),
            Object(Matching, "game/CardSaveData_Parser.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/Sci2Card_GetResponsePayload.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_ForceFail.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/card_send_track_data.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"], extab_padding=b""),
            Object(Matching, "game/Sci2Card_SendCmds.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/OperationClockState.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PlayStats.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clCGameDemoWC/Dtor.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,auto", "-rostr"]),
            Object(Matching, "game/Debug.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/BootDispatcher.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-sym on", "-rostr", "-i include/libc"]),
            Object(Matching, "game/Profiler.cpp", extab_padding=b"", extra_cflags=["-rostr", "-Cpp_exceptions on"]),
            Object(Matching, "game/LObjList.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/Sci2Card.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-inline noauto", "-rostr"]),
            Object(Matching, "game/MemoryManager_Alloc.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/SceneFlow.c"),
            Object(Matching, "game/card_eject.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Sci2Card_Status.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/callback.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/shadow.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/ClRomTable_PurgeAll.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CollisionFile_FixupPointers.c"),
            Object(Matching, "game/Terrain.c", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on"]),
            Object(Matching, "game/StrPcb_988.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/StrPcb.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/StrPcbDevice.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-sym on", "-rostr"]),
            Object(Matching, "game/InputMgr.cpp", extra_cflags=["-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/QuadFrame.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clInputJAMMA.cpp", extab_padding=b"", extra_cflags=["-RTTI on", "-rostr", "-inline deferred", "-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clInputInterface.cpp", extab_padding=b"", extra_cflags=["-RTTI on", "-rostr", "-inline deferred", "-Cpp_exceptions on"]),
            Object(Matching, "game/Metrics.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/ItemEffectBus.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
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
            MslObject(Matching, "game/KartItem.cpp", extab_padding=b"", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on", *cflags_msl_cpp]),
            Object(Matching, "game/GetTextureByIdAndLang.c", extra_cflags=["-Cpp_exceptions on"]),
            MslObject(Matching, "game/ItemSelect.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", *cflags_msl_cpp]),
            Object(Matching, "game/clItemBox.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-inline deferred", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemBoxSpawn.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-inline deferred"]),
            MslObject(Matching, "game/clItemBoxManager.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/DrawEffectSpriteFx.c", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-inline deferred", "-rostr", "-i include/libc"]),
            Object(Matching, "game/nokonoko/NokoNoko.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/clFlowNamcam.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto"]),
            Object(Matching, "game/clFlowCup.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/YamanaScene_Create.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/NamCam.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-rostr", "-inline deferred", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/WarpDashMgr.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/WarpZone_Dtor.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),
            MslObject(Matching, "game/clFlow.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", "-use_lmw_stmw on", *cflags_msl_cpp]),
            Object(Matching, "game/UISeHelpers.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemUseStats.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/PathCursor.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/LakituStart.cpp", extab_padding=b"", extra_cflags=["-rostr", "-Cpp_exceptions on"]),
            Object(Matching, "game/CourseEnvironment.cpp", extra_cflags=["-sym on", "-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"], extab_padding=b""),
            Object(Matching, "game/Rand.c", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/ItemObjectManager.cpp", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/BombItem.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/RivalRun.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/EggItem.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/GabyouItemHeld.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/GabyouItem.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/GabyouItemUpdate.cpp", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/GabyouTriple.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/TaruItem.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b""),
            MslObject(Matching, "game/ReverseChallenge.cpp", extab_padding=b"\x00\x00", extra_cflags=["-i src/game", "-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/ItemObject_OnchiSpeaker.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/BananaTriple.c", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/PCBCheck.c", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on", "-sym on"], extab_padding=b""),
            Object(Matching, "game/CardCreate_Page.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,noauto", "-i include/libc"]),
            Object(Matching, "game/BananaField.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/DVDLoad.c", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on"]),
            MslObject(Matching, "game/TransitionEffect.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-i include/libc", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/PcbConn.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/PcbListener.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/TCPConn.c", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/main.c"),
            Object(Matching, "game/clMenuInput.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/GetKartParamBlock.c"),
            Object(Matching, "game/MiniGame.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-lang=c++", "-RTTI on", "-rostr", "-inline deferred", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/CoinChallenge.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            # group6 (0x801FC1E0..0x8024D764) TUs
            MslObject(Matching, "game/clMnCardT01.cpp", extab_padding=b"\xC7\x02" * 4, extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clMnCardT02.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clMnCardFadeLength.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clMnCardT0Interface.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clCardErrCheck.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clMnCardErr.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            Object(Matching, "game/clMnSetting.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr", "-sym on"]),
            MslObject(Matching, "game/clFloatCntSchedule.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clMnBackTask.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-use_lmw_stmw on", "-inline deferred,auto", "-rostr", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clMnLabel.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clMnPopup.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,noauto", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clMnTaskInterface.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clMnYesNoWindow.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,auto", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clObjCollChecker.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/CardReward.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/clYokome.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-RTTI on", "-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred", *cflags_msl_cpp]),
            MslObject(Matching, "game/clFloatCntScheduler.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-RTTI on", "-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred", *cflags_msl_cpp]),
            Object(Matching, "game/ItemDisplay.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/ItemShowcase.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/ContinueScene.cpp", extab_padding=b"\xC7\x02" * 2, extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", *cflags_msl_cpp]),
            MslObject(Matching, "game/BattleContinueScene.cpp", extab_padding=b"\xc7\x02" * 3, extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,auto", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/RoundResult.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on"]),
            MslObject(Matching, "game/ItemBanner.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clMnSystem.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,noauto", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clFlowFigureBT.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clFlowEntryBT.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clTimeupDisp.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clCTaskManager.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto", *cflags_msl_cpp]),
            Object(Matching, "game/CardSession.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/clCGameDemoDN.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", *cflags_msl_cpp]),
            Object(Matching, "game/clCGameDemoYI.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            MslObject(Matching, "game/clCGameDN.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", *cflags_msl_cpp]),
            MslObject(Matching, "game/clRaceCountNum.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            MslObject(Matching, "game/clCoinDisp.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-RTTI on", "-inline deferred", "-Cpp_exceptions on", "-use_lmw_stmw on", *cflags_msl_cpp]),
            MslObject(Matching, "game/TextRow.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp], extab_padding=b""),
            MslObject(Matching, "game/clCpop.cpp", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp], extab_padding=b"\x00\x00"),
            MslObject(Matching, "game/clCrsDisp.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            Object(Matching, "game/FlashFx.cpp", extra_cflags=["-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/clCSOrgKartModel.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred,auto", "-RTTI on", "-rostr"]),
            Object(Matching, "game/clCSPartsContPlayerBT.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"]),
            MslObject(Matching, "game/clCSSceneAccoladeTA.cpp", extab_padding=b"\xc7\x02", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/clCSSceneChangeSingle.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            MslObject(Matching, "game/csSceneCoinMilage.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/clCSSceneGetRace.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"]),
            MslObject(Matching, "game/clCSSceneNextRaceBT.cpp", extab_padding=b"\xC7\x02", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/clCSSceneNextRaceGP.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/clDNBress.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/clDNFlash.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/DNLensflare.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clDNStartCamera.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/clDNStartDino.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/TireSprite.cpp", extab_padding=b"", extra_cflags=["-RTTI on", "-rostr", "-inline deferred", "-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clEnemyFace.cpp", extab_padding=b"\x00\x00", extra_cflags=["-RTTI on", "-rostr", "-inline deferred", "-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/EnmyFaceEffect.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/EName3D.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-inline deferred", "-Cpp_exceptions on", "-RTTI on", "-use_lmw_stmw on"]),
            Object(Matching, "game/FaceEffect.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-use_lmw_stmw on", "-rostr", "-inline deferred"]),
            MslObject(Matching, "game/FAllDisp.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-use_lmw_stmw on", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/TimerDisp.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/FlowCardCheck.cpp", extab_padding=b"\x00\x00", extra_cflags=["-RTTI on", "-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr", "-inline deferred,auto", "-sym on"]),
            Object(Matching, "game/FlowCardCheck_hooks.cpp", extra_cflags=["-RTTI on", "-Cpp_exceptions on", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/CoinMilage.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/KartAlertPanel.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            MslObject(Matching, "game/RacePopups.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,noauto", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/SpeedHud.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            MslObject(Matching, "game/TitleNameHudUpdate.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/HudManager.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/ItemViewer.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", *cflags_msl_cpp]),
            Object(Matching, "game/acLib.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr"]),
            # group6-end
            Object(Matching, "game/SuikaBallObj.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Scene3D.c", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/LUT_Trig.c", extra_cflags=["-Cpp_exceptions on"]),
            MslObject(Matching, "game/ItemSelectChildSprite.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", *cflags_msl_cpp]),
            Object(Matching, "game/clLineManager.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on"]),
            Object(Matching, "game/ef_speed.cpp", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,auto", "-rostr", "-sym on"], extab_padding=b""),
            MslObject(Matching, "game/cLNormal3DWrap.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline noauto,deferred", "-sym on", "-rostr", *cflags_msl_cpp]),
            # Phase 3a-small: 11-fn dtk reversed-extab group bundle (no extab
            # entries, just .text). All 11 fns initially asm_fn; promote to
            # matched 1 fn at a time via sub-agent dispatch.
            Object(Matching, "game/ResourceTable_GetFlagsByte.c", extra_cflags=["-rostr"]),
        ],
    },
    {
        # .text 0x801077C8..0x8015A6E4 (coins / minigame objects / sprites)
        "lib": "game_801077C8",
        "mw_version": "GC/2.6",
        "cflags": [*cflags_base, "-Cpp_exceptions on"],
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/csAnim.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/csAnim_Reset.cpp"),
            Object(Matching, "game/KartPreview.cpp", extab_padding=b"\x00\x00", extra_cflags=["-sym on", "-inline deferred", "-RTTI on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/clCSPartsPedal.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", "-sym on"]),
            Object(Matching, "game/RenderTargetSingleton.cpp", extab_padding=b"\x00\x00"),
            Object(Matching, "game/CourseTables.c", extab_padding=b"\x00\x00", extra_cflags=["-rostr"]),
            Object(Matching, "game/OrthoCam.cpp", extab_padding=b"\x00\x00"),
            Object(Matching, "game/ZoneList.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/ZoneList_Attract.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/LogoAnim.cpp", extab_padding=b"\x00\x00", extra_cflags=["-RTTI on", "-rostr", "-inline deferred", "-sym on"]),
            Object(Matching, "game/PushPrompt.cpp", extab_padding=b"\x00\x00", extra_cflags=["-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/ResultFx.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/ConfettiField.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-i include/libc"]),
            Object(Matching, "game/ResultFxScene.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/PodiumPose.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/CSPartsResultRank.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr", "-sym on"]),
            Object(Matching, "game/CSPartsResultStage.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/CSPartsResultTimeNum.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/Item_UsaMimi.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_OjamaFrame.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_SuperStar.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/Item_PetitMonster.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_PrincessBird.c", extra_cflags=["-Cpp_exceptions on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_Tick_Triple.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_TibikkoGusuri.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_GunyaGummi.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_Tick_EiyoDrink.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_HanakusoBakudan.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Kumo.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/Item_ItemFuuinMisile.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Unibo.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_HigeMissile.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_Bagubaguti.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_PumpShot.c", extra_cflags=["-Cpp_exceptions on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_BikuuriBall.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_Bero.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_KannsyakuDama.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_NazoNoTamago.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/Item_BikuriHako.c", extra_cflags=["-rostr", "-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_Magnet.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_BananaTrain.c", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_BossGaraga.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_Killer2Shot.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Tick_Hou2.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Explosion.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/Item_Pooka.c", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/Item_Kamen.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_Tick_MameDrink.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/ChallengeGoalCamera.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-Cpp_exceptions on"]),
            Object(Matching, "game/ChallengeDemoShell.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,auto", "-rostr"]),
            Object(Matching, "game/ChallengeDemoObj.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,auto", "-rostr"]),
            Object(Matching, "game/ChallengeDemoTornado.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/ChallengeDemoUra.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            MslObject(Matching, "game/ChallengeDemo_Create.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", *cflags_msl_cpp]),
            Object(Matching, "game/KartPreviewObj.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/SpriteHandle.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-sym on", "-i include/libc", *cflags_msl_cpp]),
            MslObject(Matching, "game/clCSSceneAttract.cpp", extab_padding=b"\x02\x55", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,noauto", "-rostr", "-use_lmw_stmw on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clCSResultChallenge.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", "-use_lmw_stmw on", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/clCSResultGP.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-RTTI on", "-rostr", "-sym on"]),
            Object(Matching, "game/RaceHudResultTA.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", "-sym on"]),
            Object(Matching, "game/clCSSceneAccolade.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/clCSSceneCardBrowse.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            MslObject(Matching, "game/clCSPartsTARanking.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/Cull_SphereInFrustum.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CoinSystem.c", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-rostr"]),
            MslObject(Matching, "game/clCGameDK.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clCGameKP.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/CoinInputConst.cpp", extra_cflags=["-Cpp_exceptions on"]),
            MslObject(Matching, "game/clCGameMR.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr", "-i include/libc", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/Item_NezumiBakudan.c", extra_cflags=["-Cpp_exceptions on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/Item_NiseMarioCoin.c", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/clCGameDemoKP.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
        ],
    },
    {
        # .text 0x801A9D58..0x801FC1E0 (Voice / clFlow / AI / KartPhysics / KartController).
        "lib": "game_ai",
        "mw_version": "GC/2.6",
        "cflags": [*cflags_base, "-Cpp_exceptions on"],
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/EnemyItemTable.c"),
            Object(Matching, "game/EnemyItemTableAux.c"),
            Object(Matching, "game/PathFollowerAux.c"),
            Object(Matching, "game/AIItemSlot.c"),
            Object(Matching, "game/PathRule.c"),
            Object(Matching, "game/clEnemyParam.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/EnemyParamAux.c"),
            Object(Matching, "game/clLiveTest.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clFlashViewer.cpp", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"], extab_padding=b""),
            Object(Matching, "game/PlayerData_FromLegacyCard.cpp", extra_cflags=["-Cpp_exceptions on"]),
            MslObject(Matching, "game/clPlaneHitManager.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/PlayerData.cpp", extra_cflags=["-use_lmw_stmw on", "-rostr", "-inline deferred,noauto"]),
            MslObject(Matching, "game/KartInfoPanel.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", *cflags_msl_cpp]),
            Object(Matching, "game/CourseUiTables.c"),
            MslObject(Matching, "game/FlowPanel.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-inline deferred", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/clAdjustment.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/clButtonLamp.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-rostr"]),
            Object(Matching, "game/DisplayContext.c", extra_cflags=["-use_lmw_stmw on"]),
            MslObject(Matching, "game/PathFollower.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/PathData.c", extra_cflags=["-Cpp_exceptions on"]),
            MslObject(Matching, "game/clEnemyThink.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/TextDraw_ReleaseGlyphs.cpp", extra_cflags=["-Cpp_exceptions on", *cflags_msl_cpp]),
            Object(Matching, "game/clFlowTitle_PollEntry.cpp"),
            Object(Matching, "game/clFlowTitle.cpp", extab_padding=b"", extra_cflags=["-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/CupRoundTable.c"),
            Object(Matching, "game/CollisionFile.cpp", extab_padding=b"", extra_cflags=["-rostr"]),
            MslObject(Matching, "game/clMnCardT0.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred,auto", *cflags_msl_cpp]),
            MslObject(Matching, "game/clMnCardT00.cpp", extab_padding=b"", extra_cflags=["-RTTI on", "-inline deferred", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/clFlowChara.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", "-use_lmw_stmw on"]),
            MslObject(Matching, "game/clFlowCourse.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr", "-inline deferred", "-RTTI on", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/clSpriteViewer.cpp", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"], extab_padding=b""),
            Object(Matching, "game/G2DLoad.cpp", extab_padding=b"", extra_cflags=["-rostr","-RTTI on","-Cpp_exceptions on","-use_lmw_stmw on","-inline deferred", "-i include/libc"]),
            MslObject(Matching, "game/TextRenderer_Draw.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clFlowBtPlease.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clEnemyRunInterface.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            Object(Matching, "game/clTPLLoad.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/ModelBank.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/clEnemyItemDegu.cpp", extab_padding=b"", extra_cflags=["-RTTI on", "-inline deferred", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/AI_GetHitCooldown.c"),
            Object(Matching, "game/PlayerData_AllCupsCleared3rd.c", mw_version="GC/1.2.5n"),
            Object(Matching, "game/PlayerDataCard.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/GlyphLookup.c"),
            MslObject(Matching, "game/ThinkBoxCreate.cpp", extab_padding=b"", extra_cflags=["-use_lmw_stmw on", "-sym on", "-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            MslObject(Matching, "game/clMslDisp.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clNameDisp.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", *cflags_msl_cpp]),
            MslObject(Matching, "game/clRecDisp.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/HudResultFlow.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/HudAlternate.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/RaceHudTransition.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/HudFlow.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/RaceHudDraw.cpp", extab_padding=b"\xC6\x02\xC6\x02", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/DisplayBuffer.c", extra_cflags=["-lang=c++", "-Cpp_exceptions on"]),
            MslObject(Matching, "game/clEzMenu.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/NamCamFlow.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clEzTop.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/LapDispControls.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            MslObject(Matching, "game/clRnkDisp.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            MslObject(Matching, "game/clFlowFigure.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clFlowEntry.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr", *cflags_msl_cpp]),
            MslObject(Matching, "game/clFlowClass.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            MslObject(Matching, "game/clFlowTaPlease.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", *cflags_msl_cpp]),
            MslObject(Matching, "game/clFlowGpPlease.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clEnemyHitPosture.cpp", extab_padding=b"\x02\x55" * 40, extra_cflags=["-use_lmw_stmw on", "-rostr", "-RTTI on", "-inline deferred", "-sym on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clFlowCard.cpp", extab_padding=b"\xC7\x02" * 6, extra_cflags=["-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred", "-sym on", *cflags_msl_cpp]),
        ],
    },
    {
        "lib": "game_g4",
        "mw_version": "GC/2.6",
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/clCSSceneCourceAdj.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,noauto", "-rostr"]),
            MslObject(Matching, "game/resultscene/resultscene.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-RTTI on", "-inline deferred", "-Cpp_exceptions on", "-use_lmw_stmw on", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/clCSSceneNextRace.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clCSPartsPlayDemo.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),
            MslObject(Matching, "game/clCSScenePlayDemo.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-use_lmw_stmw on", *cflags_msl_cpp]),
            MslObject(Matching, "game/clCSSceneTest.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto", *cflags_msl_cpp]),
            MslObject(Matching, "game/MnPromptPair.cpp", extab_padding=b"", extra_cflags=[*cflags_msl_cpp]),
            Object(Matching, "game/Rumble.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapeffect/clItemboxCheck.cpp", extab_padding=b"", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/CourseMarker.cpp", extab_padding=b"\x00\x00", extra_cflags=["-sym on", "-inline deferred", "-Cpp_exceptions on", "-RTTI on", "-rostr"]),
            Object(Matching, "game/clDKFallSound.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/mapeffect/clDKOstrich.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/mapeffect/Cave16ACtor.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/SceneFog.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/mapeffect/WeatherSystem.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clKPBubble.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred", "-use_lmw_stmw on"]),
            Object(Matching, "game/clKPCandle.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/mapeffect/clKPChara.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/DemoVfx.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/DebrisBurst.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/mapeffect/MapEffectFA.cpp", extab_padding=b"", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/clKPSekizou.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clKPThunder.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/clKPTrap.cpp", extab_padding=b"", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred,auto"]),
            Object(Matching, "game/LensFlare.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/LavaSplash.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/HomingMarker.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on", "-pool off"]),
            Object(Matching, "game/ZoneVisibility.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/mapobject/DistanceSwitch.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/mapobject/mapobject.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/mapeffect/mapeffect.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-sym on", "-rostr"]),
            MslObject(Matching, "game/mapobject/clMiyazaki.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred,auto", "-use_lmw_stmw on", "-i include/libc", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/miyazakishare/DListUtil.c", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/objview/clMRAirShip.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/objview/clMRLightHouse.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),
            Object(Matching, "game/objview/clMRPukupuku.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "game/nokonoko/BBox_HideAll.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-inline deferred"]),
            Object(Matching, "game/bbox/clPacnflower.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/bitread/TaPassword.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on"]),
            Object(Matching, "game/misc3d/RainScreen.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-Cpp_exceptions on", "-use_lmw_stmw on"]),
            Object(Matching, "game/objview/clRBBubble.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/objview/clRBShootingStar.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/zprobe/ZProbe.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/objview/clRipple.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/objtable/ZoneTable.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "game/clsound/ClSound.c", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/clstream/ClStream.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/objview/clWCSnow.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/objview/clWCYukinko.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/objview/Item_MameBlock.c", extra_cflags=["-Cpp_exceptions on"], extab_padding=b"\x00\x00"),
            Object(Matching, "game/kartmove/KartMovement_SetReverse.c"),
            Object(Matching, "game/sprite/Sprite.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "game/objview/clPCGrass.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/objview/clPCFruit.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/objview/clWater.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred,auto"]),
            Object(Matching, "game/objview/clWCBlossom.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-inline deferred", "-rostr"]),
            Object(Matching, "game/objview/clRBSatellite.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-RTTI on", "-rostr", "-inline deferred"]),
            MslObject(Matching, "game/misc3d/Draw2D.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-inline deferred", "-rostr", *cflags_msl_cpp]),
            Object(Matching, "game/objview/clSea.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-use_lmw_stmw on", "-RTTI on", "-rostr", "-inline deferred"]),
            MslObject(Matching, "game/resultscene/resultscene_nm1.cpp", extab_padding=b"\xc7\x02" * 2, extra_cflags=["-rostr", "-RTTI on", "-inline deferred", "-Cpp_exceptions on", "-use_lmw_stmw on", "-sym on", *cflags_msl_cpp]),
            Object(Matching, "game/kartmove/KartMovement.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-Cpp_exceptions on", "-inline noauto", "-pragma \"inline_max_size(100000)\""]),
            Object(Matching, "game/voice/RaceVoice.cpp", extab_padding=b"", extra_cflags=["-Cpp_exceptions on", "-rostr", "-use_lmw_stmw on", "-inline noauto"]),
            # Data-only unit: the kart parameter sets GetKartParamBlock hands out.
            Object(Matching, "game/KartParamSets.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/kartmove/DebugOverlay_KartPhysics.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-str reuse,readonly"]),
            Object(Matching, "game/bbox/BBox.cpp", extab_padding=b"\x00\x00", extra_cflags=["-Cpp_exceptions on", "-inline noauto", "-use_lmw_stmw on"]),
            Object(Matching, "game/miyazakiconsole/miyazakiconsole.cpp", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-Cpp_exceptions on", "-inline deferred"]),
            Object(Matching, "game/miyazakiconsole/DbgMenu.cpp", extab_padding=b"\x00\x00", extra_cflags=["-use_lmw_stmw on", "-rostr", "-Cpp_exceptions on", "-inline deferred"]),
            # g4-end
        ],
    },
    {
        "lib": "util",
        "mw_version": "GC/1.3.2",
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "util/bitpack.c", extab_padding=b"\x00\x00", extra_cflags=["-rostr", "-use_lmw_stmw on"]),
        ],
    },
    {
        "lib": "sound",
        "mw_version": "GC/1.3.2",
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "sound/SoundChannels.c"),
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
            Object(Matching, "triforce/dikey.c", extra_cflags=["-O4,p", "-inline noauto"]),
            Object(Matching, "triforce/random.c", extra_cflags=["-O4,p", "-inline noauto"]),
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
            Object(Matching, "triforce/ambackup.c", extra_cflags=["-use_lmw_stmw on"], mw_version="GC/1.3"),
            Object(Matching, "triforce/amcoin.c", extra_cflags=["-use_lmw_stmw on", "-rostr"]),
            Object(Matching, "triforce/amjvs.c", extra_cflags=["-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "triforce/amnet.c", extra_cflags=["-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "triforce/amsock.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amsrv.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/acsocket.c", extra_cflags=["-rostr", "-use_lmw_stmw on"]),
            Object(Matching, "triforce/amuart.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "triforce/amsys.c", extra_cflags=["-rostr", "-use_lmw_stmw on"]),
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
            Object(Matching, "TRK_MINNOW_DOLPHIN/mem_TRK.c", extra_cflags=["-inline noauto"]),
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
                # -rostr keeps the string literals of a .rodata unit's tables in .rodata.
                extra_cflags=["-sdata 4096", "-sdata2 4096"] if p.name.startswith("sdata") else ["-sdata 0", "-sdata2 0"] + (["-rostr"] if p.name.startswith("rodata") else []),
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
    if "jvsio.o:" not in text:
        return
    start = text.index("rule mwcc_sjis\n")
    end = text.index("\nrule ", start + 1)
    rule = text[start:end]
    rule = rule.replace("rule mwcc_sjis\n", "rule mwcc_sjis_ctor_bridge\n", 1)
    hook = " && $python tools/postprocess_sdata2.py $out $out"
    assert hook in rule
    rule = rule.replace(hook, " && $python tools/postprocess_extab_user.py $out" + hook, 1)
    # Plain (no extab_padding) TUs that only need the symbol renames, e.g. to
    # give an anonymous initializer literal the global name another TU uses.
    for tu in ("triforce/jvsio",):
        target = f"build build\\GNLJ82\\src\\{tu.replace('/', chr(92))}.o: mwcc_sjis "
        if sys.platform != "win32":
            target = f"build build/GNLJ82/src/{tu}.o: mwcc_sjis "
        if _no_source_edge_yet(text, tu):
            continue
        assert target in text, target
        text = text.replace(target, target.replace("mwcc_sjis ", "mwcc_sjis_ctor_bridge "), 1)
    text = text[:start] + rule + "\n" + text[start:]
    build_ninja.write_text(text, encoding="utf-8")


# TUs whose owned .data (switch jump tables) sits at a four-byte boundary in
# the target. MWLD's .comment alignment would round it to eight bytes, so the
# .comment section is dropped and .data alignment pinned to 4. Text/data bytes
# and relocations stay native.
DATA_ALIGN4_TUS = [
    "game/autodata/data_803F776C",
    "game/PreloadEffectResources",
    "sysdolphin/baselib/mobj",
    "game/ItemUseStats",
    "game/KartItemRender",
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
# (e.g. shared dtors) or static helpers whose out-of-line copies MWLD must
# strip. Dropping .comment would lose MWLD's weak flags and per-symbol
# dead stripping, so
# only the .data alignment inside .comment and the section header is pinned.
DATA_ALIGN4_WEAK_TUS = [
    "game/clGame",
    "game/NamCam",
    "game/SceneRoleTransitions",
    "game/ContinueScene",
    "game/clMrrDisp2",
    "game/KartPreview",
    "game/clCSSceneNextRace",
    "game/TransitionEffect",
    "game/ItemViewer",
    "game/clCoinDisp",
    "game/clCardErrCheck",
    "game/Item_KannsyakuDama",
    "game/Item_GunyaGummi",
    "game/ItemObject_Tick",
    "game/clFlow",
    "game/ItemSelect",
    "game/ContinueSceneTick",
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


# TUs whose .rodata starts on a 4-mod-8 address in the target (MWCC emits it
# 8-aligned): pin it to 4, keeping .comment. SceneRoleRender's .rodata starts
# with the RTTI type names at 0x803F07C4.
RODATA_ALIGN4_TUS = [
    "game/SceneRoleRender",
]


def _inject_rodata_align4_tus() -> None:
    build_ninja = Path("build.ninja")
    text = build_ninja.read_text(encoding="utf-8")
    sep = "\\" if sys.platform == "win32" else "/"
    hook = " && $python tools/postprocess_sdata2.py $out $out"
    for base_rule in ("mwcc_sjis", "mwcc_sjis_extab"):
        new_rule = base_rule + "_roalign4"
        users = []
        for tu in RODATA_ALIGN4_TUS:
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
        rule = rule.replace(hook, hook + " && $python tools/postprocess_data_align4_keep_comment.py $out .rodata", 1)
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
    _inject_data_align4_tus()
    _inject_data_align4_weak_tus()
    _inject_sdata2_align4_tus()
    _inject_rodata_align4_tus()
    _inject_extab_align4_tus()
    _inject_autodata()
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
