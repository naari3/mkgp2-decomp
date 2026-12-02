void *operator new(unsigned long n) { static char buf[256]; return buf; }
void operator delete(void *) {}
