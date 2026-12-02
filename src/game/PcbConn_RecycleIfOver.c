#include "game/types/PcbConnView.h"

int PcbConn_RecycleIfOver(PcbConnView *conn)
{
    if (conn->state != 10) {
        return 0;
    }

    conn->state = 2;
    conn->closeCount = 0;
    return 1;
}
