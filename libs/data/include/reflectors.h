#pragma once

#include "propertiescontainer.h"
#include "property.h"
#include "propertyentity.h"

#include "rfl/Tuple.hpp"
#include "rfl/visit.hpp"

#include <variant>

namespace rfl
{

template <class TOption>
struct Reflector<PropertyEntity<TOption>>
{
    struct PropertyEntityImpl
    {
        TOption value;
        std::vector<int> registers;
        std::string name;
    };
    using ReflType = PropertyEntityImpl;

    static PropertyEntity<TOption> to(const PropertyEntityImpl &impl) noexcept
    {
        PropertyEntity<TOption> property;
        property.setValue(impl.value);
        property.setRegisters(impl.registers);
        property.setName(impl.name);

        return property;
    }

    static ReflType from(const PropertyEntity<TOption> &propertyEntity)
    {
        return { .value = propertyEntity.value(),
                 .registers = std::vector(propertyEntity.registers().cbegin(),
                                          propertyEntity.registers().cend()),
                 .name = propertyEntity.getName() };
    }
};

template <typename TOption>
struct Reflector<Property<TOption>>
{
    struct PropertyImpl
    {
        Property<TOption>::State state;
        PropertyEntity<TOption> property;
    };
    using ReflType = PropertyImpl;

    static Property<TOption> to(const PropertyImpl &impl) noexcept
    {
        Property<TOption> p{ impl.state };
        rfl::Reflector<PropertyEntity<TOption>>::to(impl.property.get());
        return p;
    }

    static PropertyImpl from(const Property<TOption> &v)
    {
        return {
            .state = v.state(),
            .property = v.propertyEntity(),
        };
    }
};

template <typename... T>
struct Reflector<PropertiesContainer<T...>>
{
    using Properties = PropertiesContainer<T...>::Properties;
    using Self = PropertiesContainer<T...>::Self;

    using ReflType = rfl::Tuple<Property<T>...>;

    static PropertiesContainer<T...> to(const ReflType &reflectorType) noexcept
    {
        PropertiesContainer<T...> out;
        rfl::visit(reflectorType, [&](auto &&value) {
            out.set_properties(std::variant<T...>(std::decay_t<decltype(value)>(value)));
        });
        return out;
    }

    static ReflType from(const PropertiesContainer<T...> &container)
    {
        return extract(container, std::index_sequence_for<T...>{});
    }

private:
    template <std::size_t... I>
    static void assign(PropertiesContainer<T...> &out, const ReflType &refl,
                       std::index_sequence<I...> /*indexes*/)
    {
        ((out.template set<I>(std::get<I>(refl))), ...);
    }

    template <std::size_t... I>
    static ReflType extract(const PropertiesContainer<T...> &container, std::index_sequence<I...>)
    {
        return rfl::make_tuple(container.template property<I>()...);
    }
};
} // namespace rfl
