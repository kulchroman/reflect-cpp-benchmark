#pragma once

// #include "generated_types.hpp"
#include "propertiescontainer.h"
#include "property.h"
// #include "propertyentity.h"

#include "rfl/Tuple.hpp"

namespace rfl
{

// template <class TOption>
// struct Reflector<PropertyEntity<TOption>>
// {
//     using ReflType = rfl::Tuple<TOption, std::vector<int>, std::string>;

//     static PropertyEntity<TOption> to(const ReflType &t) noexcept
//     {
//         PropertyEntity<TOption> property{ TOption{} };
//         property.setValue(std::get<0>(t));
//         property.setRegisters(std::get<1>(t));
//         property.setName(std::get<2>(t));
//         return property;
//     }

//     static ReflType from(const PropertyEntity<TOption> &p)
//     {
//         return rfl::make_tuple(p.value(), p.registers(), p.getName());
//     }
// };

template <typename TOption>
struct Reflector<Property<TOption>>
{
    using ReflType = TOption;

    static Property<TOption> to(const TOption &v) noexcept
    {
        Property<TOption> out;
        out.setValue(v);
        return out;
    }

    static ReflType from(const Property<TOption> &p) { return p.value(); }
};

template <typename... T>
struct Reflector<PropertiesContainer<T...>>
{
    using ReflType = rfl::Tuple<Property<T>...>;

    static ReflType from(const PropertiesContainer<T...>& c)
    {
        return c._properties; // direct copy
    }

    static ReflType from(PropertiesContainer<T...>&& c)
    {
        return std::move(c._properties); // move
    }

    static PropertiesContainer<T...> to(const ReflType& refl) noexcept
    {
        PropertiesContainer<T...> out;
        out._properties = refl;
        return out;
    }

    static PropertiesContainer<T...> to(ReflType&& refl) noexcept
    {
        PropertiesContainer<T...> out;
        out._properties = std::move(refl);
        return out;
    }
};
} // namespace rfl
