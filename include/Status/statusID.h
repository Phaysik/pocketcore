/*! @file statusID.h
	@brief Defines the open identifier used for built-in and user-defined statuses.
	@brief Contains the status effects
	@date 11/30/2026
	@since 0.3.0
	@version 0.12.58
	@author Matthew Moore
*/

#ifndef INCLUDE_STATUS_STATUS_ID_H
#define INCLUDE_STATUS_STATUS_ID_H

#include "ID/idInterface.h"

namespace PocketCore::Status
{
	namespace Detail
	{
		/*! @brief Distinguishes status identifiers from all other stable identifier domains. */
		struct StatusIDTag;
	} // namespace Detail

	/*! @typedef StatusID
		@brief A strongly typed stable identifier for any registered status.
		@details Values are assigned by the status registry. Unlike @ref BuiltinStatusID, this type is open and can represent user-defined
	   statuses without extending an enum. Its tag prevents comparison or conversion with identifiers from other registry domains.
	*/
	using StatusID = PocketCore::ID::IDInterface<Detail::StatusIDTag, 0>;
} // namespace PocketCore::Status

#endif
