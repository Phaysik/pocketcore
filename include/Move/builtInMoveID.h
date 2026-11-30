/*! @file builtinMoveID.h
	@brief Defines identifiers for moves compiled into PocketCore.
	@date 11/30/2026
	@since 0.5.2
	@version 0.12.58
	@author Matthew Moore
*/

#ifndef INCLUDE_MOVE_BUILTIN_MOVE_ID_H
#define INCLUDE_MOVE_BUILTIN_MOVE_ID_H

#include <utility>

#include "Configuration/constants.h"
#include "Core/attributeMacros.h"
#include "Core/typedefs.h"

#include "moveID.h"

namespace PocketCore::Move
{
	using PocketCore::Configuration::MAX_MOVES_PER_POKEMON;
	using PocketCore::Core::ub;

	/*! @enum BuiltinMoveID
		@showenumvalues
		@brief Names the moves provided by PocketCore itself.
		@details This closed enum is only a catalog of built-in moves. Runtime state and user-facing APIs use the open @ref MoveID
	   type.
		@note All enum values must be handled exhaustively when registering built-in metadata.
		@date 11/16/2026
		@since 0.5.2
		@version 0.12.56
		@author Matthew Moore
	*/
	enum class BuiltinMoveID : ub
	{
		None,
		Pound,
		KarateChop,

		VineWhip,	  // 22
		Tackle,		  // 33
		TailWhip,	  // 39
		Growl,		  // 45
		Ember,		  // 52
		WaterGun,	  // 55
		QuickAttack,  // 98
		Transform,	  // 144
		ExtremeSpeed, // 245
		SandTomb,	  // 328
		DragonClaw,	  // 337
		Facade,		  // 263
		HydroSteam,	  // 876
		FinalMove,
	};

	static_assert(MAX_MOVES_PER_POKEMON < std::to_underlying(BuiltinMoveID::FinalMove));

	/*! @brief Converts a built-in catalog value to its stable registry identifier.
		@param[in] builtinMoveID The built-in move to convert.
		@return The corresponding open move identifier.
		@since 0.5.2
		@version 0.12.51
	*/
	ATTR_NODISCARD constexpr MoveID toMoveID(const BuiltinMoveID builtinMoveID) noexcept
	{
		return MoveID{std::to_underlying(builtinMoveID)};
	}

	/*! @brief The stable identifier representing no move. */
	inline constexpr MoveID EMPTY_MOVE_ID{toMoveID(BuiltinMoveID::None)};
} // namespace PocketCore::Move

#endif
