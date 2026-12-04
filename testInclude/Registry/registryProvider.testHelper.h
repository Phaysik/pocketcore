/*! @file registryProvider.testHelper.h
	@brief Test helper for dealing with RegistryProvider concepts.
	@date 10/26/2026
	@since 0.12.17
	@version 0.12.53
	@author Matthew Moore
*/

#ifndef TEST_INCLUDE_REGISTRY_REGISTRY_PROVIDER_TEST_HELPER_H
#define TEST_INCLUDE_REGISTRY_REGISTRY_PROVIDER_TEST_HELPER_H

#include "Registry/registryProvider.h"

namespace PocketCore::Testing
{
	using PocketCore::Registry::RegistryProvider;

	RegistryProvider getDefaultInitializedRegistryProvider();
	RegistryProvider getNullAbilityRegistryProvider();
	RegistryProvider getNullMoveRegistryProvider();
	RegistryProvider getNullItemRegistryProvider();
	RegistryProvider getNullTypeRegistryProvider();
	RegistryProvider getNullStatusRegistryProvider();
	RegistryProvider getNullWeatherRegistryProvider();
	RegistryProvider getNullTerrainRegistryProvider();
	RegistryProvider getNullMultiplierRegistryProvider();
	RegistryProvider getNullNatureRegistryProvider();
	RegistryProvider getNullPokemonRegistryProvider();
	RegistryProvider getNullLearnsetRegistryProvider();
	RegistryProvider getNullLocationRegistryProvider();
	RegistryProvider getNullEggGroupRegistryProvider();
} // namespace PocketCore::Testing

#endif