#include "game/types/Sci2Card.h"

extern void *memcpy(void *dst, const void *src, unsigned long size);

void Sci2Card_GetResponsePayload(Sci2Card *self, void *payload)
{
    memcpy(payload, self->m_rxBuf + 6, 0x45);
}
