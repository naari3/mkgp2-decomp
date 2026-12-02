class CI { public: CI() {}
 virtual void f0()=0; virtual void f1()=0; virtual void f2()=0; virtual void f3()=0; virtual void f4()=0;
 virtual void f5()=0; virtual void f6()=0; virtual void f7()=0; virtual void f8()=0; virtual void f9()=0;
 virtual ~CI() {} };
class FB : public CI { public: FB() {}
 void f0(); void f1(); void f2(); void f3(); void f4(); void f5(); void f6(); void f7(); void f8(); void f9(); ~FB(); int x; };
FB::~FB() {}
void FB::f0(){} void FB::f1(){} void FB::f2(){} void FB::f3(){} void FB::f4(){} void FB::f5(){} void FB::f6(){} void FB::f7(){} void FB::f8(){} void FB::f9(){}
int marker_b = 0x12345678;
extern "C" void *fb() { return new FB; }
