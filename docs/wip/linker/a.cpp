class CI { public: CI() {} virtual ~CI() {} };
class FA : public CI { public: FA() {} virtual ~FA(); int x; };
FA::~FA() {}
extern "C" void *fa() { return new FA; }
