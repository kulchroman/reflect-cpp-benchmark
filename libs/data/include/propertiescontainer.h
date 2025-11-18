#pragma once

#include "property.h"

#include <tuple>

namespace rfl
{
template <typename T>
struct Reflector;
} // namespace rfl

template <typename... T>
class PropertiesContainer
{
public:
    using Properties = std::tuple<Property<T>...>;
    template <size_t I>
    using PropType = typename std::tuple_element_t<I, Properties>::Type;
    using MakeIndexSequence = std::make_index_sequence<std::tuple_size_v<Properties>>;
    using Self = PropertiesContainer<T...>;

    using IsPropertiesContainer = std::true_type;

    PropertiesContainer(): _properties(Property<T>{}...) {}

    template <size_t I>
    PropType<I> propValue() const
    {
        return std::get<I>(_properties).value();
    }

    template <size_t I>
    void setPropValue(const PropType<I> &value)
    {
        std::get<I>(_properties).setValue(value);
    }

    template <size_t I>
    bool isPropValid() const
    {
        return std::get<I>(_properties).isValid();
    }

    template <size_t I>
    bool propHasRegs() const
    {
        return !std::get<I>(_properties).registers().isEmpty();
    }

    template <size_t I>
    void clearPropRegs()
    {
        std::get<I>(_properties).clearRegisters();
    }

    void clearPropAllRegs() { clearAllRegistersImpl(MakeIndexSequence{}); }

    static constexpr size_t propSize() { return std::tuple_size_v<Properties>; }

    template <size_t I>
    const Property<PropType<I>> &property() const
    {
        return std::get<I>(_properties);
    }

    template <size_t I>
    void setPropName(std::string name)
    {
        std::get<I>(_properties).setName(std::move(name));
    }

    template <size_t I>
    const std::string &propName() const
    {
        return std::get<I>(_properties).getName();
    }

private:
    Properties _properties;
};
