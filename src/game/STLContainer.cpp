/*
 * 0x80038824..0x80038F84: a unit whose one global is a std::map.
 *
 * All that the image keeps of it is the static initializer, the pieces of
 * MSL's tree it needs (constructor, destructor, the recursive node disposal
 * and the allocator members those call), and the std exception classes: this
 * is the first unit that emits std::length_error, logic_error and exception,
 * so every later unit that throws one shares the copies here.
 *
 * Why the exception classes are here at all: tree::insert throws
 * length_error ("tree::insert length error", <tree>). The order of the
 * functions shows it. ~length_error and ~logic_error stand right in front of
 * the static initializer and ahead of the tree's own members, which is where
 * the compiler puts them when an insert into the map is instantiated; a
 * function of this file that throws would put them, and the exception
 * members after them, in front of everything. The inserting function itself
 * is not in the image: nothing calls it, and the linker dropped it together
 * with insert and the rebalancing code.
 *
 * Not known: the key and mapped types. Both are trivially destructible (the
 * node disposal destroys nothing) and the comparator is an empty class; the
 * kept code depends on nothing else. int stands in for both.
 */
#include <map>

std::map<int, int> g_stlMap;

/* Assumed, not in the target (dropped by the linker): see above. */
void STLContainer_Insert(int key, int value)
{
    g_stlMap.insert(std::make_pair(key, value));
}
