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
