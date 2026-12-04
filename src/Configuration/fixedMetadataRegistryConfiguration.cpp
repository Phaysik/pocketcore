/*! @file fixedMetadataRegistryConfiguration.cpp
	@brief Contains the function definitions for the fixed metadata registry configuration
	@date 12/04/2026
	@since 0.12.61
	@version 0.12.61
	@author Matthew Moore
*/

#include "Configuration/fixedMetadataRegistryConfiguration.h"

#include "Utility/Debug/Logging/logger.h"

namespace PocketCore::Configuration
{
	using PocketCore::Utility::Debug::Logging::Logger;

	void warnRegistryCapacity(std::string_view configuration, std::string_view entity, std::string_view name)
	{
		static_cast<void>(
			Logger::warn("{}::add registry capacity or ID space exhausted. Cannot add {} '{}'.", configuration, entity, name));
	}

	void warnDuplicateRegistryEntry(std::string_view configuration, std::string_view entity, std::string_view name)
	{
		static_cast<void>(Logger::warn("{}::add duplicate {} '{}'.", configuration, entity, name));
	}

	void warnRegistryBatchCapacity(std::string_view configuration, std::size_t count, std::string_view entity, us capacity)
	{
		static_cast<void>(Logger::warn("{}::addBatch cannot add {} {} entries: capacity is {}.", configuration, count, entity, capacity));
	}

	void warnRegistryNameConflict(std::string_view configuration, std::string_view operation, std::string_view entity,
								  std::string_view name)
	{
		static_cast<void>(Logger::warn("{}::{} target {} name '{}' already exists.", configuration, operation, entity, name));
	}
} // namespace PocketCore::Configuration