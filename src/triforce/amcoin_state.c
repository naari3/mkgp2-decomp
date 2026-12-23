#include <triforce/amcoin_private.h>

CoinState Coin;
CoinEvent Event;
char StrBuf[0x10];

const char kAmCoinFmtCredit[6] = "%s%d ";
const char kAmCoinFmtCoinsPerCredit[8] = "%s%d/%d";
