/* Included by anon_801FEBD8.cpp (-inline deferred, -sym on) between
 * clMnBackTask::Draw and ~clMnHandleFont, so these two are generated right
 * after ~clMnHandleFont; their .text follows the VHolder header's. The other
 * holder destructors are the plain VHolder template, generated after the
 * constructor whose cleanup names them. The out-of-line clFloatCounter()
 * defined first comes out after them, last in the unit. */
clFloatCounter::clFloatCounter() : x(lbl_806DA880), y(lbl_806DA880), z(lbl_806DA880) {}

VHolder<clCamera>::~VHolder() throw() {
    delete p;
}

VHolder<LObjList>::~VHolder() throw() {
    delete p;
}
