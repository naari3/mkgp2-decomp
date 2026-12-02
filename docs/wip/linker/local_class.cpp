extern "C" void *fd() {
  class clCounterInterface { public: clCounterInterface() {}
   virtual void f0()=0; virtual void f1()=0; virtual void f2()=0; virtual void f3()=0; virtual void f4()=0;
   virtual void f5()=0; virtual void f6()=0; virtual void f7()=0; virtual void f8()=0; virtual void f9()=0; };
  class FD : public clCounterInterface { public: FD() {}
   void f0() {} void f1() {} void f2() {} void f3() {} void f4() {} void f5() {} void f6() {} void f7() {} void f8() {} void f9() {} int x; };
  return new FD;
}
static int dummy;
