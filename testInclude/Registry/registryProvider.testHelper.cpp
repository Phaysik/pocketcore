/*! @file registryProvider.testHelper.cpp
	@brief Contains the registry provider test helper implementation
	@date 12/03/2026
	@since 0.12.61
	@version 0.12.61
	@author Matthew Moore
*/

#include "Registry/registryProvider.testHelper.h"

#include "Configuration/abilityRegistryConfiguration.h"
#include "Configuration/eggGroupRegistryConfiguration.h"
#include "Configuration/itemRegistryConfiguration.h"
#include "Configuration/learnsetRegistryConfiguration.h"
#include "Configuration/locationRegistryConfiguration.h"
#include "Configuration/moveRegistryConfiguration.h"
#include "Configuration/multiplierRegistryConfiguration.h"
#include "Configuration/natureRegistryConfiguration.h"
#include "Configuration/pokemonRegistryConfiguration.h"
#include "Configuration/statusRegistryConfiguration.h"
#include "Configuration/terrainRegistryConfiguration.h"
#include "Configuration/typeRegistryConfiguration.h"
#include "Configuration/weatherRegistryConfiguration.h"

namespace PocketCore::Testing
{
	using PocketCore::Configuration::AbilityRegistryConfiguration;
	using PocketCore::Configuration::EggGroupRegistryConfiguration;
	using PocketCore::Configuration::ItemRegistryConfiguration;
	using PocketCore::Configuration::LearnsetRegistryConfiguration;
	using PocketCore::Configuration::LocationRegistryConfiguration;
	using PocketCore::Configuration::MoveRegistryConfiguration;
	using PocketCore::Configuration::MultiplierRegistryConfiguration;
	using PocketCore::Configuration::NatureRegistryConfiguration;
	using PocketCore::Configuration::PokemonRegistryConfiguration;
	using PocketCore::Configuration::StatusRegistryConfiguration;
	using PocketCore::Configuration::TerrainRegistryConfiguration;
	using PocketCore::Configuration::TypeRegistryConfiguration;
	using PocketCore::Configuration::WeatherRegistryConfiguration;
	using PocketCore::Registry::RegistryProvider;

	RegistryProvider getDefaultInitializedRegistryProvider()
	{
		static const TypeRegistryConfiguration typeRegistryConfig{};
		static const AbilityRegistryConfiguration abilityRegistryConfig{};
		static const ItemRegistryConfiguration itemRegistryConfig{};
		static const MoveRegistryConfiguration moveRegistryConfig{};
		static const StatusRegistryConfiguration statusRegistryConfig{};
		static const TerrainRegistryConfiguration terrainRegistryConfig{};
		static const WeatherRegistryConfiguration weatherRegistryConfig{};
		static const MultiplierRegistryConfiguration multiplierRegistryConfig{};
		static const NatureRegistryConfiguration natureRegistryConfig{};
		static const PokemonRegistryConfiguration pokemonRegistryConfig{};
		static const LearnsetRegistryConfiguration learnsetRegistryConfig{};
		static const LocationRegistryConfiguration locationRegistryConfig{};
		static const EggGroupRegistryConfiguration eggGroupRegistryConfig{};

		return {
			.mAbilityRegistry = &abilityRegistryConfig.getRuntimeRegistry(),
			.mMoveRegistry = &moveRegistryConfig.getRuntimeRegistry(),
			.mItemRegistry = &itemRegistryConfig.getRuntimeRegistry(),
			.mTypeRegistry = &typeRegistryConfig.getRuntimeRegistry(),
			.mStatusRegistry = &statusRegistryConfig.getRuntimeRegistry(),
			.mWeatherRegistry = &weatherRegistryConfig.getRuntimeRegistry(),
			.mTerrainRegistry = &terrainRegistryConfig.getRuntimeRegistry(),
			.mMultiplierRegistry = &multiplierRegistryConfig.getRuntimeRegistry(),
			.mNatureRegistry = &natureRegistryConfig.getRuntimeRegistry(),
			.mPokemonRegistry = &pokemonRegistryConfig.getRuntimeRegistry(),
			.mLearnsetRegistry = &learnsetRegistryConfig.getRuntimeRegistry(),
			.mLocationRegistry = &locationRegistryConfig.getRuntimeRegistry(),
			.mEggGroupRegistry = &eggGroupRegistryConfig.getRuntimeRegistry(),
		};
	}

	RegistryProvider getNullAbilityRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mAbilityRegistry = nullptr;
		return provider;
	}

	RegistryProvider getNullMoveRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mMoveRegistry = nullptr;
		return provider;
	}

	RegistryProvider getNullItemRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mItemRegistry = nullptr;
		return provider;
	}

	RegistryProvider getNullTypeRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mTypeRegistry = nullptr;
		return provider;
	}

	RegistryProvider getNullStatusRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mStatusRegistry = nullptr;
		return provider;
	}

	RegistryProvider getNullWeatherRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mWeatherRegistry = nullptr;
		return provider;
	}

	RegistryProvider getNullTerrainRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mTerrainRegistry = nullptr;
		return provider;
	}

	RegistryProvider getNullMultiplierRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mMultiplierRegistry = nullptr;
		return provider;
	}

	RegistryProvider getNullNatureRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mNatureRegistry = nullptr;
		return provider;
	}

	RegistryProvider getNullPokemonRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mPokemonRegistry = nullptr;
		return provider;
	}

	RegistryProvider getNullLearnsetRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mLearnsetRegistry = nullptr;
		return provider;
	}

	RegistryProvider getNullLocationRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mLocationRegistry = nullptr;
		return provider;
	}

	RegistryProvider getNullEggGroupRegistryProvider()
	{
		RegistryProvider provider{getDefaultInitializedRegistryProvider()};
		provider.mEggGroupRegistry = nullptr;
		return provider;
	}
} // namespace PocketCore::Testing
