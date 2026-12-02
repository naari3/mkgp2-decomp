#include "game/types/PcbConnView.h"

void PcbConn_MarkDisabled(PcbConnView *conn) {
    conn->active = 0;
    conn->state = 11;
}
