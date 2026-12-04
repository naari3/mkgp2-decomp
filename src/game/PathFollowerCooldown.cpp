/*
 * The two cooldown lengths of the path follower in frames (static
 * initializer at 0x801DC4DC, after PathFollower_Init and its destructor).
 * PathFollower_Update.cpp reads the first one across stores, which only a
 * const object allows: constants initialised from calls the compiler could
 * not fold. Nothing reads the second.
 */
extern "C" {
int PathFollower_GetCooldownSeconds(void);
int PathFollower_GetCooldown2Seconds(void);
}

extern const int g_pathFollowerCooldown = PathFollower_GetCooldownSeconds() * 60;
extern const int lbl_806D189C = PathFollower_GetCooldown2Seconds() * 60;
