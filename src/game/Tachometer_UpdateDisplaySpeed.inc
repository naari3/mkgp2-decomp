/* === extracted from auto_Tachometer_UpdateDis_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: sda21-referenced data --- */
extern unsigned int g_tachometer_coinCount;
extern float g_tachometer_displaySpeed;
extern unsigned char g_tachometer_isInitialized;
extern float g_tachometer_maxDisplaySpeed;

/* --- function index (1 fns, .text 0x800AB220..0x800AB324) ---
 * [  0] 0x800AB220 size:0x104   global Tachometer_UpdateDisplaySpeed
 */

/* --- forward decls --- */

/* --- extab (manual emit, .extab_user -> extab via objcopy) --- */

/* --- extabindex (manual emit, .extabindex_user -> extabindex via objcopy) --- */

/* --- asm function bodies (.text order = fn address order) --- */
/* 0x800AB220 size:0x104 */
#pragma exceptions on
/* Written with more than 30 statements, so that Tachometer_Init calls it
 * (docs/thread_tips.md, "the 30 statement rule"). */
int Tachometer_UpdateDisplaySpeed(float speed, float maxSpeed) {
    int coins;
    float step;
    float display;
    float newMax;
    if (!g_tachometer_isInitialized) {
        return 0;
    }
    step = (1.08f * maxSpeed - maxSpeed) / 15.0f;
    if ((int)g_tachometer_coinCount > 15) {
        coins = 15;
    } else {
        coins = g_tachometer_coinCount;
    }
    display = speed;
    display += step * coins;
    if (maxSpeed > 0.0f && g_tachometer_isInitialized) {
        if ((int)g_tachometer_coinCount > 15) {
            coins = 15;
        } else {
            coins = g_tachometer_coinCount;
        }
        newMax = maxSpeed;
        newMax += step * coins;
        if (newMax > 0.0f) {
            g_tachometer_maxDisplaySpeed = newMax;
        }
    }
    if (speed <= 0.0f) {
        g_tachometer_displaySpeed = 0.0f;
    } else if (display <= 0.0f) {
        g_tachometer_displaySpeed = 0.0f;
    } else if (display >= g_tachometer_maxDisplaySpeed) {
        display = g_tachometer_maxDisplaySpeed;
        g_tachometer_displaySpeed = display;
    } else {
        g_tachometer_displaySpeed = display;
    }
    return 1;
}
#pragma exceptions reset
