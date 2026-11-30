/*! @file builtinMultiplierID.h
	@brief Defines identifiers for multipliers compiled into PocketCore.
	@date 11/30/2026
	@since 0.8.1
	@version 0.12.58
	@author Matthew Moore
*/

#ifndef INCLUDE_MULTIPLIER_BUILTIN_MULTIPLIER_ID_H
#define INCLUDE_MULTIPLIER_BUILTIN_MULTIPLIER_ID_H

#include <utility>

#include "Core/attributeMacros.h"
#include "Core/typedefs.h"

#include "multiplierID.h"

namespace PocketCore::Multiplier
{
	using PocketCore::Core::ub;

	/*! @enum BuiltinMultiplierID
		@showenumvalues
		@brief Names the multipliers provided by PocketCore itself.
		@details This closed enum is only a catalog of built-in multipliers. Runtime state and user-facing APIs use the open @ref
	   MultiplierID type.
		@note All enum values must be handled exhaustively when registering built-in metadata.
		@date 08/31/2026
		@since 0.8.1
		@version 0.12.13
		@author Matthew Moore
	*/
	enum class BuiltinMultiplierID : ub
	{
		None,
		Ability,
		Item,
		Targets,
		PopulationBomb,
		Weather,
		Critical,
		Randomization,
		Stab,
		TypeEffectiveness,
		Burn,
		FinalMultiplier,
	};

	/*! @brief Converts a built-in catalog value to its stable registry identifier.
		@param[in] builtinMultiplierID The built-in multiplier to convert.
		@return The corresponding open multiplier identifier.
		@since 0.8.1
		@version 0.12.51
	*/
	ATTR_NODISCARD constexpr MultiplierID toMultiplierID(const BuiltinMultiplierID builtinMultiplierID) noexcept
	{
		return MultiplierID{std::to_underlying(builtinMultiplierID)};
	}

	/*! @brief The stable identifier representing no multiplier. */
	inline constexpr MultiplierID EMPTY_MULTIPLIER_ID{toMultiplierID(BuiltinMultiplierID::None)};
} // namespace PocketCore::Multiplier

#endif
