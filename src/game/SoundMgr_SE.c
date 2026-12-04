/* ---- SoundMgr_StopSE_OrSpecial.c ---- */
/* Stop an SE id (tagged with its channel in bits 27..30); id 0xBF stops the
 * special channel instead. Id 0 is "no sound". */
extern void SoundMgr_Stop(unsigned int id);
extern void WeatherSystem_CountDuckLoopBF(int arg);

void SoundMgr_StopSE_OrSpecial(unsigned int id, int channel)
{
    if (id != 0) {
        if (id == 0xbf) {
            WeatherSystem_CountDuckLoopBF(0);
        } else {
            if (channel > 0) {
                id |= (channel & 0xf) << 27;
            }
            SoundMgr_Stop(id);
        }
    }
}

/* ---- SoundMgr_PlaySE_WithChannel.c ---- */
/* Play an SE id, tagging it with a channel number in bits 27..30. Ids 0 and
 * 0xBF are "no sound". */
extern void SoundMgr_SetPos(unsigned int id, int pos);

void SoundMgr_PlaySE_WithChannel(unsigned int id, int pos, int channel)
{
    if (id != 0 && id != 0xbf) {
        if (channel > 0) {
            id |= (channel & 0xf) << 27;
        }
        SoundMgr_SetPos(id, pos);
    }
}
