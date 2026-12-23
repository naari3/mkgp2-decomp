#ifndef GAME_FLOWCARD_STRING_NODE_HPP
#define GAME_FLOWCARD_STRING_NODE_HPP

/* The inline destructors of nsMenuUtil::clStringNode and of the TextManager
 * it holds, in one file.
 *
 * ASSUMED file. What the target shows under -sym on: ~clStringNode stands
 * alone in a .text between CardEntry's and CardBuy's, although it is
 * generated late (with the class's table, behind every ordinary function).
 * Only a file whose first function was generated behind CardEntry_Draw can
 * own that place; there that is ChoicePanel_Draw, ~TextManager or ~ResCtrl
 * (all three dropped at link). clStringNode::Draw is in the file of
 * CardEntry (flowcard/card_entry.hpp) for the same reason. */
inline TextManager::~TextManager() {}

inline nsMenuUtil::clStringNode::~clStringNode() {}

#endif /* GAME_FLOWCARD_STRING_NODE_HPP */
