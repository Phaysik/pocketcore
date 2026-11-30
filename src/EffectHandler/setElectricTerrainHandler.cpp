/*! @file setElectricTerrain.cpp
	@brief Contains the set electric terrain effect handler implementation
	@date 11/30/2026
	@since 0.12.43
	@version 0.12.58
	@author Matthew Moore
*/

#include "EffectHandler/setElectricTerrainHandler.h"

#include <cassert>
#include <expected>
#include <optional>

#include "Battle/battleRandomSources.h"
#include "Battle/battleState.h"
#include "Core/attributeMacros.h"
#include "Effect/effectContext.h"
#include "EffectHandler/effectHandlerHelpers.h"
#include "EffectHandler/effectHandlerInterface.h"
#include "Interaction/interactionApplicationError.h"
#include "Interaction/interactionHelpers.h"
#include "Registry/registryProvider.h"
#include "Terrain/builtInTerrainID.h"
#include "Terrain/terrainMeta.h"

namespace PocketCore::Effect
{
	using PocketCore::Battle::BattleRandomSources;
	using PocketCore::Battle::BattleState;
	using PocketCore::Interaction::applyInteractions;
	using PocketCore::Interaction::InteractionApplicationError;
	using PocketCore::Registry::RegistryProvider;
	using PocketCore::Terrain::BuiltinTerrainID;
	using PocketCore::Terrain::EMPTY_TERRAIN_ID;
	using PocketCore::Terrain::TerrainMeta;
	using PocketCore::Terrain::toTerrainID;

	void SetElectricTerrainHandler::apply(BattleState &state, ATTR_MAYBE_UNUSED EffectContext &context, const RegistryProvider &provider,
										  ATTR_MAYBE_UNUSED const BattleRandomSources &randomSources) const
	{
		const std::expected<void, InteractionApplicationError> result{
			applyInteractions(toTerrainID(BuiltinTerrainID::Electric), EMPTY_TERRAIN_ID, *provider.mTerrainRegistry, state.mTerrainIDs,
							  &TerrainMeta::mTerrainInteractions, state.mRuleset.mMaxTerrains, state.mRuleset.mReplaceTerrainWhenFull),
		};

		context.mInteractionOutcome = {
			.mError = result ? std::nullopt : std::optional{result.error()},
			.mApplied = result.has_value(),
		};
	}
} // namespace PocketCore::Effect
