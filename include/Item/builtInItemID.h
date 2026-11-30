/*! @file builtinItemID.h
	@brief Defines identifiers for items compiled into PocketCore.
	@date 11/30/2026
	@since 0.4.1
	@version 0.12.58
	@author Matthew Moore
*/

#ifndef INCLUDE_ITEM_BUILTIN_ITEM_ID_H
#define INCLUDE_ITEM_BUILTIN_ITEM_ID_H

#include <utility>

#include "Configuration/constants.h"
#include "Core/attributeMacros.h"
#include "Core/typedefs.h"

#include "itemID.h"

namespace PocketCore::Item
{
	using PocketCore::Configuration::MAX_ITEM_POOL_PER_POKEMON;
	using PocketCore::Configuration::MAX_ITEMS_PER_POKEMON;
	using PocketCore::Core::ub;

	/*! @enum BuiltinItemID
		@showenumvalues
		@brief Names the items provided by PocketCore itself.
		@details This closed enum is only a catalog of built-in items. Runtime state and user-facing APIs use the open @ref ItemID
	   type.
		@note All enum values must be handled exhaustively when registering built-in metadata.
		@date 10/28/2026
		@since 0.4.1
		@version 0.12.53
		@author Matthew Moore
	*/
	enum class BuiltinItemID : ub
	{
		None,
		AbilityCapsule,
		CheriBerry,
		ChestoBerry,
		FinalItem,
	};

	static_assert(MAX_ITEMS_PER_POKEMON < std::to_underlying(BuiltinItemID::FinalItem));
	static_assert(MAX_ITEM_POOL_PER_POKEMON < std::to_underlying(BuiltinItemID::FinalItem));

	/*! @brief Converts a built-in catalog value to its stable registry identifier.
		@param[in] builtinItemID The built-in item to convert.
		@return The corresponding open item identifier.
		@since 0.4.1
		@version 0.12.51
	*/
	ATTR_NODISCARD constexpr ItemID toItemID(const BuiltinItemID builtinItemID) noexcept
	{
		return ItemID{std::to_underlying(builtinItemID)};
	}

	/*! @brief The stable identifier representing no item. */
	inline constexpr ItemID EMPTY_ITEM_ID{toItemID(BuiltinItemID::None)};
} // namespace PocketCore::Item

#endif
