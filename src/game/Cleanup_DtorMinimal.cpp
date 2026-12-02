/* An empty global object whose class has a destructor, 0x8002FF48..0x8002FFB8:
 * the static initializer registers it for destruction at exit and the
 * (inline) destructor follows it. Nothing else refers to the object. */
struct CleanupObject {
    ~CleanupObject() {}
};

/* Kept by hand: as a unit of its own nothing refers to it, so the linker
 * would drop the object and its initializer. */
#pragma force_active on
CleanupObject Cleanup_DtorMinimal_bss_806D0FB0;
#pragma force_active reset
