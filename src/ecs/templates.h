#pragma once

#include <concepts>
#include <cstdint>
#include <functional>
#include <ranges>
#include <type_traits>
#include <variant>
#include "../graphics/light.h"
#include "../camera/camera.h"
#include "../graphics/transform.h"

#include "../graphics/modelStore.h"

/*
requires: specifying the shape of T, what fields must exist, what functions, return type etc.
traits: (std::is_aggregate_v) for specifying properties T must have, be copyable, be aggregate
concept: where you combine traits and requires to specify the full requirements for T
*/

using EntityId = std::uint64_t;

struct Entity {
	EntityId Id{};

	// Implement equality operator via id, needed for map to find exact match in hash bucket
	bool operator == (const Entity& other) const {
		return Id == other.Id;
	};
};

// Implement hash specialisation for Entity so it can be used in maps etc. 
template<>
struct std::hash<Entity> {
	std::size_t operator()(const Entity& entity) const noexcept {
		return std::hash<EntityId>{}(entity.Id);
	}
};

// For T to be a ComponentType it: Must be a standard data holding struct
template<typename T>
concept ComponentType = std::is_aggregate_v<T> && std::is_standard_layout_v<T> && std::is_trivially_copyable_v<T>;

using Component = std::variant < ModelReference, PointLight, SpotLight, DirectionalLight, Transform, Camera >;

template <typename... Ts>
struct TypeList {};

template <typename T>
struct TypeListFromVariant;

template <typename... Ts>
struct TypeListFromVariant<std::variant<Ts...>> {
	using type = TypeList<Ts...>;
};

using AllComponents = TypeListFromVariant<Component>::type;

// Compile time recursive definition of IndexOf
template <typename T, typename List>
struct IndexOf;

template <typename T, typename... Ts>
struct IndexOf<T, TypeList<T, Ts...>> : std::integral_constant<std::size_t, 0> {};

template <typename T, typename U, typename... Ts>
struct IndexOf<T, TypeList<U, Ts...>> : std::integral_constant<std::size_t, 1 + IndexOf<T, TypeList<Ts...>>::value> {};

template <typename T>
inline constexpr std::size_t COMPONENT_INDEX = IndexOf<T, AllComponents>::value;