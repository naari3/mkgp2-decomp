extern int g_shadowJObjCount;
extern int g_shadowDObjCount;

/* Live counts of the objects ShadowTree_CloneJoint allocates; CourseEnvironment
 * prints them with the sizes 0x88 (HSD_JObj) and 0x18 (HSD_DObj). */
int ShadowTree_GetDObjCount(void) {
    return g_shadowDObjCount;
}

int ShadowTree_GetJObjCount(void) {
    return g_shadowJObjCount;
}
