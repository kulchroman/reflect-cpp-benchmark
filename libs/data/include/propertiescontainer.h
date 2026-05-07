#pragma once

#include "property.h"
#include "/home/roman/repositories/reflect-cpp-benchmark/build/Clang_16_Desktop_Qt_6_5_3_GCC_64bit-Debug/_deps/reflect_cpp-src/include/rfl/Tuple.hpp"


template <typename... T>
class PropertiesContainer
{
public:
    using Properties = rfl::Tuple<Property<T>...>;
    template <size_t I>
    using PropType = typename rfl::tuple_element<I, Properties>::type::Type;
    using MakeIndexSequence = std::make_index_sequence<rfl::tuple_size_v<Properties>>;
    using Self = PropertiesContainer<T...>;

    using IsPropertiesContainer = std::true_type;

    PropertiesContainer(): _properties(Property<T>{}...) {}

    template <size_t I>
    PropType<I> propValue() const
    {
        return rfl::get<I>(_properties).value();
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

    static constexpr size_t propSize() { return rfl::tuple_size_v<Properties>; }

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

// private:
    Properties _properties;
};
