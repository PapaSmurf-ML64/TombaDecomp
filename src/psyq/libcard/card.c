#include "common.h"

void _new_card(s32 channel);
s32 _card_write(s32 channel, s32 sector, void *data);

/* Notify the card driver and issue a write to sector 63 without a buffer. */
s32 _card_clear(s32 channel) {
    _new_card(channel);
    return _card_write(channel, 63, 0);
}
