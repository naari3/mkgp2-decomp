#include "PowerPC_EABI_Support/Runtime/MWCPlusLib.h"

#define AMBIGUOUS_BASE 0x80000000

#include "PowerPC_EABI_Support/Runtime/MWRTTI.h"

typedef struct RTTIBaseDesc {
	const std::type_info* type;
	long offset;
} RTTIBaseDesc;

typedef struct RTTIVTableHeader {
	const std::type_info* type;
	long offset;
} RTTIVTableHeader;

static inline int __rtti_strcmp(const char* s1, const char* s2)
{
	for (; *s1 == *s2; s1++, s2++) {
		if (*s1 == 0) {
			return 0;
		}
	}
	return *(unsigned char*)s1 - *(unsigned char*)s2;
}

extern "C" void* __dynamic_cast(void* ptr, long vtoffset, const std::type_info* totype, const std::type_info* srctype, short isref)
{
	RTTIVTableHeader* vtab;
	const RTTIBaseDesc* bases;
	long count;

	if (ptr == NULL) {
		return NULL;
	}

/* the vtable pointer sits at the offset the RTTI record gives */
	vtab = *(RTTIVTableHeader**)((char*)ptr + vtoffset);
	if (vtab->type != NULL) {
		ptr = (char*)ptr + vtab->offset;
		if (!totype || __rtti_strcmp(vtab->type->tname, totype->tname) == 0) {
			return ptr;
		}
		if ((bases = (const RTTIBaseDesc*)vtab->type->tbase) != NULL) {
			for (; bases->type != NULL; bases++) {
				if (bases->offset & AMBIGUOUS_BASE) {
					long offset = bases->offset;
					count = *(long*)(bases + 1);
					if (vtab->offset + (offset & ~AMBIGUOUS_BASE) == 0 && __rtti_strcmp(bases->type->tname, totype->tname) == 0) {
						const RTTIBaseDesc* sub = (const RTTIBaseDesc*)((char*)bases + 0xC);
						for (; count > 0; count--, sub++) {
							if (vtab->offset + sub->offset == 0 && __rtti_strcmp(sub->type->tname, srctype->tname) == 0) {
								return (char*)ptr + sub->offset;
							}
						}
						break;
					}
					bases = (const RTTIBaseDesc*)((char*)bases + 0xC);
					bases += count - 1;
				} else if (__rtti_strcmp(bases->type->tname, totype->tname) == 0) {
					return (char*)ptr + bases->offset;
				}
			}
		}
	}

	if (isref) {
		throw std::bad_cast();
	}
	return NULL;
}

/* ASSUMED: the image has the type name of std::exception ahead of bad_cast's.
 * bad_cast's own table gives the other order; a function behind
 * __dynamic_cast that names std::exception's type gives this one. The linker
 * dropped the function; its name and body are ours. */
const std::type_info& __exception_type()
{
	return typeid(std::exception);
}
