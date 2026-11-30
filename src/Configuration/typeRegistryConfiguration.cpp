/*! @file typeRegistryConfiguration.cpp
	@brief Contains the function definitions for creating a type registry configuration
	@date 11/30/2026
	@since 0.2.0
	@version 0.12.58
	@author Matthew Moore
*/

#include "Configuration/typeRegistryConfiguration.h"

#include <array>
#include <cstddef>
#include <expected>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

#include "Configuration/constants.h"
#include "Core/attributeMacros.h"
#include "Core/typedefs.h"
#include "Registry/typeRegistry.h"
#include "Type/builtInTypeID.h"
#include "Type/typeEffectiveness.h"
#include "Type/typeID.h"
#include "Type/typeMeta.h"
#include "Utility/Debug/Logging/logger.h"
#include "Validation/Registry/registryError.h"

namespace PocketCore::Configuration
{
	using PocketCore::Configuration::MatchupPair;
	using PocketCore::Configuration::MAX_TYPES;
	using PocketCore::Core::us;
	using PocketCore::Registry::Type::TypeMeta;
	using PocketCore::Type::EMPTY_TYPE_ID;
	using PocketCore::Type::TypeEffectiveness;
	using PocketCore::Type::TypeID;
	using PocketCore::Utility::Debug::Logging::Logger;
	using PocketCore::Validation::Registry::RegistryError;

	// MARK: Getters

	ATTR_NODISCARD std::expected<TypeEffectiveness, RegistryError> TypeRegistryConfiguration::getMatchup(
		const std::string_view attackerName, const std::string_view defenderName)
	{
		const std::expected<us, RegistryError> attackerIndex{resolveIndex(attackerName, "getMatchup")}; // LCOV_EXCL_BR

		if (!attackerIndex.has_value())
		{
			return std::unexpected{attackerIndex.error()};
		}

		const std::expected<us, RegistryError> defenderIndex{resolveIndex(defenderName, "getMatchup")}; // LCOV_EXCL_BR

		if (!defenderIndex.has_value())
		{
			return std::unexpected{defenderIndex.error()};
		}

		return getRegistry().getTypeChartCell(attackerIndex.value(), defenderIndex.value());
	}

	ATTR_NODISCARD std::expected<std::span<const TypeEffectiveness>, RegistryError> TypeRegistryConfiguration::getMatchupRow(
		const std::string_view attackerName)
	{
		const std::expected<us, RegistryError> attackerIndex{resolveIndex(attackerName, "getMatchupRow")}; // LCOV_EXCL_BR

		if (!attackerIndex.has_value())
		{
			return std::unexpected{attackerIndex.error()};
		}

		return getRegistry().getTypeChartRow(attackerIndex.value());
	}

	ATTR_NODISCARD std::expected<std::array<TypeEffectiveness, MAX_TYPES>, RegistryError> TypeRegistryConfiguration::getDefensiveColumn(
		const std::string_view defenderName)
	{
		const std::expected<us, RegistryError> defenderIndex{resolveIndex(defenderName, "getDefensiveColumn")}; // LCOV_EXCL_BR

		if (!defenderIndex.has_value())
		{
			return std::unexpected{defenderIndex.error()};
		}

		std::array<TypeEffectiveness, MAX_TYPES> column{};
		const us registered{getRegistry().getAmountRegistered()};

		for (us row{0}; row < registered; ++row)
		{
			column.at(row) = getRegistry().getTypeChartCell(row, defenderIndex.value());
		}

		return column;
	}

	// MARK: Setters

	ATTR_NODISCARD std::expected<void, RegistryError> TypeRegistryConfiguration::setMatchup(const std::string_view attackerName,
																							const std::string_view defenderName,
																							const TypeEffectiveness value)
	{
		const std::expected<us, RegistryError> attackerIndex{resolveIndex(attackerName, "setMatchup")}; // LCOV_EXCL_BR

		if (!attackerIndex.has_value())
		{
			return std::unexpected{attackerIndex.error()};
		}

		const std::expected<us, RegistryError> defenderIndex{resolveIndex(defenderName, "setMatchup")}; // LCOV_EXCL_BR

		if (!defenderIndex.has_value())
		{
			return std::unexpected{defenderIndex.error()};
		}

		setTypeChartCell(attackerIndex.value(), defenderIndex.value(), value);

		return {};
	}

