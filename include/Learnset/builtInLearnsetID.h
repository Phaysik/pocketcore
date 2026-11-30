/*! @file builtinLearnsetID.h
	@brief Defines identifiers for learnsets compiled into PocketCore.
	@date 11/30/2026
	@since 0.12.24
	@version 0.12.58
	@author Matthew Moore
*/

#ifndef INCLUDE_LEARNSET_BUILTIN_LEARNSET_ID_H
#define INCLUDE_LEARNSET_BUILTIN_LEARNSET_ID_H

#include <utility>

#include "Core/attributeMacros.h"
#include "Core/typedefs.h"

#include "learnsetID.h"

namespace PocketCore::Learnset
{
	using PocketCore::Core::ub;

	/*! @enum BuiltinLearnsetID
		@showenumvalues
		@brief Names the learnsets provided by PocketCore itself.
		@details This closed enum is only a catalog of built-in learnsets. Runtime state and user-facing APIs use the open @ref LearnsetID
	   type.
		@note All enum values must be handled exhaustively when registering built-in metadata.
		@date 11/16/2026
		@since 0.12.24
		@version 0.12.56
		@author Matthew Moore
	*/
	enum class BuiltinLearnsetID : ub
	{
		None,
		BulbasaurLearnset,
		IvysaurLearnset,
		VenusaurLearnset,
		CharmanderLearnset,
		CharmeleonLearnset,
		CharizardLearnset,
		SquirtleLearnset,
		WartortleLearnset,
		BlastoiseLearnset,

		DittoLearnset,
		GarchompLearnset,

		FinalLearnset,
	};

	/*! @brief Converts a built-in catalog value to its stable registry identifier.
		@param[in] builtinLearnsetID The built-in learnset to convert.
		@return The corresponding open learnset identifier.
		@since 0.12.24
		@version 0.12.51
	*/
	ATTR_NODISCARD constexpr LearnsetID toLearnsetID(const BuiltinLearnsetID builtinLearnsetID) noexcept
	{
		return LearnsetID{std::to_underlying(builtinLearnsetID)};
	}

	/*! @brief The stable identifier representing no learnset. */
	inline constexpr LearnsetID EMPTY_LEARNSET_ID{toLearnsetID(BuiltinLearnsetID::None)};
} // namespace PocketCore::Learnset

#endif
