/* Included by anon_801FEBD8.cpp (-inline deferred, -sym on) between
 * clMnBackTask::Draw and ~clMnHandleFont, so these two are generated right
 * after ~clMnHandleFont; their .text follows the VHolder header's. The other
 * holder destructors are the plain VHolder template, generated after the
 * constructor whose cleanup names them. */
VHolder<CcScene>::~VHolder() throw() {
    delete p;
}

VHolder<CcLObjList>::~VHolder() throw() {
    delete p;
}