	ATTR_NODISCARD std::expected<void, RegistryError> TypeRegistryConfiguration::setMatchupRow(
		const std::string_view attackerName, const std::span<const TypeEffectiveness> newRow)
	{
		if (newRow.size() > MAX_TYPES)
		{
			ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
				Logger::warn("TypeRegistryConfiguration::setMatchupRow row span size ({}) exceeds MAX_TYPES ({}).", newRow.size(),
							 MAX_TYPES),
			};

			return std::unexpected{RegistryError::MatchupMismatch};
		}

		const std::expected<us, RegistryError> attackerIndex{resolveIndex(attackerName, "setMatchupRow")}; // LCOV_EXCL_BR

		if (!attackerIndex.has_value())
		{
			return std::unexpected{attackerIndex.error()};
		}

		const us registered{getRegistry().getAmountRegistered()};

		for (us col{0}; col < registered; ++col)
		{
			setTypeChartCell(attackerIndex.value(), col, col < newRow.size() ? newRow.at(col) : TypeEffectiveness::NOT_DEFINED);
		}

		return {};
	}

	ATTR_NODISCARD std::expected<void, RegistryError> TypeRegistryConfiguration::setMatchupRow(const std::string_view attackerName,
																							   const std::span<const MatchupPair> newRow)
	{
		if (newRow.size() > MAX_TYPES)
		{
			ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
				Logger::warn("TypeRegistryConfiguration::setMatchupRow row span size ({}) exceeds MAX_TYPES ({}).", newRow.size(),
							 MAX_TYPES),
			};

			return std::unexpected{RegistryError::MatchupMismatch};
		}

		const std::expected<us, RegistryError> attackerIndex{resolveIndex(attackerName, "setMatchupRow")}; // LCOV_EXCL_BR

		if (!attackerIndex.has_value())
		{
			return std::unexpected{attackerIndex.error()};
		}

		std::vector<std::pair<us, TypeEffectiveness>> updates;
		updates.reserve(newRow.size());

		for (const auto &[pairName, pairValue] : newRow)
		{
			const std::expected<us, RegistryError> targetIndex{resolveIndex(pairName, "setMatchupRow")};

			if (!targetIndex)
			{
				return std::unexpected{targetIndex.error()};
			}

			updates.emplace_back(targetIndex.value(), pairValue);
		}

		for (const auto &[targetIndex, value] : updates)
		{
			setTypeChartCell(attackerIndex.value(), targetIndex, value);
		}

		return {};
	}

	ATTR_NODISCARD std::expected<void, RegistryError> TypeRegistryConfiguration::setDefensiveColumn(
		const std::string_view defenderName, const std::span<const TypeEffectiveness> newCol)
	{
		if (newCol.size() > MAX_TYPES)
		{
			ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
				Logger::warn("TypeRegistryConfiguration::setDefensiveColumn column span size ({}) exceeds MAX_TYPES ({}).", newCol.size(),
							 MAX_TYPES),
			};

			return std::unexpected{RegistryError::MatchupMismatch};
		}

		const std::expected<us, RegistryError> defenderIndex{resolveIndex(defenderName, "setDefensiveColumn")}; // LCOV_EXCL_BR

		if (!defenderIndex.has_value())
		{
			return std::unexpected{defenderIndex.error()};
		}

		const us registered{getRegistry().getAmountRegistered()};

		for (us row{0}; row < registered; ++row)
		{
			setTypeChartCell(row, defenderIndex.value(), row < newCol.size() ? newCol.at(row) : TypeEffectiveness::NOT_DEFINED);
		}

		return {};
	}

	ATTR_NODISCARD std::expected<void, RegistryError> TypeRegistryConfiguration::setDefensiveColumn(
		const std::string_view defenderName, const std::span<const MatchupPair> newCol)
	{
		if (newCol.size() > MAX_TYPES)
		{
			ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
				Logger::warn("TypeRegistryConfiguration::setDefensiveColumn column span size ({}) exceeds MAX_TYPES ({}).", newCol.size(),
							 MAX_TYPES),
			};

			return std::unexpected{RegistryError::MatchupMismatch};
		}

		const std::expected<us, RegistryError> defenderIndex{resolveIndex(defenderName, "setDefensiveColumn")}; // LCOV_EXCL_BR

		if (!defenderIndex.has_value())
		{
			return std::unexpected{defenderIndex.error()};
		}

		std::vector<std::pair<us, TypeEffectiveness>> updates;
		updates.reserve(newCol.size());

		for (const auto &[pairName, pairValue] : newCol)
		{
			const std::expected<us, RegistryError> attackerIndex{resolveIndex(pairName, "setDefensiveColumn")};

			if (!attackerIndex)
			{
				return std::unexpected{attackerIndex.error()};
			}

			updates.emplace_back(attackerIndex.value(), pairValue);
		}

		for (const auto &[attackerIndex, value] : updates)
		{
			setTypeChartCell(attackerIndex, defenderIndex.value(), value);
		}

		return {};
	}

	// MARK: Member Functions

	ATTR_NODISCARD std::expected<TypeID, RegistryError> TypeRegistryConfiguration::addType(const TypeDefinition &definition,
																						   const UnspecifiedMatchup defaultBehavior)
	{
		const us registered{getRegistry().getAmountRegistered()};
		const std::string typeName{definition.mName};

		if (registered >= MAX_TYPES || TypeID{getRegistry().getNextTypeID()} == EMPTY_TYPE_ID)
		{
			ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
				Logger::warn("TypeRegistryConfiguration: registry capacity or type ID space exhausted. Cannot add type '{}'.", typeName),
			};

			return std::unexpected{RegistryError::MaxCapacity};
		}

		if (getRegistry().hasType(typeName))
		{
			ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
				Logger::warn("TypeRegistryConfiguration::addType duplicate type found. Cannot add type '{}'.", typeName),
			};

			return std::unexpected{RegistryError::DuplicateType};
		}

		// Determine the fill value for unspecified matchup slots
		TypeEffectiveness fillValue{};

		if (defaultBehavior == UnspecifiedMatchup::Neutral)
		{
			fillValue = TypeEffectiveness::E;
		}
		else
		{
			fillValue = TypeEffectiveness::NOT_DEFINED;
		}

		// Build positional arrays from name-keyed pairs
		std::array<TypeEffectiveness, MAX_TYPES> offensiveRow{};
		offensiveRow.fill(fillValue);

		for (const auto &[pairName, pairValue] : definition.mOffensiveMatchups)
		{
			if (pairName == typeName)
			{
				// Self-matchup: will occupy the slot at index 'registered'
				offensiveRow.at(registered) = pairValue;
				continue;
			}

			const std::optional<TypeID> targetId{getRegistry().getTypeID(pairName)}; // LCOV_EXCL_BR

			if (!targetId.has_value())
			{
				ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
					Logger::warn("TypeRegistryConfiguration::addType offensive matchup references unknown type '{}'. Cannot add type '{}'.",
								 pairName, typeName),
				};

				return std::unexpected{RegistryError::TypeNotFound};
			}

			const std::optional<us> targetIndex{getRegistry().findIndexByTypeID(targetId.value())}; // LCOV_EXCL_BR

			// LCOV_EXCL_START — Defensive: findIndexByTypeID cannot fail when getTypeID just succeeded on the same getRegistry().
			if (!targetIndex.has_value())
			{
				ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
					Logger::warn("TypeRegistryConfiguration::addType internal error: type ID found but array index missing for '{}'. "
								 "Cannot add type '{}'.",
								 pairName, typeName),
				};

				return std::unexpected{RegistryError::TypeNotFound};
			}
			// LCOV_EXCL_STOP

			offensiveRow.at(targetIndex.value()) = pairValue;
		}

		std::array<TypeEffectiveness, MAX_TYPES> defensiveRow{};
		defensiveRow.fill(fillValue);

		for (const auto &[pairName, pairValue] : definition.mDefensiveMatchups)
		{
			const std::optional<TypeID> targetId{getRegistry().getTypeID(pairName)}; // LCOV_EXCL_BR

			if (!targetId.has_value())
			{
				ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
					Logger::warn("TypeRegistryConfiguration::addType defensive matchup references unknown type '{}'. Cannot add type '{}'.",
								 pairName, typeName),
				};

				return std::unexpected{RegistryError::TypeNotFound};
			}

			const std::optional<us> targetIndex{getRegistry().findIndexByTypeID(targetId.value())}; // LCOV_EXCL_BR

			// LCOV_EXCL_START — Defensive: findIndexByTypeID cannot fail when getTypeID just succeeded on the same getRegistry().
			if (!targetIndex.has_value())
			{
				ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
					Logger::warn("TypeRegistryConfiguration::addType internal error: type ID found but array index missing for '{}'. "
								 "Cannot add type '{}'.",
								 pairName, typeName),
				};

				return std::unexpected{RegistryError::TypeNotFound};
			}
			// LCOV_EXCL_STOP

			defensiveRow.at(targetIndex.value()) = pairValue;
		}

		const TypeID assignedTypeID{addEntry(TypeMeta{.mOffensiveMatchups = offensiveRow, .mName = typeName})}; // LCOV_EXCL_BR

		for (us i{0}; i < registered; ++i)
		{
			setTypeChartCell(i, registered, defensiveRow.at(i));
		}

		return assignedTypeID;
	}

	ATTR_NODISCARD std::expected<void, RegistryError> TypeRegistryConfiguration::addTypes(
		const std::span<const TypeDefinition> &definitions, const UnspecifiedMatchup defaultBehavior)
	{
		const us currentCount{getRegistry().getAmountRegistered()};
		const TypeRegistry::Checkpoint checkpoint{createCheckpoint()};

		const us batchSize{static_cast<us>(definitions.size())};

		if (batchSize == 0)
		{
			return {};
		}

		if (currentCount + batchSize > MAX_TYPES)
		{
			ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
				Logger::warn("TypeRegistryConfiguration::addTypes registry capacity ({}) exceeded when adding {} types.", MAX_TYPES,
							 batchSize),
			};

			return std::unexpected{RegistryError::MaxCapacity};
		}

		// Validate duplicates (against existing registry and within the batch)
		std::unordered_set<std::string_view> seenNames;
		seenNames.reserve(static_cast<std::size_t>(batchSize * 2));

		for (const auto &def : definitions)
		{
			if (seenNames.contains(def.mName))
			{
				ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
					Logger::warn("TypeRegistryConfiguration::addTypes duplicate type '{}' found within batch. Rolling back entries to "
								 "previous safe state.",
								 def.mName),
				};

				rollbackEntries(currentCount, checkpoint);

				return std::unexpected{RegistryError::DuplicateType};
			}

			seenNames.insert(def.mName);

			const std::expected<TypeID, RegistryError> result{addType(def, defaultBehavior)}; // LCOV_EXCL_BR

			if (!result.has_value())
			{
				static_cast<void>(Logger::warn(
					"TypeRegistryConfiguration::addTypes Error adding type '{}'. Rolling back entries to previous safe state.", def.mName));

				rollbackEntries(currentCount, checkpoint);

				return std::unexpected{result.error()};
			}
		}

		return {};
	}

	ATTR_NODISCARD std::expected<void, RegistryError> TypeRegistryConfiguration::updateType(const std::string_view typeName,
																							const TypeMeta &typeMeta)
	{
		return mutateMetadata(typeName, "updateType", [&typeMeta](TypeMeta &metadata) { metadata = typeMeta; });
	}

	ATTR_NODISCARD std::expected<void, RegistryError> TypeRegistryConfiguration::updateType(const TypeID typeID, const TypeMeta &typeMeta)
	{
		return mutateMetadata(typeID, "updateType", [&typeMeta](TypeMeta &metadata) { metadata = typeMeta; });
	}

	ATTR_NODISCARD std::expected<TypeID, RegistryError> TypeRegistryConfiguration::removeType(const std::string_view typeName)
	{
		return removeMetadata(typeName);
	}

	ATTR_NODISCARD std::expected<TypeID, RegistryError> TypeRegistryConfiguration::removeType(const TypeID typeID)
	{
		return removeMetadata(typeID);
	}

	ATTR_NODISCARD std::expected<void, RegistryError> TypeRegistryConfiguration::renameType(const std::string_view oldName,
																							const std::string_view newName)
	{
		return renameMetadata(oldName, newName);
	}

	ATTR_NODISCARD std::expected<void, RegistryError> TypeRegistryConfiguration::resetMatchups(const std::string_view typeName)
	{
		const std::expected<us, RegistryError> typeIndex{resolveIndex(typeName, "resetMatchups")}; // LCOV_EXCL_BR

		if (!typeIndex.has_value())
		{
			ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
				Logger::info("TypeRegistryConfiguration::resetMatchups type not found for type name '{}'.", typeName),
			}; // LCOV_EXCL_BR

			return std::unexpected{RegistryError::TypeNotFound};
		}

		clearRows(typeIndex.value()); // LCOV_EXCL_BR

		return {};
	}

	ATTR_NODISCARD std::expected<void, RegistryError> TypeRegistryConfiguration::resetMatchups(const TypeID typeID)
	{
		const std::optional<us> arrayIndex{getRegistry().findIndexByTypeID(typeID)}; // LCOV_EXCL_BR

		if (!arrayIndex.has_value())
		{
			ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
				Logger::info("TypeRegistryConfiguration::resetMatchups type not found for stable ID '{}'.", typeID.getValue()),
			}; // LCOV_EXCL_BR

			return std::unexpected{RegistryError::TypeNotFound};
		}

		clearRows(arrayIndex.value()); // LCOV_EXCL_BR

		return {};
	}

	// MARK: Private Member Function

	void TypeRegistryConfiguration::rollbackEntries(const us previousCount, const TypeRegistry::Checkpoint checkpoint)
	{
		const us registered{getRegistry().getAmountRegistered()};

		for (us row{previousCount}; row < registered; ++row)
		{
			setTypeChartRow(row, {});

			for (us col{0}; col < registered; ++col)
			{
				// NOLINTNEXTLINE(readability-suspicious-call-argument)
				setTypeChartCell(col, row, TypeEffectiveness::NOT_DEFINED); // LCOV_EXCL_BR
			}
		}

		restoreCheckpoint(checkpoint);
	}

	ATTR_NODISCARD std::expected<us, RegistryError> TypeRegistryConfiguration::resolveIndex(const std::string_view name,
																							const std::string_view callerContext)
	{
		const std::optional<TypeID> typeID{getRegistry().getTypeID(name)}; // LCOV_EXCL_BR

		if (!typeID.has_value())
		{
			ATTR_MAYBE_UNUSED const std::optional<std::string_view> logResult{
				Logger::info("TypeRegistryConfiguration::{} type '{}' not found.", callerContext, name),
			}; // LCOV_EXCL_BR

			return std::unexpected{RegistryError::TypeNotFound};
		}

		// Don't need to check for if it has a value because if getTypeID works, then this is guaranteed to work as they call
		// NOLINTNEXTLINE(bugprone-unchecked-optional-access)
		return getRegistry().findIndexByTypeID(typeID.value()).value(); // LCOV_EXCL_BR
	}
} // namespace PocketCore::Configuration
