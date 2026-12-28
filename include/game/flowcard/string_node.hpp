#ifndef GAME_FLOWCARD_STRING_NODE_HPP
#define GAME_FLOWCARD_STRING_NODE_HPP

/* The inline destructors of nsMenuUtil::clStringNode (types/clMenuNode.h) and
 * of the TextManager it holds, in one file.
 *
 * ASSUMED file. What the target shows under -sym on: ~clStringNode stands
 * between clStringNode::Draw and CardRenew's functions, although it is
 * generated before Draw. So the two are in different files, and
 * ~clStringNode's is one whose first function was generated between
 * OldCardRewrite::Draw and CardRenew::Draw; there that is ChoicePanel::Draw,
 * ~TextManager or ~ResCtrl (all three dropped at link). Written in the class,
 * or left to the compiler, it lands elsewhere. */
inline TextManager::~TextManager() {}

inline nsMenuUtil::clStringNode::~clStringNode() {}

#endif /* GAME_FLOWCARD_STRING_NODE_HPP */
