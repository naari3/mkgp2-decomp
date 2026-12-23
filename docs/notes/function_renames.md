# Function renames (lane 2, from 12-23)

Names that came from offsets, addresses or a wrong guess, replaced from what
the function does (members it touches, callers, strings). For merges into
mkgp2-pc: a patch that names an old function needs the new name. One line per
rename, old then new, tab-separated, in the order they landed.

```
LinkedNode_GetField10_OrFallback	Object_GetFirstChildJObj
Object_SetJObjField40	Object_SetJObjPositionZ
Object_SetByte48	Object_SetEnabled
Object_JObjUpdate_870	Object_SetJObjFlagsAll
Object_JObjUpdate_be4	Object_ClearJObjFlagsAll
Object_SetField14_IfValid	Object_SetAnimSpeed
Object_SetField8_AndDirty	Object_SetAnimFrame
Object_GetField8	Object_GetAnimFrame
Object_SetField8_10_14	Object_StartAnim
clNormal3D_SetScale	clNormal3D_SetAnimLoop
```
