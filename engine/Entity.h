#pragma once

#include <tuple>

#include "Storage.h"

// An entity can have any component it is templated with,
// but does not have these installed by default.
// This is a base class for all entities in the ECS system.

namespace ECSEngine {

using EntityID = Ticket;
static constexpr Ticket NullComponent = NullTicket;
static constexpr EntityID NullEntity = NullTicket;

template <typename T>
struct ComponentSlot {
    Ticket componentID;
};

template <typename... Components>
class Entity {
public:
    template <typename T>
    bool HasComponent() const {
        return GetComponetID<T>() != NullComponent;
    }

    EntityID GetID() const { return mID; }

private:
    Entity() = default;

    EntityID mID;
    std::tuple<ComponentSlot<Components>...> mComponents{
        ComponentSlot<Components>{NullComponent}...};

    template <typename T>
    Ticket& GetComponetID() {
        return std::get<ComponentSlot<T>>(mComponents).componentID;
    }

    template <typename T>
    const Ticket& GetComponetID() const {
        return std::get<ComponentSlot<T>>(mComponents).componentID;
    }

    template <typename... Any>
    friend class EntityManager;
    template <typename Any>
    friend class Storage;
};

}  // namespace ECSEngine
